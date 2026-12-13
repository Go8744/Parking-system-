// =====================================================================
// الملف: VehicleManagement.cpp  (Vehicle Management Module)
// الهدف: إدارة "سجلات المركبات" (رقم اللوحة + النوع) وقراءة بيانات المركبة
//        عند دخول المبنى.
//
// القرار المعتمد من المجموعة (مهم جدًا لفهم هذا الملف):
//   - التصريح بالدخول مرتبط بالرقم الجامعي وليس بالمركبة.
//   - لا توجد "ملكية" للمركبة، ولا تسجيل مسبق إلزامي، ولا حد لعدد المركبات.
//     الطالب قد يدخل اليوم بسيارته وغدًا بسيارة والده أو بسيارة مستأجرة.
//   - عند الدخول يكتب الطالب رقم لوحة المركبة التي يقودها ونوعها؛ إذا كانت
//     اللوحة موجودة في السجلات نسترجع نوعها ونطلب تأكيده بدل إنشاء سجل مكرر.
//   - العلاقة بين الطالب والمركبة في كل زيارة يحفظها سجل التخصيص
//     ParkingAssignment (رقم اللوحة ونوعها وقت الدخول = "لقطة").
//
// قواعد سلامة السجلات:
//   1) رقم اللوحة فريد في سجلات المركبات بعد التوحيد (normalizePlate).
//   2) لا يُعدَّل سجل مركبة ولا يُحذف إذا كان لها تخصيص نشط (Pending/Parked)،
//      لأن الزيارة الحالية تعتمد عليه.
//   3) التخصيصات السابقة Released تحتفظ باللوحة والنوع كما كانا وقت الزيارة،
//      لذلك تعديل سجل المركبة أو حذفه لا يفسد التاريخ أبدًا.
//   4) نحفظ الملف بعد كل تغيير ناجح، وإذا فشل الحفظ نلغي التغيير من الذاكرة
//      حتى لا نعرض نجاحًا غير حقيقي.
// =====================================================================

#include <iostream>
#include <iomanip>
#include <string>
#include "Functions.h"

using namespace std;

// ---------------------------------------------------------------------
// normalizePlate: توحيد رقم اللوحة قبل الحفظ أو المقارنة.
// نحول الأحرف إلى كبيرة ونحذف المسافات والشرطات، فتصبح كل الصيغ التالية
// لوحة واحدة: "abc 1234" و "ABC-1234" و "ABC1234"  ->  "ABC1234".
// بدون هذا التوحيد يمكن تسجيل المركبة نفسها مرتين بصيغتين مختلفتين،
// أو إدخال المركبة نفسها بتخصيصين نشطين.
// ---------------------------------------------------------------------
string normalizePlate(string plate)
{
    string result = "";
    plate = toUpperCase(plate);

    for (int i = 0; i < (int)plate.length(); i++)
    {
        char c = plate[i];
        if (c != ' ' && c != '-' && c != '\t')
            result += c;   // نضيف كل حرف ما عدا المسافة والشرطة
    }
    return result;
}

// ---------------------------------------------------------------------
// isValidPlate: تتحقق من لوحة "موحّدة": أحرف إنجليزية وأرقام فقط،
// بطول من 3 إلى 10، وتحتوي رقمًا واحدًا على الأقل.
// ---------------------------------------------------------------------
bool isValidPlate(string plate)
{
    int length = (int)plate.length();
    if (length < MIN_PLATE_LENGTH || length > MAX_PLATE_LENGTH)
        return false;

    bool hasDigit = false;
    for (int i = 0; i < length; i++)
    {
        char c = plate[i];
        bool isLetter = (c >= 'A' && c <= 'Z');
        bool isDigit  = (c >= '0' && c <= '9');

        if (!isLetter && !isDigit)
            return false;   // رمز غير مسموح مثل | أو @ أو حرف عربي
        if (isDigit)
            hasDigit = true;
    }
    return hasDigit;
}

// ---------------------------------------------------------------------
// isValidVehicleType: هل النوع من القائمة الثابتة VEHICLE_TYPES؟
// نستخدمها عند قراءة الملفات حتى لا يدخل نوع غير معروف إلى البيانات.
// ---------------------------------------------------------------------
bool isValidVehicleType(string type)
{
    for (int i = 0; i < VEHICLE_TYPE_COUNT; i++)
    {
        if (VEHICLE_TYPES[i] == type)
            return true;
    }
    return false;
}

// ---------------------------------------------------------------------
// findVehicleByPlate: بحث خطي عن لوحة داخل مصفوفة المركبات.
// القيمة المرجعة: index المركبة أو -1. اللوحة يجب أن تكون موحدة مسبقًا.
// ---------------------------------------------------------------------
int findVehicleByPlate(const Vehicle vehicles[], int vehicleCount, string plate)
{
    for (int i = 0; i < vehicleCount; i++)
    {
        if (vehicles[i].plateNumber == plate)
            return i;
    }
    return -1;
}

// ---------------------------------------------------------------------
// readVehicleType: يختار الطالب نوع المركبة من قائمة مرقمة.
// القائمة مأخوذة من المصفوفة الثابتة VEHICLE_TYPES في Constants.h،
// فلا يكتب الطالب نصًا حرًا (بيانات موحدة، ولا يدخل الرمز "|" إلى الملف).
// ---------------------------------------------------------------------
string readVehicleType()
{
    cout << "  Vehicle types:\n";
    for (int i = 0; i < VEHICLE_TYPE_COUNT; i++)
        cout << "   " << (i + 1) << ". " << VEHICLE_TYPES[i] << "\n";

    int choice = readInteger("Select vehicle type (1-" + to_string(VEHICLE_TYPE_COUNT) + "): ",
                             1, VEHICLE_TYPE_COUNT);
    return VEHICLE_TYPES[choice - 1];   // القائمة تبدأ من 1 والمصفوفة من 0
}

// ---------------------------------------------------------------------
// readPlateNumber: يكرر طلب رقم اللوحة حتى يصبح صالحًا، أو يكتب الطالب 0.
// القيمة المرجعة: اللوحة بعد التوحيد، أو نص فارغ "" إذا اختار الإلغاء.
// ---------------------------------------------------------------------
string readPlateNumber(string prompt)
{
    while (true)
    {
        string input = readLine(prompt);
        if (input == "0")
            return "";

        string plate = normalizePlate(input);
        if (isValidPlate(plate))
            return plate;

        printError("Invalid plate number. Use 3-10 English letters/digits, including at least one digit.");
    }
}

// ---------------------------------------------------------------------
// readEntryVehicle: قراءة بيانات المركبة التي يقودها الطالب الآن (عند الدخول).
// المعاملات plate و vehicleType مراجع تحمل النتيجة.
// القيمة المرجعة: true إذا اكتملت البيانات، false إذا ألغى الطالب.
//
// مهم: هذه الدالة "تقرأ" فقط ولا تحفظ شيئًا (لاحظ const SystemData&).
// سجل المركبة يُنشأ أو يُحدَّث داخل createPendingAssignment عند نجاح الدخول
// فقط؛ فإذا ألغى الطالب لاحقًا أو لم توجد سعة، لا يبقى سجل بلا فائدة.
//
// لا نتحقق من ملكية المركبة ولا من تسجيلها مسبقًا. الشرط الوحيد المتعلق
// بالمركبة: ألا يكون لها تخصيص نشط آخر (لا يمكن أن تكون في مكانين معًا).
// ---------------------------------------------------------------------
bool readEntryVehicle(const SystemData& data, string& plate, string& vehicleType)
{
    printInfo("Enter the vehicle you are driving now. Entry depends on your Student ID,");
    printInfo("so any vehicle may be used (no pre-registration is needed).");

    while (true)
    {
        plate = readPlateNumber("Enter plate number (e.g. ABC 1234), or 0 to cancel: ");
        if (plate == "")
            return false;

        // قاعدة: لكل مركبة تخصيص نشط واحد فقط. لا نكشف هوية الطالب الآخر.
        if (findActiveAssignmentByPlate(data, plate) != -1)
        {
            printError("Vehicle " + plate + " already has an active parking assignment.");
            printError("A vehicle cannot have two active assignments. Check the plate number.");
            continue;
        }

        int existing = findVehicleByPlate(data.vehicles, data.vehicleCount, plate);
        if (existing != -1)
        {
            // المركبة موجودة في السجلات: نسترجع نوعها ونطلب تأكيده بدل سجل مكرر
            printInfo("Vehicle found in records: " + plate + " (" + data.vehicles[existing].vehicleType + ").");
            if (readYesNo("Is the vehicle type correct? (Y/N): "))
                vehicleType = data.vehicles[existing].vehicleType;
            else
                vehicleType = readVehicleType();
        }
        else
        {
            // حماية حدود المصفوفة: لا نكمل إذا لم يبق مكان لسجل مركبة جديد
            if (data.vehicleCount >= MAX_VEHICLES)
            {
                printError("Vehicle record storage is full. Entry cannot be recorded.");
                return false;
            }
            printInfo("New vehicle. Its details will be saved when your entry succeeds.");
            vehicleType = readVehicleType();
        }

        cout << "\n  Vehicle for this visit: " << plate << " (" << vehicleType << ")\n";
        return true;
    }
}

// ---------------------------------------------------------------------
// readVehicleRecord: يطلب رقم لوحة ويرجع index سجلها في المصفوفة.
// المعامل purpose: نص الغرض ("update" أو "delete") لعرضه في السؤال.
// القيمة المرجعة: index السجل، أو -1 عند الإلغاء أو عدم الوجود.
// ---------------------------------------------------------------------
int readVehicleRecord(const SystemData& data, string purpose)
{
    string plate = readPlateNumber("Enter the plate number of the vehicle record to " + purpose +
                                   " (0 to cancel): ");
    if (plate == "")
        return -1;

    int index = findVehicleByPlate(data.vehicles, data.vehicleCount, plate);
    if (index == -1)
        printError("No vehicle record with plate " + plate + " was found.");
    return index;
}

// ---------------------------------------------------------------------
// addVehicle: إضافة سجل مركبة (متطلب رسمي "Add new vehicle").
// هذه خدمة اختيارية؛ الدخول لا يتطلبها لأن المركبة تُحفظ تلقائيًا عند الدخول.
// المعامل studentID: من الجلسة الحالية، يُحفظ في lastStudentID كمعلومة فقط.
// ---------------------------------------------------------------------
void addVehicle(SystemData& data, string studentID)
{
    printTitle("ADD VEHICLE RECORD");
    printInfo("Optional: entering the building never requires a saved vehicle record.");

    if (data.vehicleCount >= MAX_VEHICLES)   // حماية حدود المصفوفة قبل أي إضافة
    {
        printError("Vehicle record storage is full. The record cannot be added.");
        return;
    }

    string plate = readPlateNumber("Enter plate number (e.g. ABC 1234), or 0 to cancel: ");
    if (plate == "")
    {
        printInfo("No vehicle record was added.");
        return;
    }
    if (findVehicleByPlate(data.vehicles, data.vehicleCount, plate) != -1)
    {
        // لا نكرر السجل؛ السجل الموجود صالح لأي طالب عند الدخول
        printInfo("Vehicle " + plate + " is already in the vehicle records. No duplicate was created.");
        return;
    }

    Vehicle newVehicle;
    newVehicle.plateNumber   = plate;
    newVehicle.vehicleType   = readVehicleType();
    newVehicle.lastStudentID = studentID;

    // نضيف في آخر خانة مستخدمة ثم نزيد العداد
    data.vehicles[data.vehicleCount] = newVehicle;
    data.vehicleCount++;

    if (!saveVehicles(data))
    {
        data.vehicleCount--;   // تراجع: نلغي الإضافة من الذاكرة لأن الحفظ فشل
        printError("Could not save vehicle data. The vehicle record was NOT added.");
        return;
    }
    printSuccess("Vehicle record " + plate + " (" + newVehicle.vehicleType + ") added.");
}

// ---------------------------------------------------------------------
// updateVehicle: تعديل نوع المركبة أو تصحيح رقم لوحتها.
// ممنوع أثناء وجود تخصيص نشط للمركبة: الزيارة الحالية مرتبطة بهذه اللوحة.
// التخصيصات السابقة لا تتأثر لأنها تحفظ لقطة اللوحة والنوع وقت الزيارة.
// ---------------------------------------------------------------------
void updateVehicle(SystemData& data)
{
    printTitle("UPDATE VEHICLE RECORD");
    int index = readVehicleRecord(data, "update");
    if (index == -1)
        return;

    Vehicle oldVehicle = data.vehicles[index];   // نسخة احتياطية للتراجع عند فشل الحفظ
    if (findActiveAssignmentByPlate(data, oldVehicle.plateNumber) != -1)
    {
        printError("Vehicle " + oldVehicle.plateNumber + " has an active parking assignment.");
        printError("Its record cannot be changed until the vehicle exits the building.");
        return;
    }

    cout << "  1. Change vehicle type (current: " << oldVehicle.vehicleType << ")\n";
    cout << "  2. Correct plate number (current: " << oldVehicle.plateNumber << ")\n";
    cout << "  0. Cancel\n";
    int choice = readInteger("Enter your choice: ", 0, 2);
    if (choice == 0)
        return;

    if (choice == 1)
    {
        data.vehicles[index].vehicleType = readVehicleType();
    }
    else // choice == 2
    {
        string newPlate = readPlateNumber("Enter the new plate number (0 to cancel): ");
        if (newPlate == "")
            return;
        if (newPlate == oldVehicle.plateNumber)
        {
            printInfo("The new plate number is the same as the current one. No changes were made.");
            return;
        }
        if (findVehicleByPlate(data.vehicles, data.vehicleCount, newPlate) != -1)
        {
            printError("Plate " + newPlate + " is already in the vehicle records. No changes were made.");
            return;
        }
        data.vehicles[index].plateNumber = newPlate;
    }

    if (!saveVehicles(data))
    {
        data.vehicles[index] = oldVehicle;   // تراجع عن التعديل
        printError("Could not save vehicle data. The update was cancelled.");
        return;
    }

    printSuccess("Vehicle record updated: " + data.vehicles[index].plateNumber + " (" +
                 data.vehicles[index].vehicleType + ").");
    printInfo("Past parking records keep the plate and type used at that time.");
}

// ---------------------------------------------------------------------
// removeVehicleAt: تحذف عنصرًا من المصفوفة بإزاحة العناصر التالية لليسار.
// مثال: [A, B, C, D] وحذف index=1  ->  [A, C, D] والعداد ينقص 1.
// نحافظ بذلك على ترتيب السجلات ولا نترك "فراغًا" في منتصف المصفوفة.
// ---------------------------------------------------------------------
void removeVehicleAt(SystemData& data, int index)
{
    for (int i = index; i < data.vehicleCount - 1; i++)
        data.vehicles[i] = data.vehicles[i + 1];
    data.vehicleCount--;
}

// ---------------------------------------------------------------------
// insertVehicleAt: عكس removeVehicleAt؛ نزيح العناصر لليمين ثم نضع العنصر.
// نستخدمها للتراجع عن الحذف إذا فشل حفظ الملف.
// ---------------------------------------------------------------------
void insertVehicleAt(SystemData& data, int index, Vehicle vehicle)
{
    for (int i = data.vehicleCount; i > index; i--)
        data.vehicles[i] = data.vehicles[i - 1];
    data.vehicles[index] = vehicle;
    data.vehicleCount++;
}

// ---------------------------------------------------------------------
// deleteVehicle: حذف سجل مركبة (متطلب رسمي "Delete vehicle records").
// ممنوع إذا كان للمركبة تخصيص نشط (قاعدة رقم 20).
// التخصيصات السابقة تبقى كاملة لأنها تحفظ اللوحة والنوع بنفسها.
// إذا دخل أي طالب بهذه المركبة لاحقًا، يُنشأ سجلها من جديد تلقائيًا.
// ---------------------------------------------------------------------
void deleteVehicle(SystemData& data)
{
    printTitle("DELETE VEHICLE RECORD");
    int index = readVehicleRecord(data, "delete");
    if (index == -1)
        return;

    Vehicle vehicle = data.vehicles[index];
    if (findActiveAssignmentByPlate(data, vehicle.plateNumber) != -1)
    {
        printError("Vehicle " + vehicle.plateNumber + " has an active parking assignment.");
        printError("It cannot be deleted until the vehicle exits the building.");
        return;
    }

    if (!readYesNo("Delete vehicle record " + vehicle.plateNumber + "? (Y/N): "))
    {
        printInfo("Deletion cancelled.");
        return;
    }

    removeVehicleAt(data, index);
    if (!saveVehicles(data))
    {
        insertVehicleAt(data, index, vehicle);   // تراجع عن الحذف
        printError("Could not save vehicle data. The vehicle record was NOT deleted.");
        return;
    }

    printSuccess("Vehicle record " + vehicle.plateNumber + " deleted.");
    printInfo("Past parking records of this vehicle are kept as history.");
}

// ---------------------------------------------------------------------
// searchVehicle: البحث عن سجل مركبة برقم اللوحة (متطلب رسمي "Search vehicle").
// الخصوصية: نعرض اللوحة والنوع فقط. لا نعرض أي رقم جامعي، ولا مكان وقوف
// مركبة يستخدمها طالب آخر. إذا كانت المركبة في زيارة الطالب الحالي نفسه،
// نخبره بمكانها.
// ---------------------------------------------------------------------
void searchVehicle(const SystemData& data, string studentID)
{
    printTitle("SEARCH VEHICLE RECORD");
    string plate = readPlateNumber("Enter plate number to search (0 to cancel): ");
    if (plate == "")
        return;

    int index = findVehicleByPlate(data.vehicles, data.vehicleCount, plate);
    if (index == -1)
    {
        printError("No vehicle record with plate " + plate + " was found.");
        return;
    }

    const Vehicle& v = data.vehicles[index];
    printSuccess("Vehicle record found.");
    printField("Plate Number", v.plateNumber);
    printField("Vehicle Type", v.vehicleType);

    int a = findActiveAssignmentByStudent(data, studentID);
    if (a != -1 && data.assignments[a].plateNumber == v.plateNumber)
    {
        string where = (data.assignments[a].status == STATUS_PARKED)
                           ? "Parked at " + data.assignments[a].parkingID
                           : "Entry not confirmed yet";
        printField("Your current visit", where);
    }
}

// ---------------------------------------------------------------------
// displayMyVehicleHistory: "المركبات التي استخدمتها" = زياراتي السابقة والحالية.
// نقرأها من سجلات التخصيص الخاصة بالطالب الحالي فقط، لأن التخصيص هو المرجع
// الأساسي للعلاقة بين الطالب والمركبة في كل زيارة (وهذا يحمي الخصوصية).
// ---------------------------------------------------------------------
void displayMyVehicleHistory(const SystemData& data, string studentID)
{
    printTitle("MY VEHICLES AND VISITS");

    int count = 0;
    for (int i = 0; i < data.assignmentCount; i++)
    {
        const ParkingAssignment& a = data.assignments[i];
        if (a.studentID != studentID)
            continue;   // نتخطى زيارات الطلاب الآخرين

        if (count == 0)   // نطبع رأس الجدول مرة واحدة قبل أول سطر
        {
            cout << "  " << left << setw(11) << "Plate" << setw(8) << "Type" << setw(6) << "Floor"
                 << setw(13) << "Parking" << setw(11) << "Entry" << "Status\n";
            cout << "  " << string(LINE_WIDTH - 4, '-') << "\n";
        }
        string parking = (a.parkingID == EMPTY_FIELD) ? "-" : a.parkingID;
        cout << "  " << left << setw(11) << a.plateNumber << setw(8) << a.vehicleType
             << setw(6) << twoDigits(a.floorNumber) << setw(13) << parking
             << setw(11) << a.entryDate << a.status << "\n";
        count++;
    }

    if (count == 0)
        printInfo("No parking visits are recorded for your Student ID yet.");
    else
        cout << "  Visits: " << count << "\n";
}

// ---------------------------------------------------------------------
// vehicleRecordsMenu: قائمة فرعية لسجلات المركبات (حلقة + switch).
// ---------------------------------------------------------------------
void vehicleRecordsMenu(SystemData& data, string studentID)
{
    bool back = false;
    while (!back)
    {
        printTitle("VEHICLE RECORDS");
        cout << "   1. My Vehicles and Visits\n";
        cout << "   2. Add Vehicle Record\n";
        cout << "   3. Update Vehicle Record\n";
        cout << "   4. Delete Vehicle Record\n";
        cout << "   5. Search Vehicle Record\n";
        cout << "   0. Back to Main Menu\n";
        printLine('-');

        int choice = readInteger("Enter your choice: ", 0, 5);
        switch (choice)
        {
            case 1: displayMyVehicleHistory(data, studentID); break;
            case 2: addVehicle(data, studentID); break;
            case 3: updateVehicle(data); break;
            case 4: deleteVehicle(data); break;
            case 5: searchVehicle(data, studentID); break;
            case 0: back = true; break;
        }
    }
}
