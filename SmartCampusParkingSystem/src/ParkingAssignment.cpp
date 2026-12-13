// =====================================================================
// الملف: ParkingAssignment.cpp
// يجمع الوحدات المنطقية الأهم في المشروع:
//   - Smart Recommendation Module : حساب السعة واقتراح أقرب طابق مناسب.
//   - Parking Assignment Module   : التخصيص على مرحلتين Pending -> Parked.
//   - Gate Simulation             : محاكاة نصية لفتح البوابة وإغلاقها.
//   - Vehicle Finder Module       : خدمة Find My Vehicle.
//   - Exit                        : تحرير الموقف أو إلغاء الحجز.
//
// الفكرة الجوهرية: لا نخصص موقفًا محددًا قبل الدخول.
//   المرحلة 1: نحجز "سعة" واحدة من نوع معين في طابق معين -> Pending.
//   المرحلة 2: بعد الوقوف يسجل الطالب رقم الموقف الفعلي   -> Parked.
// المرحلة 2 إلزامية: بعد فتح البوابة ينتقل البرنامج مباشرة إلى شاشة التأكيد،
// ولا يعود الطالب إلى القائمة إلا بعد التأكيد أو الإلغاء الصريح. Pending
// حالة مؤقتة تحجز السعة أثناء عملية الدخول فقط.
// التصريح بالدخول مرتبط بالرقم الجامعي وليس بالمركبة (لا ملكية للمركبات).
// وتُحسب السعة دائمًا من السجلات الفعلية وليس من عدادات محفوظة، لذلك
// تبقى صحيحة بعد إعادة التشغيل وبعد إضافة المواقف أو حذفها.
// =====================================================================

#include <iostream>
#include <iomanip>
#include <string>
#include "Functions.h"

using namespace std;

// =====================================================================
//                     حساب السعة (Capacity Management)
// =====================================================================

// ---------------------------------------------------------------------
// calculateAvailableCapacity: السعة التي يمكن تخصيصها لطلاب جدد.
//   Available = Total - Parked - Pending
// يجب طرح Pending أيضًا: الطالب الذي حُجزت له سعة دخل المبنى وسيقف في موقف
// ما حتى لو لم يسجل رقمه بعد. لو تجاهلنا Pending لسمحنا بدخول مركبات أكثر
// من عدد المواقف الحقيقية.
// إذا كانت النتيجة سالبة (بيانات متعارضة) نرجع 0 حتى لا نسمح بأي دخول.
// ---------------------------------------------------------------------
int calculateAvailableCapacity(int totalSpaces, int parkedCount, int pendingCount)
{
    int available = totalSpaces - parkedCount - pendingCount;
    if (available < 0)
        available = 0;
    return available;
}

// ---------------------------------------------------------------------
// countSpacesByFloorAndType: عدد المواقف الفعلية من نوع معين في طابق معين.
// نعدّها من مصفوفة المواقف بدل استخدام الرقم الثابت 40 أو 10، حتى تبقى
// النتيجة صحيحة بعد عمليات الإضافة والتعديل والحذف في وضع الصيانة.
// ---------------------------------------------------------------------
int countSpacesByFloorAndType(const SystemData& data, int floorNumber, string type)
{
    int count = 0;
    for (int i = 0; i < data.spaceCount; i++)
    {
        if (data.spaces[i].floorNumber == floorNumber && data.spaces[i].parkingType == type)
            count++;
    }
    return count;
}

// ---------------------------------------------------------------------
// countAssignments: عدد التخصيصات بحالة معينة (Pending أو Parked) في طابق
// ونوع محددين. نستخدم floorNumber و parkingType المحفوظين في سجل التخصيص،
// ولهذا السبب نحفظ parkingType داخل التخصيص حتى أثناء Pending.
// ---------------------------------------------------------------------
int countAssignments(const SystemData& data, int floorNumber, string type, string status)
{
    int count = 0;
    for (int i = 0; i < data.assignmentCount; i++)
    {
        const ParkingAssignment& a = data.assignments[i];
        if (a.floorNumber == floorNumber && a.parkingType == type && a.status == status)
            count++;
    }
    return count;
}

// ---------------------------------------------------------------------
// getCapacityInfo: تجمع أرقام السعة الأربعة لطابق ونوع في Structure واحد.
// ملاحظة عن منع الخصم مرتين: عندما ينتقل التخصيص من Pending إلى Parked
// ينقص pending بواحد ويزيد parked بواحد، فيبقى (parked + pending) كما هو
// وتبقى السعة المتاحة ثابتة. السعة خُصمت مرة واحدة فقط عند الدخول.
// ---------------------------------------------------------------------
CapacityInfo getCapacityInfo(const SystemData& data, int floorNumber, string type)
{
    CapacityInfo info;
    info.total     = countSpacesByFloorAndType(data, floorNumber, type);
    info.parked    = countAssignments(data, floorNumber, type, STATUS_PARKED);
    info.pending   = countAssignments(data, floorNumber, type, STATUS_PENDING);
    info.available = calculateAvailableCapacity(info.total, info.parked, info.pending);
    return info;
}

// ---------------------------------------------------------------------
// canUseParkingType: قاعدة الأهلية.
//   Standard   : مسموح لكل طالب مسجل.
//   Accessible : مسموح فقط لمن لديه تصريح، حتى لو امتلأت المواقف العادية.
// ---------------------------------------------------------------------
bool canUseParkingType(bool hasPermit, string type)
{
    if (type == TYPE_STANDARD)
        return true;
    if (type == TYPE_ACCESSIBLE)
        return hasPermit;
    return false;   // نوع غير معروف
}

// ---------------------------------------------------------------------
// getFloorStatusForStudent: حالة الطابق "بالنسبة لهذا الطالب".
// نميز بين:
//   Blocked (full)      : لا توجد سعة متاحة من أي نوع.
//   Unavailable for you : الطابق غير ممتلئ، لكن المتبقي Accessible فقط
//                         والطالب لا يملك تصريحًا.
//   Available           : توجد سعة من نوع يحق للطالب استخدامه.
// ---------------------------------------------------------------------
string getFloorStatusForStudent(const SystemData& data, int floorNumber, bool hasPermit)
{
    int standard   = getCapacityInfo(data, floorNumber, TYPE_STANDARD).available;
    int accessible = getCapacityInfo(data, floorNumber, TYPE_ACCESSIBLE).available;

    if (standard == 0 && accessible == 0)
        return "Blocked (full)";
    if (standard > 0 || hasPermit)
        return "Available";
    return "Unavailable for you";
}

// ---------------------------------------------------------------------
// recommendNearestFloor: خوارزمية اقتراح أقرب طابق لنوع محدد.
// "الأقرب" = أقل رقم طابق ابتداءً من الطابق 1 عند مدخل المبنى (لا GPS).
// نمر على الطوابق بالترتيب 1 -> 5 ونتوقف عند أول طابق فيه سعة متاحة.
// القيمة المرجعة: رقم الطابق، أو -1 إذا لم يوجد طابق مناسب.
// ---------------------------------------------------------------------
int recommendNearestFloor(const SystemData& data, string type)
{
    for (int floor = 1; floor <= NUMBER_OF_FLOORS; floor++)
    {
        if (getCapacityInfo(data, floor, type).available > 0)
            return floor;   // أول طابق مناسب هو الأقرب
    }
    return -1;
}

// ---------------------------------------------------------------------
// recommendForStudent: الاقتراح الأولي حسب أهلية الطالب.
//   - طالب عادي: أقرب طابق فيه سعة Standard.
//   - طالب مصرح له: أقرب طابق فيه أي سعة مناسبة؛ داخل ذلك الطابق نقترح
//     Accessible إن توفرت وإلا Standard. بهذا لا نتجاوز طابقًا أقرب
//     لمجرد البحث عن Accessible في طابق أبعد.
// المعاملات floorNumber و type مراجع تُعاد فيها النتيجة.
// القيمة المرجعة: true إذا وُجد اقتراح.
// ---------------------------------------------------------------------
bool recommendForStudent(const SystemData& data, bool hasPermit, int& floorNumber, string& type)
{
    if (!hasPermit)
    {
        int floor = recommendNearestFloor(data, TYPE_STANDARD);
        if (floor == -1)
            return false;
        floorNumber = floor;
        type = TYPE_STANDARD;
        return true;
    }

    for (int floor = 1; floor <= NUMBER_OF_FLOORS; floor++)
    {
        if (getCapacityInfo(data, floor, TYPE_ACCESSIBLE).available > 0)
        {
            floorNumber = floor;
            type = TYPE_ACCESSIBLE;
            return true;
        }
        if (getCapacityInfo(data, floor, TYPE_STANDARD).available > 0)
        {
            floorNumber = floor;
            type = TYPE_STANDARD;
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------------
// displayAvailableFloors: جدول توفر الطوابق بحسب أهلية الطالب.
// الطالب العادي لا يرى عمود Accessible حتى لا تظهر له كخيار متاح.
// recommendedFloor = الطابق المقترح لتمييزه، أو -1 بلا تمييز.
// ---------------------------------------------------------------------
void displayAvailableFloors(const SystemData& data, bool hasPermit, int recommendedFloor)
{
    cout << "\n  FLOOR AVAILABILITY - BUILDING " << BUILDING_ID << "  (available capacity)\n";
    cout << "  " << left << setw(8) << "Floor" << setw(11) << "Standard";
    if (hasPermit)
        cout << setw(12) << "Accessible";
    cout << "Status\n";
    cout << "  " << string(LINE_WIDTH - 4, '-') << "\n";

    for (int floor = 1; floor <= NUMBER_OF_FLOORS; floor++)
    {
        CapacityInfo standard   = getCapacityInfo(data, floor, TYPE_STANDARD);
        CapacityInfo accessible = getCapacityInfo(data, floor, TYPE_ACCESSIBLE);

        cout << "  " << left << setw(8) << ("F" + twoDigits(floor)) << setw(11) << standard.available;
        if (hasPermit)
            cout << setw(12) << accessible.available;

        cout << getFloorStatusForStudent(data, floor, hasPermit);
        if (floor == recommendedFloor)
            cout << "  << Recommended";
        cout << "\n";
    }
    cout << "  " << string(LINE_WIDTH - 4, '-') << "\n";
    if (!hasPermit)
        cout << "  Unavailable for you = only Accessible (permit) capacity remains.\n";
}

// ---------------------------------------------------------------------
// viewAvailableFloors: خدمة "View Available Floors" من القائمة الرئيسية.
// تعيد الحساب من آخر حالة محفوظة في كل مرة تُفتح فيها.
// ---------------------------------------------------------------------
void viewAvailableFloors(const SystemData& data, int studentIndex)
{
    printTitle("AVAILABLE FLOORS");
    bool hasPermit = data.students[studentIndex].hasAccessiblePermit;
    int floor = -1;
    string type;

    if (recommendForStudent(data, hasPermit, floor, type))
    {
        displayAvailableFloors(data, hasPermit, floor);
        printInfo("Nearest suitable floor now: Floor " + twoDigits(floor) + " (" + type + ").");
    }
    else
    {
        displayAvailableFloors(data, hasPermit, -1);
        printError("No Suitable Parking Available at the moment.");
    }
}

// =====================================================================
//                     البحث في التخصيصات
// =====================================================================

// التخصيص "نشط" إذا كان Pending أو Parked؛ Released سجل تاريخي فقط.
bool isActiveStatus(string status)
{
    return status == STATUS_PENDING || status == STATUS_PARKED;
}

// التخصيص النشط للطالب (السياسة: تخصيص نشط واحد لكل طالب). -1 إذا لا يوجد.
int findActiveAssignmentByStudent(const SystemData& data, string studentID)
{
    for (int i = 0; i < data.assignmentCount; i++)
    {
        if (data.assignments[i].studentID == studentID && isActiveStatus(data.assignments[i].status))
            return i;
    }
    return -1;
}

// التخصيص النشط لمركبة معينة. -1 إذا لا يوجد.
int findActiveAssignmentByPlate(const SystemData& data, string plate)
{
    for (int i = 0; i < data.assignmentCount; i++)
    {
        if (data.assignments[i].plateNumber == plate && isActiveStatus(data.assignments[i].status))
            return i;
    }
    return -1;
}

// التخصيص Parked الذي يشغل موقفًا معينًا. -1 إذا كان الموقف غير مشغول.
int findParkedAssignmentBySpace(const SystemData& data, string parkingID)
{
    for (int i = 0; i < data.assignmentCount; i++)
    {
        if (data.assignments[i].parkingID == parkingID && data.assignments[i].status == STATUS_PARKED)
            return i;
    }
    return -1;
}

// ---------------------------------------------------------------------
// getNextAssignmentID: رقم التخصيص التالي = أكبر رقم موجود + 1.
// نحسبه من السجلات (وليس عدادًا منفصلًا) فيبقى صحيحًا بعد إعادة التشغيل.
// ---------------------------------------------------------------------
int getNextAssignmentID(const SystemData& data)
{
    int maxID = 0;
    for (int i = 0; i < data.assignmentCount; i++)
    {
        if (data.assignments[i].assignmentID > maxID)
            maxID = data.assignments[i].assignmentID;
    }
    return maxID + 1;
}

// =====================================================================
//              المرحلة 1: دخول المبنى وحجز السعة (Pending)
// =====================================================================

// ---------------------------------------------------------------------
// chooseFloorAndType: يعرض الاقتراح الذكي ويسمح للطالب بقبوله أو تغييره.
// المعاملات floorNumber و type مراجع تحمل الاختيار النهائي.
// القيمة المرجعة: true إذا تم اختيار طابق ونوع فيهما سعة، false عند
// انعدام السعة المناسبة أو إلغاء الطالب.
// الحلقة تستمر حتى يقبل الطالب أو يختار طابقًا صالحًا أو يلغي.
// ---------------------------------------------------------------------
bool chooseFloorAndType(const SystemData& data, bool hasPermit, int& floorNumber, string& type)
{
    if (!recommendForStudent(data, hasPermit, floorNumber, type))
    {
        displayAvailableFloors(data, hasPermit, -1);
        cout << "\n";
        printCentered("No Suitable Parking Available.");
        return false;
    }

    while (true)
    {
        displayAvailableFloors(data, hasPermit, floorNumber);
        cout << "\n  Recommended: Floor " << twoDigits(floorNumber) << " - " << type << " parking\n";
        cout << "  (nearest suitable floor, searching from Floor 01 at the entrance)\n\n";

        string otherType = (type == TYPE_STANDARD) ? TYPE_ACCESSIBLE : TYPE_STANDARD;
        cout << "   1. Accept recommendation\n";
        cout << "   2. Choose another floor (" << type << " parking)\n";
        if (hasPermit)
            cout << "   3. Switch to " << otherType << " parking\n";
        cout << "   0. Cancel entry\n";

        int choice = readInteger("Enter your choice: ", 0, hasPermit ? 3 : 2);
        switch (choice)
        {
            case 0:
                printInfo("Entry cancelled.");
                return false;

            case 1:
                return true;

            case 2:
            {
                int floor = readInteger("Enter floor number (1-" + to_string(NUMBER_OF_FLOORS) + "): ",
                                        1, NUMBER_OF_FLOORS);
                if (getCapacityInfo(data, floor, type).available > 0)
                {
                    floorNumber = floor;
                    return true;
                }
                printError("Floor " + twoDigits(floor) + " has no available " + type + " capacity (" +
                           getFloorStatusForStudent(data, floor, hasPermit) + ").");
                break;   // نعود لعرض الجدول والخيارات
            }

            case 3:   // للطالب المصرح له فقط: تغيير النوع ثم إعادة الاقتراح لهذا النوع
            {
                int floor = recommendNearestFloor(data, otherType);
                if (floor == -1)
                {
                    printError("No " + otherType + " capacity is available in the building.");
                    break;
                }
                floorNumber = floor;
                type = otherType;
                printInfo("Switched to " + otherType + " parking.");
                break;
            }
        }
    }
}

// ---------------------------------------------------------------------
// createPendingAssignment: إنشاء تخصيص Pending بعد إعادة التحقق من كل
// الشروط (حتى لو تحققت منها الشاشات السابقة؛ هذه آخر نقطة قبل فتح البوابة).
// المعاملات: plate و vehicleType = المركبة التي يقودها الطالب في هذه الزيارة.
// القيمة المرجعة: true فقط إذا حُفظ سجل المركبة والتخصيص في الملفات بنجاح.
//
// شروط الدخول المعتمدة (لا يوجد شرط ملكية ولا تسجيل مسبق للمركبة):
//   1) الطالب ليس لديه تخصيص نشط      2) المركبة ليس لها تخصيص نشط
//   3) الطابق والنوع صحيحان والطالب مؤهل للنوع   4) توجد سعة متاحة فعلًا
//   5) يوجد مكان في المصفوفات
//
// خطوات الحفظ وترتيبها (مهم لسلامة البيانات):
//   أ) سجل المركبة: إن كانت جديدة نضيفها، وإن كانت موجودة نحدّث نوعها
//      و lastStudentID (معلومة فقط، ليست ملكية).
//   ب) نضيف التخصيص Pending في الذاكرة.
//   ج) نحفظ ملف المركبات أولًا ثم ملف التخصيصات.
//      لماذا هذا الترتيب؟ لو نجح حفظ المركبات وفشل حفظ التخصيصات، فإن ما
//      بقي في ملف المركبات مجرد سجل لوحة ونوع لا يضر أحدًا، أما العكس
//      فيترك تخصيصًا لمركبة غير موجودة في السجلات.
//   د) إذا فشل أي حفظ نتراجع عن كل شيء في الذاكرة، ولا تُفتح البوابة.
// ---------------------------------------------------------------------
bool createPendingAssignment(SystemData& data, int studentIndex, string plate,
                             string vehicleType, int floorNumber, string type)
{
    const Student& student = data.students[studentIndex];

    // 1) و 2) تخصيص نشط واحد فقط لكل طالب ولكل مركبة
    if (findActiveAssignmentByStudent(data, student.studentID) != -1)
    {
        printError("You already have an active parking assignment.");
        return false;
    }
    if (findActiveAssignmentByPlate(data, plate) != -1)
    {
        printError("Vehicle " + plate + " already has an active parking assignment.");
        return false;
    }
    // 3) صحة البيانات والأهلية
    if (!isValidPlate(plate) || !isValidVehicleType(vehicleType))
    {
        printError("Invalid vehicle details.");
        return false;
    }
    if (floorNumber < 1 || floorNumber > NUMBER_OF_FLOORS || !isValidParkingType(type))
    {
        printError("Invalid floor or parking type.");
        return false;
    }
    if (!canUseParkingType(student.hasAccessiblePermit, type))
    {
        printError("Your Student ID is not permitted to use " + type + " parking.");
        return false;
    }
    // 4) إعادة فحص السعة لحظة الإنشاء (Recheck capacity)
    if (getCapacityInfo(data, floorNumber, type).available <= 0)
    {
        printError("No " + type + " capacity is left on Floor " + twoDigits(floorNumber) + ".");
        return false;
    }
    // 5) حدود المصفوفات
    int vehicleIndex = findVehicleByPlate(data.vehicles, data.vehicleCount, plate);
    bool isNewVehicle = (vehicleIndex == -1);
    if (isNewVehicle && data.vehicleCount >= MAX_VEHICLES)
    {
        printError("Vehicle record storage is full. Entry cannot be recorded.");
        return false;
    }
    if (data.assignmentCount >= MAX_ASSIGNMENTS)
    {
        printError("Assignment storage is full. Entry cannot be recorded.");
        return false;
    }

    // أ) سجل المركبة (مع نسخة احتياطية للتراجع إذا كانت موجودة)
    Vehicle oldVehicle;
    if (isNewVehicle)
    {
        vehicleIndex = data.vehicleCount;
        data.vehicleCount++;
    }
    else
    {
        oldVehicle = data.vehicles[vehicleIndex];
    }
    data.vehicles[vehicleIndex].plateNumber   = plate;
    data.vehicles[vehicleIndex].vehicleType   = vehicleType;
    data.vehicles[vehicleIndex].lastStudentID = student.studentID;

    // ب) التخصيص: لا يوجد parkingID فعلي بعد، لذلك نضع "-"
    ParkingAssignment assignment;
    assignment.assignmentID         = getNextAssignmentID(data);
    assignment.studentID            = student.studentID;
    assignment.plateNumber          = plate;
    assignment.vehicleType          = vehicleType;
    assignment.floorNumber          = floorNumber;
    assignment.parkingType          = type;
    assignment.parkingID            = EMPTY_FIELD;
    assignment.entryDate            = getCurrentDate();
    assignment.entryTime            = getCurrentTime();
    assignment.confirmationDateTime = EMPTY_FIELD;
    assignment.releaseDateTime      = EMPTY_FIELD;
    assignment.status               = STATUS_PENDING;

    data.assignments[data.assignmentCount] = assignment;
    data.assignmentCount++;

    // ج) و د) الحفظ؛ لا تُفتح البوابة إلا بعد نجاحه (القاعدة 24)
    bool saved = saveVehicles(data) && saveParkingAssignments(data);
    if (!saved)
    {
        data.assignmentCount--;               // تراجع عن التخصيص
        if (isNewVehicle)
            data.vehicleCount--;              // تراجع عن المركبة الجديدة
        else
            data.vehicles[vehicleIndex] = oldVehicle;
        saveVehicles(data);                   // محاولة إعادة ملف المركبات كما كان
        printError("Could not save the parking entry. Entry was NOT granted.");
        return false;
    }
    return true;
}

// ---------------------------------------------------------------------
// enterParkingBuilding: مسار "Enter Parking Building" كاملًا، بالتسلسل المعتمد:
//   1) الرقم الجامعي تم التحقق منه في شاشة الدخول، والتصريح معروف تلقائيًا
//   2) لا يوجد تخصيص نشط للطالب + فحص سريع لوجود سعة مناسبة
//   3) بيانات المركبة الحالية (لوحة + نوع)
//   4) اقتراح أقرب طابق مناسب من الطابق 1، أو اختيار طابق آخر متاح
//   5) حجز سعة واحدة (Pending) وحفظها
//   6) بطاقة الدخول دون رقم موقف، ثم محاكاة فتح البوابة
//   7) محاكاة الوقوف داخل الطابق
//   8) الانتقال مباشرة وإلزاميًا إلى Confirm Parking Location
// ---------------------------------------------------------------------
void enterParkingBuilding(SystemData& data, int studentIndex)
{
    printTitle("ENTER PARKING BUILDING");
    const Student& student = data.students[studentIndex];

    int active = findActiveAssignmentByStudent(data, student.studentID);
    if (active != -1)
    {
        printError("You already have an active parking assignment:");
        displayAssignmentDetails(data.assignments[active]);
        printInfo("Use Find My Vehicle or Exit Parking Building.");
        closeGate();
        return;
    }

    // فحص سريع قبل طلب بيانات المركبة: إذا لم توجد أي سعة مناسبة لهذا
    // الطالب نخبره مباشرة، بدل أن يكتب بيانات مركبته ثم يُرفض دخوله.
    int testFloor = -1;
    string testType;
    if (!recommendForStudent(data, student.hasAccessiblePermit, testFloor, testType))
    {
        displayAvailableFloors(data, student.hasAccessiblePermit, -1);
        cout << "\n";
        printCentered("No Suitable Parking Available.");
        closeGate();
        return;
    }

    string plate, vehicleType;
    if (!readEntryVehicle(data, plate, vehicleType))
    {
        printInfo("Entry cancelled. No data was changed.");
        closeGate();
        return;
    }

    int floorNumber = -1;
    string type;
    if (!chooseFloorAndType(data, student.hasAccessiblePermit, floorNumber, type))
    {
        closeGate();
        return;
    }

    if (!createPendingAssignment(data, studentIndex, plate, vehicleType, floorNumber, type))
    {
        closeGate();
        return;
    }

    // التخصيص الجديد هو آخر عنصر في المصفوفة
    const ParkingAssignment& newAssignment = data.assignments[data.assignmentCount - 1];
    displayEntryConfirmation(newAssignment);
    simulateParking(newAssignment);

    // تسجيل رقم الموقف إلزامي: لا نعود إلى القائمة قبل التأكيد أو الإلغاء الصريح
    confirmParkingLocation(data, studentIndex);
}

// ---------------------------------------------------------------------
// displayEntryConfirmation: بطاقة الدخول. لا نعرض رقم موقف لأنه غير محدد بعد.
// ---------------------------------------------------------------------
void displayEntryConfirmation(const ParkingAssignment& assignment)
{
    printSystemHeader();
    printCentered("PARKING ACCESS GRANTED");
    cout << "\n";
    printField("Student ID", assignment.studentID);
    printField("Plate Number", assignment.plateNumber);
    printField("Vehicle Type", assignment.vehicleType);
    printField("Building ID", BUILDING_ID);
    printField("Selected Floor", twoDigits(assignment.floorNumber));
    printField("Parking Type", assignment.parkingType);
    printField("Entry Date", assignment.entryDate);
    printField("Entry Time", assignment.entryTime);
    cout << "\n";
    printField("Status", assignment.status);
    openGate();
    printCentered("Please park in an available space");
    printCentered("of your selected parking type.");
    cout << "\n";
    printCentered("You must confirm your actual parking");
    printCentered("number right after parking.");
    printLine('=');
}

// ---------------------------------------------------------------------
// simulateParking: محاكاة نصية لقيادة الطالب إلى الطابق ووقوفه.
// لا توجد حساسات أو كاميرات أو GPS؛ الطالب هو من يخبر النظام برقم موقفه.
// ---------------------------------------------------------------------
void simulateParking(const ParkingAssignment& assignment)
{
    cout << "\n";
    printInfo("Simulation: driving to Floor " + twoDigits(assignment.floorNumber) + " ...");
    printInfo("Park in any free " + assignment.parkingType + " space on this floor and");
    printInfo("read the space number written on the ground.");
}

// محاكاة نصية فقط؛ لا يوجد تحكم حقيقي بأي بوابة.
void openGate()
{
    cout << "\n";
    printCentered(">>>   GATE OPEN   <<<");
    cout << "\n";
}

// تعرض أن البوابة مغلقة عند رفض الدخول (لا سعة، أو فشل الحفظ، أو خطأ في البيانات).
void closeGate()
{
    printCentered("Access Gate: CLOSED");
}

// =====================================================================
//           المرحلة 2: تسجيل موقع الوقوف الفعلي (Pending -> Parked)
// =====================================================================

// ---------------------------------------------------------------------
// validateParkingConfirmation: تفحص هل يمكن تأكيد هذا الموقف لهذا التخصيص.
// القيمة المرجعة: نص فارغ "" إذا كان كل شيء صحيحًا، وإلا رسالة الخطأ.
// إرجاع رسالة الخطأ نفسها يجعل الدالة سهلة الاختبار ويوضح سبب الرفض.
// ترتيب الفحوص مهم: نبدأ بالصيغة ثم الطابق ثم الوجود ثم الأهلية ثم النوع
// ثم الإشغال، حتى تكون الرسالة الأولى هي الأكثر دقة.
// ---------------------------------------------------------------------
string validateParkingConfirmation(const SystemData& data, int assignmentIndex,
                                   string parkingID, bool hasPermit)
{
    const ParkingAssignment& assignment = data.assignments[assignmentIndex];

    if (assignment.status != STATUS_PENDING)
        return "Your entry is not waiting for a parking confirmation.";

    int floorNumber = 0, parkingNumber = 0;
    if (!parseParkingID(parkingID, floorNumber, parkingNumber))
        return "Invalid Parking ID. Use the format B01-Fxx-Pxx (floor 01-05, space 01-50).";

    if (floorNumber != assignment.floorNumber)
        return "Parking " + parkingID + " is on Floor " + twoDigits(floorNumber) +
               ", but your entry is for Floor " + twoDigits(assignment.floorNumber) + ".";

    int spaceIndex = findParkingSpace(data.spaces, data.spaceCount, parkingID);
    if (spaceIndex == -1)
        return "Parking space " + parkingID + " does not exist.";

    const ParkingSpace& space = data.spaces[spaceIndex];

    if (space.parkingType == TYPE_ACCESSIBLE && !hasPermit)
        return parkingID + " is an Accessible space. Your Student ID has no accessible parking permit.";

    if (space.parkingType != assignment.parkingType)
    {
        // "an Accessible" / "a Standard" لسلامة الجملة الإنجليزية
        string article = (space.parkingType == TYPE_ACCESSIBLE) ? "an " : "a ";
        return parkingID + " is " + article + space.parkingType + " space, but your entry reserved " +
               assignment.parkingType + " parking.";
    }

    if (!space.isAvailable || findParkedAssignmentBySpace(data, parkingID) != -1)
        return parkingID + " is already occupied. Please check the number on your space.";

    return "";
}

// ---------------------------------------------------------------------
// confirmParkingLocation: شاشة "Confirm Parking Location" الإلزامية.
// تُستدعى مباشرة بعد فتح البوابة، أو عند عودة طالب لديه تخصيص Pending.
//
// الحلقة لا تنتهي إلا بإحدى نتيجتين صريحتين:
//   - تأكيد رقم موقف صحيح وحفظه   -> الحالة Parked
//   - إلغاء صريح للدخول وتأكيده    -> الحالة Released (تعود السعة)
// لا يوجد خيار "رجوع إلى القائمة"؛ هذا يطبق قرار إلزامية تسجيل رقم الموقف.
// الإدخال الخاطئ أو فشل الحفظ لا يلغي Pending؛ نعرض الخطأ ونعيد السؤال.
// إذا أُغلق البرنامج هنا، يبقى Pending محفوظًا ويُستكمل عند الدخول التالي.
// ---------------------------------------------------------------------
void confirmParkingLocation(SystemData& data, int studentIndex)
{
    const Student& student = data.students[studentIndex];
    int a = findActiveAssignmentByStudent(data, student.studentID);
    if (a == -1 || data.assignments[a].status != STATUS_PENDING)
        return;   // لا يوجد ما يحتاج تأكيدًا

    cout << "\n";
    printLine('=');
    printCentered("CONFIRM PARKING LOCATION");
    printLine('=');
    printField("Plate Number", data.assignments[a].plateNumber);
    printField("Building", BUILDING_ID);
    printField("Floor", twoDigits(data.assignments[a].floorNumber));
    printField("Type", data.assignments[a].parkingType);
    cout << "\n";
    printInfo("Confirming your parking number is required to complete your entry.");

    while (true)
    {
        string input = readLine("Enter your actual parking number (1-" + to_string(MAX_SPACES_PER_FLOOR) +
                                ") or full Parking ID, or C to cancel this entry: ");

        // الإلغاء الصريح: نطلب تأكيدًا ثانيًا حتى لا يُلغى الحجز بالخطأ
        if (toUpperCase(input) == "C")
        {
            if (readYesNo("Cancel your entry and leave the building? The reserved capacity "
                          "will be returned. (Y/N): "))
            {
                if (cancelPendingAssignment(data, a))
                    return;
            }
            else
            {
                printInfo("Your entry is still Pending. Please enter your parking number.");
            }
            continue;
        }

        // تكوين المعرف: رقم فقط -> نستخدم طابق التخصيص، وإلا نعتبره معرفًا كاملًا
        string parkingID;
        if (isAllDigits(input))
        {
            int number = 0;
            if (!parseInteger(input, number) || number < 1 || number > MAX_SPACES_PER_FLOOR)
            {
                printError("Parking number must be between 1 and " + to_string(MAX_SPACES_PER_FLOOR) + ".");
                continue;
            }
            parkingID = buildParkingID(data.assignments[a].floorNumber, number);
        }
        else
        {
            parkingID = toUpperCase(input);
        }

        string error = validateParkingConfirmation(data, a, parkingID, student.hasAccessiblePermit);
        if (error != "")
        {
            printError(error);
            printInfo("Your entry is still Pending. Please try again.");
            continue;
        }

        // كل الشروط صحيحة: نطبق التغيير مع الاحتفاظ بنسخة للتراجع.
        // لاحظ: لا نغير أي عداد سعة. التخصيص نفسه انتقل من Pending إلى Parked،
        // فينقص Pending واحدًا ويزيد Parked واحدًا وتبقى السعة المتاحة كما هي.
        int spaceIndex = findParkingSpace(data.spaces, data.spaceCount, parkingID);
        ParkingAssignment backup = data.assignments[a];

        data.assignments[a].parkingID            = parkingID;
        data.assignments[a].status               = STATUS_PARKED;
        data.assignments[a].confirmationDateTime = getCurrentDateTime();
        data.spaces[spaceIndex].isAvailable      = false;

        // ملف التخصيصات هو المصدر الأساسي للحقيقة؛ إذا فشل حفظه نتراجع
        if (!saveParkingAssignments(data))
        {
            data.assignments[a] = backup;
            data.spaces[spaceIndex].isAvailable = true;
            printError("Could not save the assignment. Location NOT confirmed; entry is still Pending.");
            continue;
        }
        // ملف المواقف نسخة مساعدة تُعاد مزامنتها عند التشغيل إذا فشل حفظها
        if (!saveParkingSpaces(data))
            printWarning("Parking space file not updated; availability will be rebuilt at next start.");

        const ParkingSpace& space = data.spaces[spaceIndex];
        cout << "\n";
        printSuccess("Parking Location Confirmed.");
        printField("Plate Number", data.assignments[a].plateNumber);
        printField("Building", BUILDING_ID);
        printField("Floor", twoDigits(space.floorNumber));
        printField("Parking", "P" + twoDigits(space.parkingNumber));
        printField("Location", space.parkingID);
        printField("Status", STATUS_PARKED);
        printSuccess("Location saved successfully. Your entry is complete.");
        return;
    }
}

// ---------------------------------------------------------------------
// cancelPendingAssignment: إلغاء صريح لتخصيص Pending (لم يستخدم الطالب
// الموقف أو غادر قبل الوقوف). تعود السعة تلقائيًا لأن التخصيص لم يعد
// Pending، فلا يُحسب في getCapacityInfo. لا يوجد موقف فعلي يحتاج تحريرًا.
// القيمة المرجعة: true فقط إذا حُفظ الإلغاء فعليًا.
// ---------------------------------------------------------------------
bool cancelPendingAssignment(SystemData& data, int assignmentIndex)
{
    ParkingAssignment backup = data.assignments[assignmentIndex];
    data.assignments[assignmentIndex].status          = STATUS_RELEASED;
    data.assignments[assignmentIndex].releaseDateTime = getCurrentDateTime();

    if (!saveParkingAssignments(data))
    {
        data.assignments[assignmentIndex] = backup;   // تراجع
        printError("Could not save the cancellation. Your entry is still Pending.");
        return false;
    }

    const ParkingAssignment& cancelled = data.assignments[assignmentIndex];
    cout << "\n";
    printLine('=');
    printCentered("ENTRY CANCELLED");
    printLine('=');
    printField("Plate Number", cancelled.plateNumber);
    printField("Building", BUILDING_ID);
    printField("Floor", twoDigits(cancelled.floorNumber));
    printField("Parking", "Not confirmed (reserved capacity returned)");
    cout << "\n";
    printField("Status", cancelled.status);
    openGate();
    printCentered("Please exit the building. Thank you.");
    printLine('=');
    return true;
}

// ---------------------------------------------------------------------
// resumePendingEntry: تُستدعى قبل عرض قائمة الطالب.
// إذا أُغلق البرنامج قبل تأكيد الموقف، يبقى التخصيص Pending محفوظًا في
// الملف. عند دخول الطالب مجددًا نُلزمه باستكماله (تأكيد الرقم) أو إلغائه،
// ولا نعرض القائمة قبل ذلك. لا نلغي Pending تلقائيًا بمرور الوقت.
// ---------------------------------------------------------------------
void resumePendingEntry(SystemData& data, int studentIndex)
{
    int a = findActiveAssignmentByStudent(data, data.students[studentIndex].studentID);
    if (a == -1 || data.assignments[a].status != STATUS_PENDING)
        return;

    cout << "\n";
    printWarning("You have an unfinished parking entry from " + data.assignments[a].entryDate + " " +
                 data.assignments[a].entryTime + ".");
    printWarning("Actual parking number has not been confirmed yet.");
    printInfo("You must confirm your parking number or cancel the entry before");
    printInfo("using other services.");
    confirmParkingLocation(data, studentIndex);
}

// =====================================================================
//                     Find My Vehicle — العثور على المركبة
// =====================================================================

// ---------------------------------------------------------------------
// findMyVehicle: آلية البحث:
//   1) نبحث عن التخصيص النشط للطالب الحالي فقط (لا يمكن البحث عن مركبات
//      الآخرين، وهذا يحمي الخصوصية).
//   2) Parked  -> نعرض اللوحة والمبنى والطابق ورقم الموقف (من الرقم الذي
//      سجله الطالب، وليس من تتبع حقيقي).
//      Pending -> لا نخترع موقعًا؛ نعرض الطابق فقط (حالة احتياطية، لأن
//      القائمة لا تظهر أصلًا قبل استكمال Pending).
//      لا شيء  -> لا توجد مركبة متوقفة باسمه.
// ---------------------------------------------------------------------
void findMyVehicle(const SystemData& data, int studentIndex)
{
    printTitle("FIND MY VEHICLE");
    const Student& student = data.students[studentIndex];

    int a = findActiveAssignmentByStudent(data, student.studentID);
    if (a == -1)
    {
        printInfo("No vehicle is currently parked under your Student ID.");
        return;
    }

    const ParkingAssignment& assignment = data.assignments[a];
    if (assignment.status == STATUS_PENDING)
    {
        printField("Plate Number", assignment.plateNumber);
        printField("Building ID", BUILDING_ID);
        printField("Floor", twoDigits(assignment.floorNumber));
        printWarning("Actual parking number has not been confirmed yet.");
        return;
    }

    // الحالة Parked
    int floorNumber = 0, parkingNumber = 0;
    parseParkingID(assignment.parkingID, floorNumber, parkingNumber);

    printLine('=');
    printCentered("VEHICLE FOUND");
    printLine('=');
    printField("Student ID", assignment.studentID);
    printField("Plate Number", assignment.plateNumber);
    printField("Vehicle Type", assignment.vehicleType);
    printField("Building ID", BUILDING_ID);
    printField("Floor", twoDigits(assignment.floorNumber));
    printField("Parking", "P" + twoDigits(parkingNumber));
    cout << "\n";
    printField("Location", assignment.parkingID);
    printField("Status", assignment.status);
    printLine('=');
    printInfo("This location is the parking number you confirmed;");
    printInfo("the system does not track vehicles physically.");

    if (readYesNo("Show your vehicle on the floor map? (Y/N): "))
        displayFloorMap(data, assignment.floorNumber, student.hasAccessiblePermit, assignment.parkingID);
}

// =====================================================================
//                     Exit Parking Building — المغادرة
// =====================================================================

// ---------------------------------------------------------------------
// exitParkingBuilding: تحرير التخصيص Parked عند المغادرة.
// نحرر الموقف الفعلي ونغلق التخصيص Released ونحفظ.
// عودة السعة تحدث تلقائيًا: التخصيص لم يعد Parked فلا يُحسب في
// getCapacityInfo. لا نحتاج إلى أي عداد نزيده يدويًا.
// (إلغاء Pending يتم من شاشة التأكيد الإلزامية عبر cancelPendingAssignment.)
// ملاحظة: Logout لا يستدعي هذه الدالة؛ الخروج من البرنامج لا يحرر الموقف.
// ---------------------------------------------------------------------
void exitParkingBuilding(SystemData& data, int studentIndex)
{
    printTitle("EXIT PARKING BUILDING");
    const Student& student = data.students[studentIndex];

    int a = findActiveAssignmentByStudent(data, student.studentID);
    if (a == -1)
    {
        printInfo("You have no active parking assignment.");
        printInfo("No parking space was changed.");
        return;
    }
    if (data.assignments[a].status != STATUS_PARKED)
    {
        // حالة احتياطية: Pending يُستكمل أو يُلغى من شاشة التأكيد الإلزامية
        printError("Your entry is not confirmed yet. Confirm or cancel it first.");
        return;
    }

    displayAssignmentDetails(data.assignments[a]);
    if (!readYesNo("Confirm departure and release this parking space? (Y/N): "))
    {
        printInfo("No changes made. Your assignment is still Parked.");
        return;
    }

    ParkingAssignment backup = data.assignments[a];
    int spaceIndex = findParkingSpace(data.spaces, data.spaceCount, data.assignments[a].parkingID);
    if (spaceIndex != -1)
        data.spaces[spaceIndex].isAvailable = true;
    else
        printWarning("Parking space record not found; the assignment will still be released.");

    data.assignments[a].status          = STATUS_RELEASED;
    data.assignments[a].releaseDateTime = getCurrentDateTime();

    if (!saveParkingAssignments(data))
    {
        data.assignments[a] = backup;   // تراجع كامل
        if (spaceIndex != -1)
            data.spaces[spaceIndex].isAvailable = false;
        printError("Could not save the assignment. Parking was NOT released.");
        return;
    }
    if (!saveParkingSpaces(data))
        printWarning("Parking space file not updated; availability will be rebuilt at next start.");

    const ParkingAssignment& released = data.assignments[a];
    int floorNumber = 0, parkingNumber = 0;
    parseParkingID(released.parkingID, floorNumber, parkingNumber);

    cout << "\n";
    printLine('=');
    printCentered("PARKING RELEASED");
    printLine('=');
    printField("Plate Number", released.plateNumber);
    printField("Building", BUILDING_ID);
    printField("Floor", twoDigits(released.floorNumber));
    printField("Parking", "P" + twoDigits(parkingNumber));
    cout << "\n";
    printField("Status", released.status);
    openGate();
    printCentered("Thank you.");
    printLine('=');
}

// ---------------------------------------------------------------------
// displayAssignmentDetails: عرض موجز لتخصيص واحد.
// ---------------------------------------------------------------------
void displayAssignmentDetails(const ParkingAssignment& assignment)
{
    printField("Assignment ID", to_string(assignment.assignmentID));
    printField("Plate Number", assignment.plateNumber);
    printField("Vehicle Type", assignment.vehicleType);
    printField("Building", BUILDING_ID);
    printField("Floor", twoDigits(assignment.floorNumber));
    printField("Parking Type", assignment.parkingType);
    printField("Parking", assignment.parkingID == EMPTY_FIELD ? "Not confirmed yet" : assignment.parkingID);
    printField("Entry", assignment.entryDate + " " + assignment.entryTime);
    printField("Status", assignment.status);
}

// ---------------------------------------------------------------------
// displayActiveAssignmentSummary: سطر تذكير عند تسجيل الدخول إذا كان لدى
// الطالب تخصيص نشط.
// ---------------------------------------------------------------------
void displayActiveAssignmentSummary(const SystemData& data, string studentID)
{
    int a = findActiveAssignmentByStudent(data, studentID);
    if (a == -1)
        return;

    const ParkingAssignment& assignment = data.assignments[a];
    if (assignment.status == STATUS_PARKED)
        printInfo("Active parking: " + assignment.plateNumber + " is Parked at " + assignment.parkingID + ".");
    else
        printInfo("Active parking: " + assignment.plateNumber + " is Pending on Floor " +
                  twoDigits(assignment.floorNumber) + " (parking number not confirmed).");
}
