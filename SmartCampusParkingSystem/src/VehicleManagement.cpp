// =====================================================================
// الملف: VehicleManagement.cpp  (Vehicle Management Module)
// الهدف: إضافة مركبات الطالب وتعديلها وحذفها وعرضها والبحث عنها.
//
// قواعد مهمة مطبقة هنا:
//   1) رقم اللوحة فريد في النظام كله بعد "التوحيد" (normalizePlate).
//   2) الطالب يدير مركباته فقط؛ الرقم الجامعي يؤخذ من الجلسة الحالية.
//   3) لا نحذف مركبة ولا نغير لوحتها إذا كان لها تخصيص نشط (Pending/Parked).
//   4) نحفظ الملف بعد كل تغيير ناجح، وإذا فشل الحفظ نلغي التغيير من الذاكرة
//      حتى لا نعرض نجاحًا غير حقيقي.
//   5) سجلات التخصيص التاريخية Released تحتفظ برقم اللوحة كما كان وقت
//      الوقوف (لقطة تاريخية)، لذلك لا نعدّلها عند تعديل المركبة أو حذفها.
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
// بدون هذا التوحيد يمكن تسجيل المركبة نفسها مرتين بصيغتين مختلفتين.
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
// getStudentVehicles: تجمع أرقام خانات (indexes) مركبات طالب معين.
// المعاملات: vehicleIndexes = مصفوفة فارغة يملؤها التابع (يجب أن يكون
//            حجمها MAX_VEHICLES حتى لا نكتب خارج حدودها).
// القيمة المرجعة: عدد مركبات الطالب.
// فكرة "مصفوفة الفهارس": بدل نسخ المركبات، نحفظ أماكنها في المصفوفة
// الأصلية، فنستطيع عرضها ثم تعديل المركبة المختارة مباشرة.
// ---------------------------------------------------------------------
int getStudentVehicles(const SystemData& data, string studentID, int vehicleIndexes[])
{
    int count = 0;
    for (int i = 0; i < data.vehicleCount; i++)
    {
        if (data.vehicles[i].studentID == studentID)
        {
            vehicleIndexes[count] = i;
            count++;
        }
    }
    return count;
}

// ---------------------------------------------------------------------
// getVehicleParkingStatus: نص يصف حالة المركبة حاليًا لعرضه في القوائم.
// ---------------------------------------------------------------------
string getVehicleParkingStatus(const SystemData& data, string plate)
{
    int a = findActiveAssignmentByPlate(data, plate);
    if (a == -1)
        return "Not parked";

    const ParkingAssignment& assignment = data.assignments[a];
    if (assignment.status == STATUS_PARKED)
        return "Parked at " + assignment.parkingID;
    return "Pending - Floor " + twoDigits(assignment.floorNumber) + " (not confirmed)";
}

// ---------------------------------------------------------------------
// displayVehicleList: تعرض جدولًا مرقمًا لمركبات محددة بمصفوفة فهارس.
// ---------------------------------------------------------------------
void displayVehicleList(const SystemData& data, const int vehicleIndexes[], int count)
{
    cout << "  " << left << setw(5) << "No." << setw(13) << "Plate" << setw(9) << "Type"
         << "Parking Status\n";
    cout << "  " << string(LINE_WIDTH - 4, '-') << "\n";

    for (int i = 0; i < count; i++)
    {
        const Vehicle& v = data.vehicles[vehicleIndexes[i]];
        cout << "  " << left << setw(5) << (to_string(i + 1) + ".") << setw(13) << v.plateNumber
             << setw(9) << v.vehicleType << getVehicleParkingStatus(data, v.plateNumber) << "\n";
    }
}

// ---------------------------------------------------------------------
// readVehicleType: يختار الطالب نوع المركبة من قائمة مرقمة.
// القائمة مأخوذة من المصفوفة الثابتة VEHICLE_TYPES في Constants.h.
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
// addVehicle: تسجيل مركبة جديدة للطالب الحالي.
// المعامل: studentID = من الجلسة الحالية (لا يكتبه الطالب، فلا يستطيع ربط
//          المركبة برقم جامعي آخر).
// القيمة المرجعة: index المركبة الجديدة، أو -1 إذا أُلغيت العملية أو فشلت.
// ---------------------------------------------------------------------
int addVehicle(SystemData& data, string studentID)
{
    int myVehicles[MAX_VEHICLES];
    int myCount = getStudentVehicles(data, studentID, myVehicles);

    // حماية حدود المصفوفات قبل أي إضافة
    if (myCount >= MAX_VEHICLES_PER_STUDENT)
    {
        printError("You already have the maximum of " + to_string(MAX_VEHICLES_PER_STUDENT) +
                   " registered vehicles.");
        return -1;
    }
    if (data.vehicleCount >= MAX_VEHICLES)
    {
        printError("Vehicle storage is full. The vehicle cannot be registered.");
        return -1;
    }

    // نكرر السؤال حتى نحصل على لوحة صالحة وغير مكررة، أو يلغي الطالب
    string plate;
    while (true)
    {
        string input = readLine("Enter plate number (e.g. ABC 1234), or 0 to cancel: ");
        if (input == "0")
        {
            printInfo("Vehicle registration cancelled.");
            return -1;
        }

        plate = normalizePlate(input);
        if (!isValidPlate(plate))
        {
            printError("Invalid plate number. Use 3-10 English letters/digits, including at least one digit.");
            continue;
        }

        int existing = findVehicleByPlate(data.vehicles, data.vehicleCount, plate);
        if (existing != -1)
        {
            // لا نكشف هوية مالك اللوحة إذا كانت لطالب آخر
            if (data.vehicles[existing].studentID == studentID)
                printError("This vehicle is already registered under your Student ID.");
            else
                printError("This plate number is already registered in the system.");
            continue;
        }
        break;   // اللوحة صالحة وفريدة
    }

    Vehicle newVehicle;
    newVehicle.plateNumber = plate;
    newVehicle.vehicleType = readVehicleType();
    newVehicle.studentID   = studentID;

    // نضيف في آخر خانة مستخدمة ثم نزيد العداد
    data.vehicles[data.vehicleCount] = newVehicle;
    data.vehicleCount++;

    if (!saveVehicles(data))
    {
        data.vehicleCount--;   // تراجع: نلغي الإضافة من الذاكرة لأن الحفظ فشل
        printError("Could not save vehicle data. The vehicle was NOT registered.");
        return -1;
    }

    printSuccess("Vehicle " + plate + " (" + newVehicle.vehicleType + ") registered successfully.");
    return data.vehicleCount - 1;
}

// ---------------------------------------------------------------------
// selectStudentVehicle: يعرض مركبات الطالب ويطلب اختيار واحدة.
// القيمة المرجعة: index المركبة المختارة في المصفوفة الأصلية أو -1.
// ---------------------------------------------------------------------
int selectStudentVehicle(const SystemData& data, string studentID, string purpose)
{
    int myVehicles[MAX_VEHICLES];
    int count = getStudentVehicles(data, studentID, myVehicles);

    if (count == 0)
    {
        printInfo("You have no registered vehicles.");
        return -1;
    }

    displayVehicleList(data, myVehicles, count);
    int choice = readInteger("Select the vehicle to " + purpose + " (1-" + to_string(count) +
                             ", 0 to cancel): ", 0, count);
    if (choice == 0)
        return -1;
    return myVehicles[choice - 1];
}

// ---------------------------------------------------------------------
// chooseVehicleForEntry: تحديد المركبة عند دخول المبنى.
//   - لا توجد مركبة: يُطلب تسجيلها (اللوحة والنوع فقط).
//   - توجد مركبة أو أكثر: يختار الطالب منها دون إعادة تسجيل،
//     أو يسجل مركبة جديدة إذا لم يصل للحد الأقصى.
// القيمة المرجعة: index المركبة أو -1 عند الإلغاء.
// ---------------------------------------------------------------------
int chooseVehicleForEntry(SystemData& data, string studentID)
{
    int myVehicles[MAX_VEHICLES];
    int count = getStudentVehicles(data, studentID, myVehicles);

    if (count == 0)
    {
        printInfo("No registered vehicle found for your Student ID.");
        printInfo("Please register the vehicle you are using now.");
        return addVehicle(data, studentID);
    }

    cout << "  Your registered vehicles:\n";
    displayVehicleList(data, myVehicles, count);

    bool canRegister = (count < MAX_VEHICLES_PER_STUDENT);
    int registerOption = count + 1;
    if (canRegister)
        cout << "  " << registerOption << ". Register a new vehicle\n";
    cout << "  0. Cancel entry\n";

    int maxChoice = canRegister ? registerOption : count;
    int choice = readInteger("Select the vehicle you are using now: ", 0, maxChoice);

    if (choice == 0)
        return -1;
    if (canRegister && choice == registerOption)
        return addVehicle(data, studentID);
    return myVehicles[choice - 1];
}

// ---------------------------------------------------------------------
// updateVehicle: تعديل نوع المركبة أو رقم لوحتها.
// تعديل اللوحة ممنوع أثناء وجود تخصيص نشط لأن التخصيص مرتبط باللوحة،
// وتغييرها سيقطع الربط بين المركبة وموقعها الحالي.
// ---------------------------------------------------------------------
void updateVehicle(SystemData& data, string studentID)
{
    printTitle("UPDATE VEHICLE");
    int index = selectStudentVehicle(data, studentID, "update");
    if (index == -1)
        return;

    Vehicle oldVehicle = data.vehicles[index];   // نسخة احتياطية للتراجع عند فشل الحفظ
    cout << "  1. Change vehicle type (current: " << oldVehicle.vehicleType << ")\n";
    cout << "  2. Change plate number (current: " << oldVehicle.plateNumber << ")\n";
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
        if (findActiveAssignmentByPlate(data, oldVehicle.plateNumber) != -1)
        {
            printError("The plate number cannot be changed while the vehicle has an active");
            printError("parking assignment. Exit the parking building first.");
            return;
        }

        string input = readLine("Enter the new plate number (0 to cancel): ");
        if (input == "0")
            return;

        string newPlate = normalizePlate(input);
        if (!isValidPlate(newPlate))
        {
            printError("Invalid plate number. No changes were made.");
            return;
        }
        if (newPlate == oldVehicle.plateNumber)
        {
            printInfo("The new plate number is the same as the current one. No changes were made.");
            return;
        }
        if (findVehicleByPlate(data.vehicles, data.vehicleCount, newPlate) != -1)
        {
            printError("This plate number is already registered in the system. No changes were made.");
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

    printSuccess("Vehicle updated: " + data.vehicles[index].plateNumber + " (" +
                 data.vehicles[index].vehicleType + ").");
    if (choice == 2)
        printInfo("Past parking records keep the plate number that was used at that time.");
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
// deleteVehicle: حذف مركبة من سجلات الطالب.
// ممنوع إذا كان للمركبة تخصيص نشط (قاعدة رقم 20).
// ---------------------------------------------------------------------
void deleteVehicle(SystemData& data, string studentID)
{
    printTitle("DELETE VEHICLE");
    int index = selectStudentVehicle(data, studentID, "delete");
    if (index == -1)
        return;

    Vehicle vehicle = data.vehicles[index];
    if (findActiveAssignmentByPlate(data, vehicle.plateNumber) != -1)
    {
        printError("Vehicle " + vehicle.plateNumber + " has an active parking assignment.");
        printError("It cannot be deleted. Exit the parking building first.");
        return;
    }

    if (!readYesNo("Delete vehicle " + vehicle.plateNumber + "? (Y/N): "))
    {
        printInfo("Deletion cancelled.");
        return;
    }

    removeVehicleAt(data, index);
    if (!saveVehicles(data))
    {
        insertVehicleAt(data, index, vehicle);   // تراجع عن الحذف
        printError("Could not save vehicle data. The vehicle was NOT deleted.");
        return;
    }

    printSuccess("Vehicle " + vehicle.plateNumber + " deleted.");
    printInfo("Past parking records of this vehicle are kept as history.");
}

// ---------------------------------------------------------------------
// displayMyVehicles: عرض مركبات الطالب الحالي فقط.
// ---------------------------------------------------------------------
void displayMyVehicles(const SystemData& data, string studentID)
{
    printTitle("MY VEHICLES");
    int myVehicles[MAX_VEHICLES];
    int count = getStudentVehicles(data, studentID, myVehicles);

    if (count == 0)
    {
        printInfo("No Registered Vehicle Found.");
        return;
    }
    displayVehicleList(data, myVehicles, count);
    cout << "  Total: " << count << " vehicle(s)\n";
}

// ---------------------------------------------------------------------
// searchMyVehicles: البحث عن مركبة برقم اللوحة ضمن مركبات الطالب فقط.
// إذا كانت اللوحة لطالب آخر نعرض الرسالة نفسها كأنها غير موجودة،
// حتى لا تكشف الواجهة بيانات مركبات الطلاب الآخرين.
// ---------------------------------------------------------------------
void searchMyVehicles(const SystemData& data, string studentID)
{
    printTitle("SEARCH MY VEHICLES");
    string plate = normalizePlate(readLine("Enter plate number to search: "));

    int index = findVehicleByPlate(data.vehicles, data.vehicleCount, plate);
    if (index == -1 || data.vehicles[index].studentID != studentID)
    {
        printError("No vehicle with plate '" + plate + "' is registered under your Student ID.");
        return;
    }

    const Vehicle& v = data.vehicles[index];
    printSuccess("Vehicle found.");
    printField("Plate Number", v.plateNumber);
    printField("Vehicle Type", v.vehicleType);
    printField("Owner (you)", v.studentID);
    printField("Parking Status", getVehicleParkingStatus(data, v.plateNumber));
}

// ---------------------------------------------------------------------
// manageVehiclesMenu: قائمة فرعية لإدارة المركبات (حلقة + switch).
// ---------------------------------------------------------------------
void manageVehiclesMenu(SystemData& data, string studentID)
{
    bool back = false;
    while (!back)
    {
        printTitle("MANAGE MY VEHICLES");
        cout << "   1. Display My Vehicles\n";
        cout << "   2. Add Vehicle\n";
        cout << "   3. Update Vehicle\n";
        cout << "   4. Delete Vehicle\n";
        cout << "   5. Search My Vehicles\n";
        cout << "   0. Back to Main Menu\n";
        printLine('-');

        int choice = readInteger("Enter your choice: ", 0, 5);
        switch (choice)
        {
            case 1: displayMyVehicles(data, studentID); break;
            case 2: printTitle("ADD VEHICLE"); addVehicle(data, studentID); break;
            case 3: updateVehicle(data, studentID); break;
            case 4: deleteVehicle(data, studentID); break;
            case 5: searchMyVehicles(data, studentID); break;
            case 0: back = true; break;
        }
    }
}
