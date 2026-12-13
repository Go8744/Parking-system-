// =====================================================================
// الملف: ParkingManagement.cpp  (Parking Management Module)
// الهدف:
//   1) أدوات معرّف الموقف: إنشاء B01-F03-P07 وتحليله والبحث عنه.
//   2) إنشاء المبنى الابتدائي (250 موقفًا) عند التشغيل الأول.
//   3) خدمة الطالب: البحث عن موقف وعرض معلوماته حسب صلاحيته.
//   4) وضع الصيانة (Maintenance Mode): إضافة/تعديل/حذف المواقف.
//
// لماذا وضع الصيانة؟ متطلبات المشروع الرسمية تشترط إضافة المواقف وتعديلها
// وحذفها، لكن الطالب العادي لا يجب أن يملك هذه الصلاحية. لذلك فصلناها في
// وضع تقني محمي بمفتاح بسيط، يصل إليه المشرف على المحاكاة من شاشة الدخول.
// هذا ليس مستخدمًا جديدًا للنظام، ولا يمثل نظام أمان حقيقيًا.
// =====================================================================

#include <iostream>
#include <iomanip>
#include <string>
#include "Functions.h"

using namespace std;

// ---------------------------------------------------------------------
// buildParkingID: تكوين المعرف الكامل للموقف من الطابق والرقم.
// مثال: (3, 7) -> "B01-F03-P07"
// رقم الموقف وحده (7) غير فريد لأنه يتكرر في كل طابق، لذلك نعتمد على
// المعرف الكامل في البحث والربط بين السجلات.
// ---------------------------------------------------------------------
string buildParkingID(int floorNumber, int parkingNumber)
{
    return BUILDING_ID + "-F" + twoDigits(floorNumber) + "-P" + twoDigits(parkingNumber);
}

// ---------------------------------------------------------------------
// parseParkingID: عكس buildParkingID؛ تستخرج الطابق والرقم من المعرف.
// المعاملات: parkingID = نص بأحرف كبيرة مثل "B01-F03-P07"،
//            floorNumber و parkingNumber = (مراجع) تُعاد فيها النتيجة.
// القيمة المرجعة: true إذا كانت الصيغة صحيحة والقيم داخل المدى.
// نفحص كل جزء بموقعه: الطول 11 حرفًا، ثم الرموز الثابتة - و F و P.
// ---------------------------------------------------------------------
bool parseParkingID(string parkingID, int& floorNumber, int& parkingNumber)
{
    // الصيغة المتوقعة:  B01 - F 03 - P 07
    // المواقع:          012 3 4 56 7 8 9 10
    if (parkingID.length() != 11)
        return false;
    if (parkingID.substr(0, 3) != BUILDING_ID)
        return false;
    if (parkingID[3] != '-' || parkingID[4] != 'F' || parkingID[7] != '-' || parkingID[8] != 'P')
        return false;

    int floorValue = 0, numberValue = 0;
    if (!parseInteger(parkingID.substr(5, 2), floorValue) ||
        !parseInteger(parkingID.substr(9, 2), numberValue))
        return false;

    if (floorValue < 1 || floorValue > NUMBER_OF_FLOORS)
        return false;
    if (numberValue < 1 || numberValue > MAX_SPACES_PER_FLOOR)
        return false;

    floorNumber = floorValue;
    parkingNumber = numberValue;
    return true;
}

// ---------------------------------------------------------------------
// findParkingSpace: بحث خطي عن موقف بالمعرف الكامل.
// القيمة المرجعة: index الموقف أو -1.
// ---------------------------------------------------------------------
int findParkingSpace(const ParkingSpace spaces[], int spaceCount, string parkingID)
{
    for (int i = 0; i < spaceCount; i++)
    {
        if (spaces[i].parkingID == parkingID)
            return i;
    }
    return -1;
}

// ---------------------------------------------------------------------
// buildLocationText: يحقق متطلب "Location" في وصف المشروع الرسمي.
// بدل تخزين الموقع في حقل منفصل قد يتعارض مع الطابق والرقم، نشتقه منهما.
// ---------------------------------------------------------------------
string buildLocationText(const ParkingSpace& space)
{
    return "Building " + BUILDING_ID + ", Floor " + twoDigits(space.floorNumber) +
           ", Space P" + twoDigits(space.parkingNumber);
}

// النوعان الوحيدان المسموح بهما في النظام.
bool isValidParkingType(string type)
{
    return type == TYPE_STANDARD || type == TYPE_ACCESSIBLE;
}

// ---------------------------------------------------------------------
// getTypeQuota: الحد الأعلى المعتمد لعدد المواقف من نوع معين في الطابق الواحد.
// Standard = 40 و Accessible = 10 (التصميم المعتمد نهائيًا من المجموعة).
// ---------------------------------------------------------------------
int getTypeQuota(string type)
{
    if (type == TYPE_ACCESSIBLE)
        return ACCESSIBLE_SPACES_PER_FLOOR;
    return STANDARD_SPACES_PER_FLOOR;
}

// ---------------------------------------------------------------------
// hasTypeQuota: هل يمكن إضافة موقف آخر من هذا النوع في هذا الطابق دون
// تجاوز التوزيع المعتمد؟ نعدّ المواقف الموجودة فعلًا من السجلات.
// مثال: بعد حذف B01-F02-P45 يصبح في الطابق 2 تسعة مواقف Accessible،
// فتسمح الدالة بإضافة موقف Accessible واحد فقط (إعادة الإضافة ضمن الحد).
// ---------------------------------------------------------------------
bool hasTypeQuota(const SystemData& data, int floorNumber, string type)
{
    return countSpacesByFloorAndType(data, floorNumber, type) < getTypeQuota(type);
}

// ---------------------------------------------------------------------
// initializeDefaultSpaces: إنشاء التوزيع الابتدائي المعتمد للمبنى.
// حلقتان متداخلتان: الخارجية للطوابق (1..5) والداخلية للمواقف (1..50).
// المواقف P01..P40 عادية، و P41..P50 لذوي الإعاقة، وكلها متاحة.
// تُستدعى فقط إذا لم يوجد ملف مواقف صالح (التشغيل الأول).
// ---------------------------------------------------------------------
void initializeDefaultSpaces(SystemData& data)
{
    data.spaceCount = 0;
    int spacesPerFloor = STANDARD_SPACES_PER_FLOOR + ACCESSIBLE_SPACES_PER_FLOOR;   // = 50

    for (int floor = 1; floor <= NUMBER_OF_FLOORS; floor++)
    {
        for (int number = 1; number <= spacesPerFloor; number++)
        {
            ParkingSpace space;
            space.parkingID     = buildParkingID(floor, number);
            space.floorNumber   = floor;
            space.parkingNumber = number;
            space.parkingType   = (number <= STANDARD_SPACES_PER_FLOOR) ? TYPE_STANDARD
                                                                       : TYPE_ACCESSIBLE;
            space.isAvailable   = true;

            data.spaces[data.spaceCount] = space;
            data.spaceCount++;
        }
    }
}

// ---------------------------------------------------------------------
// displayParkingInformation: عرض بيانات موقف واحد.
// studentIndex = الطالب الذي يشاهد (أو -1 في وضع الصيانة).
// الخصوصية: لا نعرض أبدًا رقم لوحة أو رقم جامعي لمركبة متوقفة في الموقف،
// إلا إذا كانت مركبة الطالب نفسه.
// ---------------------------------------------------------------------
void displayParkingInformation(const SystemData& data, int spaceIndex, int studentIndex)
{
    const ParkingSpace& space = data.spaces[spaceIndex];

    printLine('-');
    printCentered("PARKING SPACE INFORMATION");
    printLine('-');
    printField("Parking ID", space.parkingID);
    printField("Building ID", BUILDING_ID + " (" + BUILDING_NAME + ")");
    printField("Floor", twoDigits(space.floorNumber));
    printField("Parking Number", "P" + twoDigits(space.parkingNumber));
    printField("Location", buildLocationText(space));
    printField("Parking Type", space.parkingType);

    // وضع الصيانة: نعرض الحالة كما هي
    if (studentIndex < 0)
    {
        printField("Availability", space.isAvailable ? AVAILABLE_TEXT : OCCUPIED_TEXT);
        printLine('-');
        return;
    }

    const Student& student = data.students[studentIndex];

    // موقف لذوي الإعاقة وطالب بلا تصريح: لا نعرضه كخيار متاح له
    if (space.parkingType == TYPE_ACCESSIBLE && !student.hasAccessiblePermit)
    {
        printField("Availability", "Not available to you");
        printInfo("This space is reserved for students with an accessible parking permit.");
        printLine('-');
        return;
    }

    printField("Availability", space.isAvailable ? AVAILABLE_TEXT : OCCUPIED_TEXT);

    // هل مركبة الطالب نفسه متوقفة هنا؟
    int active = findActiveAssignmentByStudent(data, student.studentID);
    if (active != -1 && data.assignments[active].status == STATUS_PARKED &&
        data.assignments[active].parkingID == space.parkingID)
    {
        printSuccess("Your vehicle is parked in this space.");
    }
    printLine('-');
    printInfo("Search shows information only. Spaces are chosen after entering the building.");
}

// ---------------------------------------------------------------------
// searchParkingSpace: خدمة الطالب للبحث عن موقف (متطلب رسمي).
// طريقتان: بالمعرف الكامل، أو بالطابق ورقم الموقف.
// ---------------------------------------------------------------------
void searchParkingSpace(const SystemData& data, int studentIndex)
{
    printTitle("SEARCH PARKING SPACE");
    cout << "   1. Search by Parking ID (e.g. B01-F03-P07)\n";
    cout << "   2. Search by Floor and Parking Number\n";
    cout << "   0. Back\n";
    int choice = readInteger("Enter your choice: ", 0, 2);
    if (choice == 0)
        return;

    string parkingID;
    if (choice == 1)
    {
        parkingID = toUpperCase(readLine("Enter Parking ID: "));
        int floorNumber = 0, parkingNumber = 0;
        if (!parseParkingID(parkingID, floorNumber, parkingNumber))
        {
            printError("Invalid Parking ID. Use the format B01-Fxx-Pxx (floor 01-05, space 01-50).");
            return;
        }
    }
    else
    {
        int floorNumber   = readInteger("Enter floor number (1-" + to_string(NUMBER_OF_FLOORS) + "): ",
                                        1, NUMBER_OF_FLOORS);
        int parkingNumber = readInteger("Enter parking number (1-" + to_string(MAX_SPACES_PER_FLOOR) + "): ",
                                        1, MAX_SPACES_PER_FLOOR);
        parkingID = buildParkingID(floorNumber, parkingNumber);
    }

    int index = findParkingSpace(data.spaces, data.spaceCount, parkingID);
    if (index == -1)
    {
        printError("Parking space " + parkingID + " does not exist.");
        return;
    }
    displayParkingInformation(data, index, studentIndex);
}

// ---------------------------------------------------------------------
// insertParkingSpaceSorted: إدخال موقف جديد مع الحفاظ على الترتيب
// (حسب الطابق ثم الرقم) حتى يبقى الملف والقوائم مرتبة.
// الخطوات: نجد أول موقف "أكبر" من الجديد، نزيح ما بعده لليمين، ثم نضعه.
// شرط مسبق: المصفوفة ليست ممتلئة (يتحقق منه المستدعي).
// القيمة المرجعة: index الذي وُضع فيه الموقف.
// ---------------------------------------------------------------------
int insertParkingSpaceSorted(SystemData& data, ParkingSpace space)
{
    int position = data.spaceCount;   // افتراضيًا في النهاية
    for (int i = 0; i < data.spaceCount; i++)
    {
        const ParkingSpace& current = data.spaces[i];
        bool currentIsAfter = (current.floorNumber > space.floorNumber) ||
                              (current.floorNumber == space.floorNumber &&
                               current.parkingNumber > space.parkingNumber);
        if (currentIsAfter)
        {
            position = i;
            break;
        }
    }

    for (int i = data.spaceCount; i > position; i--)
        data.spaces[i] = data.spaces[i - 1];

    data.spaces[position] = space;
    data.spaceCount++;
    return position;
}

// removeParkingSpaceAt: حذف عنصر بإزاحة العناصر التالية لليسار.
void removeParkingSpaceAt(SystemData& data, int index)
{
    for (int i = index; i < data.spaceCount - 1; i++)
        data.spaces[i] = data.spaces[i + 1];
    data.spaceCount--;
}

// =====================================================================
//                       وضع الصيانة (Maintenance Mode)
// =====================================================================

// ---------------------------------------------------------------------
// maintenanceLogin: يطلب مفتاح الصيانة مرة واحدة.
// المفتاح مكتوب في Constants.h؛ هذه حماية تعليمية فقط تمنع الطالب العادي
// من الوصول بالخطأ إلى أدوات تعديل المبنى، وليست حماية حقيقية.
// ---------------------------------------------------------------------
bool maintenanceLogin()
{
    printTitle("MAINTENANCE MODE - AUTHORIZATION");
    string key = readLine("Enter maintenance key: ");
    if (key != MAINTENANCE_KEY)
    {
        printError("Invalid maintenance key. Access denied.");
        return false;
    }
    printSuccess("Maintenance mode opened.");
    return true;
}

// ---------------------------------------------------------------------
// readSpaceForMaintenance: دالة مساعدة داخلية؛ تطلب معرف موقف وتبحث عنه.
// القيمة المرجعة: index الموقف أو -1 (إلغاء أو غير موجود أو صيغة خاطئة).
// ---------------------------------------------------------------------
static int readSpaceForMaintenance(const SystemData& data)
{
    string parkingID = toUpperCase(readLine("Enter Parking ID (e.g. B01-F05-P50), or 0 to cancel: "));
    if (parkingID == "0")
        return -1;

    int floorNumber = 0, parkingNumber = 0;
    if (!parseParkingID(parkingID, floorNumber, parkingNumber))
    {
        printError("Invalid Parking ID format.");
        return -1;
    }
    int index = findParkingSpace(data.spaces, data.spaceCount, parkingID);
    if (index == -1)
        printError("Parking space " + parkingID + " does not exist.");
    return index;
}

// isSpaceOccupied: دالة مساعدة؛ الموقف مشغول إذا كان عليه تخصيص Parked.
// static تعني أن الدالة خاصة بهذا الملف فقط، ولا تستدعيها الملفات الأخرى.
static bool isSpaceOccupied(const SystemData& data, const ParkingSpace& space)
{
    if (!space.isAvailable || findParkedAssignmentBySpace(data, space.parkingID) != -1)
    {
        printError("Parking space " + space.parkingID + " is occupied by a parked vehicle.");
        printError("It cannot be changed or deleted while it is occupied.");
        return true;
    }
    return false;
}

// ---------------------------------------------------------------------
// canRemoveCapacity: دالة مساعدة داخلية تجيب عن سؤال:
// "هل يمكن إنقاص موقف واحد من نوع معين في طابق معين؟"
// يُستخدم عند حذف موقف أو تغيير نوعه، لأن الحالتين تنقصان سعة النوع القديم.
// الشرط: السعة المتاحة (بعد طرح Parked و Pending) يجب أن تكون 1 على الأقل،
// وإلا سنصبح بسعة أقل من عدد الطلاب الذين حُجزت لهم سعة بالفعل.
// ---------------------------------------------------------------------
static bool canRemoveCapacity(const SystemData& data, const ParkingSpace& space)
{
    // 1) موقف مشغول فعليًا لا يُحذف ولا يُغيَّر نوعه ولا موقعه
    if (isSpaceOccupied(data, space))
        return false;

    // 2) لا نسمح بأن تصبح السعة أقل من Parked + Pending
    CapacityInfo capacity = getCapacityInfo(data, space.floorNumber, space.parkingType);
    if (capacity.available < 1)
    {
        printError("Floor " + twoDigits(space.floorNumber) + " " + space.parkingType +
                   " capacity is fully reserved (" + to_string(capacity.parked) + " parked + " +
                   to_string(capacity.pending) + " pending of " + to_string(capacity.total) + " spaces).");
        printError("Removing this space would leave less capacity than active assignments.");
        return false;
    }
    return true;
}

// ---------------------------------------------------------------------
// displayParkingSpacesList: عرض المواقف مع تصفية حسب الطابق والحالة.
// يحقق متطلب "Show available/occupied parking spaces" بصورة جدولية.
// ---------------------------------------------------------------------
void displayParkingSpacesList(const SystemData& data)
{
    printTitle("PARKING SPACES LIST");
    int floorFilter = readInteger("Floor (1-" + to_string(NUMBER_OF_FLOORS) + ", 0 = all floors): ",
                                  0, NUMBER_OF_FLOORS);
    cout << "   1. All spaces   2. Available only   3. Occupied only\n";
    int statusFilter = readInteger("Select filter: ", 1, 3);

    cout << "\n  " << left << setw(14) << "Parking ID" << setw(7) << "Floor" << setw(6) << "No."
         << setw(12) << "Type" << "Status\n";
    cout << "  " << string(LINE_WIDTH - 4, '-') << "\n";

    int shown = 0;
    for (int i = 0; i < data.spaceCount; i++)
    {
        const ParkingSpace& s = data.spaces[i];
        if (floorFilter != 0 && s.floorNumber != floorFilter)
            continue;   // continue: تخطَّ هذا الموقف وانتقل للتالي
        if (statusFilter == 2 && !s.isAvailable)
            continue;
        if (statusFilter == 3 && s.isAvailable)
            continue;

        cout << "  " << left << setw(14) << s.parkingID << setw(7) << twoDigits(s.floorNumber)
             << setw(6) << ("P" + twoDigits(s.parkingNumber)) << setw(12) << s.parkingType
             << (s.isAvailable ? AVAILABLE_TEXT : OCCUPIED_TEXT) << "\n";
        shown++;
    }
    cout << "  " << string(LINE_WIDTH - 4, '-') << "\n";
    cout << "  Spaces shown: " << shown << "\n";
}

// ---------------------------------------------------------------------
// addParkingSpace: إضافة موقف جديد (متطلب رسمي).
// القيود: الطابق 1..5 والرقم 1..50 (readInteger يرفض ما خارج المدى)،
// والمعرف غير مكرر، ولا يتجاوز عدد مواقف النوع في الطابق الحد المعتمد
// (40 Standard و 10 Accessible). لذلك لا يمكن إلا "إعادة إضافة" موقف
// حُذف سابقًا، ولا يتجاوز الطابق 50 موقفًا ولا المبنى 250 موقفًا.
// ---------------------------------------------------------------------
void addParkingSpace(SystemData& data)
{
    printTitle("ADD PARKING SPACE");
    int floorNumber   = readInteger("Floor number (1-" + to_string(NUMBER_OF_FLOORS) + "): ",
                                    1, NUMBER_OF_FLOORS);
    int parkingNumber = readInteger("Parking number (1-" + to_string(MAX_SPACES_PER_FLOOR) + "): ",
                                    1, MAX_SPACES_PER_FLOOR);
    string parkingID = buildParkingID(floorNumber, parkingNumber);

    if (findParkingSpace(data.spaces, data.spaceCount, parkingID) != -1)
    {
        printError("Parking space " + parkingID + " already exists. Duplicate IDs are not allowed.");
        return;
    }
    if (data.spaceCount >= MAX_PARKING_SPACES)
    {
        printError("Parking space storage is full.");
        return;
    }

    cout << "   1. " << TYPE_STANDARD << "\n   2. " << TYPE_ACCESSIBLE << "\n";
    int typeChoice = readInteger("Parking type: ", 1, 2);
    string type = (typeChoice == 1) ? TYPE_STANDARD : TYPE_ACCESSIBLE;

    // التوزيع المعتمد: لا يتجاوز الطابق 40 Standard و 10 Accessible
    if (!hasTypeQuota(data, floorNumber, type))
    {
        printError("Floor " + twoDigits(floorNumber) + " already has " + to_string(getTypeQuota(type)) +
                   " " + type + " spaces (approved maximum). The space was NOT added.");
        return;
    }

    ParkingSpace space;
    space.parkingID     = parkingID;
    space.floorNumber   = floorNumber;
    space.parkingNumber = parkingNumber;
    space.parkingType   = type;
    space.isAvailable   = true;

    int position = insertParkingSpaceSorted(data, space);
    if (!saveParkingSpaces(data))
    {
        removeParkingSpaceAt(data, position);   // تراجع
        printError("Could not save parking data. The space was NOT added.");
        return;
    }

    printSuccess("Parking space " + parkingID + " (" + space.parkingType + ") added.");
    printInfo("Floor " + twoDigits(floorNumber) + " now has " +
              to_string(countSpacesByFloorAndType(data, floorNumber, TYPE_STANDARD)) + " Standard and " +
              to_string(countSpacesByFloorAndType(data, floorNumber, TYPE_ACCESSIBLE)) + " Accessible spaces.");
}

// ---------------------------------------------------------------------
// updateParkingSpace: تعديل بيانات موقف (متطلب رسمي "Update parking").
// خياران، وكلاهما يحافظ على التوزيع المعتمد والتخصيصات:
//   1) تغيير النوع: يزيد النوع الجديد واحدًا وينقص القديم واحدًا، لذلك نشترط
//      أن يكون للنوع الجديد مكان ضمن حده في الطابق (hasTypeQuota)، وأن يبقى
//      النوع القديم كافيًا للتخصيصات النشطة (canRemoveCapacity).
//      في المبنى الكامل (40 + 10) لا يمكن تغيير النوع إلا بعد حذف موقف.
//   2) تغيير الموقع (الطابق و/أو الرقم): المعرف B01-Fxx-Pxx يتغير تبعًا له.
//      نشترط ألا يكون الموقف مشغولًا، وأن يكون المعرف الجديد غير مستخدم، وإذا
//      تغير الطابق: مكان ضمن حد النوع في الطابق الجديد وسعة كافية في القديم.
// التخصيصات السابقة Released تحتفظ بالمعرف القديم كلقطة تاريخية.
// ---------------------------------------------------------------------
void updateParkingSpace(SystemData& data)
{
    printTitle("UPDATE PARKING SPACE");
    int index = readSpaceForMaintenance(data);
    if (index == -1)
        return;

    displayParkingInformation(data, index, -1);
    ParkingSpace oldSpace = data.spaces[index];   // نسخة للتراجع

    cout << "   1. Change parking type\n";
    cout << "   2. Change location (floor / parking number)\n";
    cout << "   0. Cancel\n";
    int choice = readInteger("Enter your choice: ", 0, 2);
    if (choice == 0)
        return;

    if (choice == 1)
    {
        string newType = (oldSpace.parkingType == TYPE_STANDARD) ? TYPE_ACCESSIBLE : TYPE_STANDARD;
        if (!hasTypeQuota(data, oldSpace.floorNumber, newType))
        {
            printError("Floor " + twoDigits(oldSpace.floorNumber) + " already has " +
                       to_string(getTypeQuota(newType)) + " " + newType + " spaces (approved maximum).");
            printError("The type cannot be changed. No changes were made.");
            return;
        }
        if (!canRemoveCapacity(data, oldSpace))
            return;
        if (!readYesNo("Change " + oldSpace.parkingID + " from " + oldSpace.parkingType + " to " +
                       newType + "? (Y/N): "))
        {
            printInfo("No changes made.");
            return;
        }

        data.spaces[index].parkingType = newType;
        if (!saveParkingSpaces(data))
        {
            data.spaces[index] = oldSpace;   // تراجع
            printError("Could not save parking data. The update was cancelled.");
            return;
        }
        printSuccess("Parking space " + oldSpace.parkingID + " is now " + newType + ".");
        return;
    }

    // choice == 2: تغيير الموقع
    if (isSpaceOccupied(data, oldSpace))
        return;

    int newFloor  = readInteger("New floor number (1-" + to_string(NUMBER_OF_FLOORS) + "): ",
                                1, NUMBER_OF_FLOORS);
    int newNumber = readInteger("New parking number (1-" + to_string(MAX_SPACES_PER_FLOOR) + "): ",
                                1, MAX_SPACES_PER_FLOOR);
    string newID = buildParkingID(newFloor, newNumber);

    if (newID == oldSpace.parkingID)
    {
        printInfo("The new location is the same as the current one. No changes were made.");
        return;
    }
    if (findParkingSpace(data.spaces, data.spaceCount, newID) != -1)
    {
        printError("Parking space " + newID + " already exists. No changes were made.");
        return;
    }
    if (newFloor != oldSpace.floorNumber)
    {
        if (!hasTypeQuota(data, newFloor, oldSpace.parkingType))
        {
            printError("Floor " + twoDigits(newFloor) + " already has " +
                       to_string(getTypeQuota(oldSpace.parkingType)) + " " + oldSpace.parkingType +
                       " spaces (approved maximum). No changes were made.");
            return;
        }
        if (!canRemoveCapacity(data, oldSpace))
            return;
    }
    if (!readYesNo("Move " + oldSpace.parkingID + " to " + newID + "? (Y/N): "))
    {
        printInfo("No changes made.");
        return;
    }

    ParkingSpace newSpace = oldSpace;
    newSpace.parkingID     = newID;
    newSpace.floorNumber   = newFloor;
    newSpace.parkingNumber = newNumber;

    // نحذف القديم ثم نضيف الجديد في مكانه الصحيح حسب الترتيب
    removeParkingSpaceAt(data, index);
    int position = insertParkingSpaceSorted(data, newSpace);
    if (!saveParkingSpaces(data))
    {
        removeParkingSpaceAt(data, position);      // تراجع كامل
        insertParkingSpaceSorted(data, oldSpace);
        printError("Could not save parking data. The update was cancelled.");
        return;
    }
    printSuccess("Parking space " + oldSpace.parkingID + " moved to " + newID + " (" +
                 newSpace.parkingType + ").");
}

// ---------------------------------------------------------------------
// deleteParkingSpace: حذف موقف (متطلب رسمي).
// ممنوع حذف موقف مشغول أو موقف يؤدي حذفه إلى سعة أقل من التخصيصات النشطة.
// السجلات التاريخية التي تذكر هذا الموقف تبقى كما هي لأنها لقطة من الماضي.
// ---------------------------------------------------------------------
void deleteParkingSpace(SystemData& data)
{
    printTitle("DELETE PARKING SPACE");
    int index = readSpaceForMaintenance(data);
    if (index == -1)
        return;

    displayParkingInformation(data, index, -1);
    ParkingSpace space = data.spaces[index];

    if (!canRemoveCapacity(data, space))
        return;

    if (!readYesNo("Delete parking space " + space.parkingID + "? (Y/N): "))
    {
        printInfo("Deletion cancelled.");
        return;
    }

    removeParkingSpaceAt(data, index);
    if (!saveParkingSpaces(data))
    {
        insertParkingSpaceSorted(data, space);   // تراجع
        printError("Could not save parking data. The space was NOT deleted.");
        return;
    }
    printSuccess("Parking space " + space.parkingID + " deleted.");
}

// ---------------------------------------------------------------------
// displayAssignmentRecords: عرض سجل التخصيصات (نشطة وتاريخية) للمراجعة
// والاختبار. هذا متاح في وضع الصيانة فقط وليس في واجهة الطالب.
// ---------------------------------------------------------------------
void displayAssignmentRecords(const SystemData& data)
{
    printTitle("ASSIGNMENT RECORDS");
    cout << "   1. All records   2. Active only (Pending/Parked)   3. Released only\n";
    int filter = readInteger("Select filter: ", 1, 3);

    cout << "\n " << left << setw(5) << "ID" << setw(11) << "Student" << setw(11) << "Plate"
         << setw(4) << "Fl" << setw(11) << "Type" << setw(13) << "Parking"
         << setw(17) << "Entry" << "Status\n";
    cout << " " << string(80, '-') << "\n";

    int shown = 0;
    for (int i = 0; i < data.assignmentCount; i++)
    {
        const ParkingAssignment& a = data.assignments[i];
        bool active = isActiveStatus(a.status);
        if (filter == 2 && !active)
            continue;
        if (filter == 3 && active)
            continue;

        cout << " " << left << setw(5) << a.assignmentID << setw(11) << a.studentID
             << setw(11) << a.plateNumber << setw(4) << twoDigits(a.floorNumber)
             << setw(11) << a.parkingType << setw(13) << a.parkingID
             << setw(17) << (a.entryDate + " " + a.entryTime) << a.status << "\n";
        shown++;
    }
    cout << " " << string(80, '-') << "\n";
    cout << "  Records shown: " << shown << " of " << data.assignmentCount << "\n";
}

// ---------------------------------------------------------------------
// runConsistencyCheck: "إجراء التصحيح المنظم".
// بدل السماح بتعديل حالة Available/Occupied يدويًا (وهذا قد يناقض
// التخصيصات)، نفحص البيانات ونعيد بناء حالة المواقف من التخصيصات Parked،
// لأنها المصدر الأساسي للحقيقة في هذا التصميم.
// ---------------------------------------------------------------------
void runConsistencyCheck(SystemData& data)
{
    printTitle("DATA CONSISTENCY CHECK");
    int problems = checkDataConsistency(data, true);

    // نعد المواقف التي لا تتطابق حالتها مع التخصيصات Parked
    int mismatches = 0;
    for (int i = 0; i < data.spaceCount; i++)
    {
        bool shouldBeAvailable = (findParkedAssignmentBySpace(data, data.spaces[i].parkingID) == -1);
        if (data.spaces[i].isAvailable != shouldBeAvailable)
            mismatches++;
    }

    if (problems == 0)
    {
        printSuccess("No consistency problems found.");
        return;
    }
    printWarning(to_string(problems) + " problem(s) found. Records were not changed automatically.");

    if (mismatches > 0 &&
        readYesNo("Rebuild parking availability from Parked assignments? (Y/N): "))
    {
        int changed = synchronizeAvailability(data);
        if (saveParkingSpaces(data))
            printSuccess(to_string(changed) + " parking availability value(s) corrected and saved.");
        else
            printError("Availability corrected in memory, but the file could not be saved.");
    }
}

// ---------------------------------------------------------------------
// runMaintenanceMode: قائمة وضع الصيانة (حلقة + switch).
// ---------------------------------------------------------------------
void runMaintenanceMode(SystemData& data)
{
    if (!maintenanceLogin())
        return;

    bool back = false;
    while (!back)
    {
        printTitle("MAINTENANCE MODE");
        cout << "  Technical tool for building records - not a student service.\n\n";
        cout << "   1. Display Parking Spaces (all / available / occupied)\n";
        cout << "   2. Add Parking Space\n";
        cout << "   3. Update Parking Space (type / location)\n";
        cout << "   4. Delete Parking Space\n";
        cout << "   5. View Assignment Records\n";
        cout << "   6. Check Data Consistency\n";
        cout << "   0. Exit Maintenance Mode\n";
        printLine('-');

        int choice = readInteger("Enter your choice: ", 0, 6);
        switch (choice)
        {
            case 1: displayParkingSpacesList(data); break;
            case 2: addParkingSpace(data); break;
            case 3: updateParkingSpace(data); break;
            case 4: deleteParkingSpace(data); break;
            case 5: displayAssignmentRecords(data); break;
            case 6: runConsistencyCheck(data); break;
            case 0: back = true; break;
        }
    }
}
