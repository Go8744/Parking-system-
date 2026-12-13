// =====================================================================
// الملف: tests/unit_tests.cpp
// الهدف: اختبارات وحدات (Unit Tests) للدوال المنطقية "النقية" دون واجهة:
//   حدود التوزيع المعتمد (40 + 10) لكل طابق، أنواع المركبات،
//   حساب السعة، النسب، معرّف الموقف، توحيد اللوحة، الاقتراح الذكي،
//   والانتقال Pending -> Parked دون خصم السعة مرتين.
// يُترجم مع كل ملفات src ما عدا main.cpp (لأن لهذا الملف دالة main خاصة به).
//
//   g++ -std=c++17 -Iinclude tests/unit_tests.cpp src/Utilities.cpp src/StudentAccess.cpp
//       src/VehicleManagement.cpp src/ParkingManagement.cpp src/ParkingAssignment.cpp
//       src/Reports.cpp src/FileManagement.cpp -o build/unit_tests
// =====================================================================

#include <iostream>
#include <string>
#include <cmath>
#include "Functions.h"

using namespace std;

static int passed = 0;
static int failed = 0;

// check: تطبع PASS أو FAIL لكل حالة وتعد النتائج.
static void check(bool condition, string name)
{
    if (condition)
    {
        cout << "PASS  " << name << "\n";
        passed++;
    }
    else
    {
        cout << "FAIL  " << name << "\n";
        failed++;
    }
}

static bool nearlyEqual(double a, double b)
{
    return fabs(a - b) < 0.0001;
}

// تضيف تخصيصًا نشطًا مباشرة في الذاكرة لأغراض الاختبار.
static void addAssignment(SystemData& data, string studentID, int floor, string type,
                          string status, string parkingID)
{
    ParkingAssignment a;
    a.assignmentID = getNextAssignmentID(data);
    a.studentID = studentID;
    a.plateNumber = "T" + to_string(a.assignmentID) + "X";
    a.vehicleType = "Sedan";
    a.floorNumber = floor;
    a.parkingType = type;
    a.parkingID = parkingID;
    a.entryDate = "01/09/2026";
    a.entryTime = "08:00";
    a.confirmationDateTime = EMPTY_FIELD;
    a.releaseDateTime = EMPTY_FIELD;
    a.status = status;
    data.assignments[data.assignmentCount] = a;
    data.assignmentCount++;
}

// تملأ نوعًا في طابق بعدد من التخصيصات Parked ثم Pending.
static void fill(SystemData& data, int floor, string type, int parked, int pending)
{
    int first = (type == TYPE_STANDARD) ? 1 : STANDARD_SPACES_PER_FLOOR + 1;
    for (int i = 0; i < parked; i++)
    {
        string id = buildParkingID(floor, first + i);
        addAssignment(data, "U" + to_string(data.assignmentCount), floor, type, STATUS_PARKED, id);
    }
    for (int i = 0; i < pending; i++)
        addAssignment(data, "U" + to_string(data.assignmentCount), floor, type, STATUS_PENDING, EMPTY_FIELD);
}

int main()
{
    static SystemData data;
    data.dataFolder = "unused";
    data.studentCount = data.vehicleCount = data.spaceCount = data.assignmentCount = 0;

    cout << "=== Capacity formula ===\n";
    check(calculateAvailableCapacity(40, 30, 8) == 2, "Standard example: 40 - 30 - 8 = 2");
    check(calculateAvailableCapacity(10, 7, 2) == 1, "Accessible example: 10 - 7 - 2 = 1");
    check(calculateAvailableCapacity(10, 9, 3) == 0, "Inconsistent data never gives negative capacity");

    cout << "=== Rates (division by zero) ===\n";
    check(nearlyEqual(calculateOccupancyRate(150, 250), 60.0), "Occupancy 150/250 = 60%");
    check(nearlyEqual(calculateCapacityUtilization(150, 20, 250), 68.0), "Utilization (150+20)/250 = 68%");
    check(nearlyEqual(calculatePercentage(5, 0), 0.0), "Percentage with total 0 returns 0 (no division by zero)");

    cout << "=== Parking ID ===\n";
    check(buildParkingID(3, 7) == "B01-F03-P07", "buildParkingID(3,7) = B01-F03-P07");
    int f = 0, n = 0;
    check(parseParkingID("B01-F05-P50", f, n) && f == 5 && n == 50, "parse B01-F05-P50");
    check(!parseParkingID("B01-F06-P01", f, n), "floor 6 rejected");
    check(!parseParkingID("B01-F01-P51", f, n), "space 51 rejected");
    check(!parseParkingID("B02-F01-P01", f, n), "other building rejected");
    check(!parseParkingID("B01-F1-P01", f, n), "wrong length rejected");

    cout << "=== Input helpers ===\n";
    check(trim("  224000001 \r") == "224000001", "trim removes spaces and Windows CR");
    check(isValidStudentIDFormat("224000001"), "9-digit Student ID accepted");
    check(!isValidStudentIDFormat("22400000A"), "letters in Student ID rejected");
    check(!isValidStudentIDFormat("2240000011"), "10 digits rejected");
    check(!isValidStudentIDFormat(""), "empty Student ID rejected");
    int value = 0;
    check(!parseInteger("12a", value), "parseInteger rejects 12a");
    check(parseInteger(" 42 ", value) && value == 42, "parseInteger accepts ' 42 '");

    cout << "=== Plate normalization ===\n";
    check(normalizePlate("abc 12-34") == "ABC1234", "normalizePlate('abc 12-34') = ABC1234");
    check(isValidPlate("ABC1234"), "ABC1234 valid");
    check(!isValidPlate("AB"), "too short plate rejected");
    check(!isValidPlate("ABCDEF"), "plate without digits rejected");
    check(!isValidPlate("AB|123"), "plate with | rejected (protects file format)");

    cout << "=== File line splitting ===\n";
    string fields[MAX_FIELDS];
    check(splitLine("A|B|C", '|', fields, MAX_FIELDS) == 3 && fields[2] == "C", "splitLine A|B|C -> 3 fields");
    check(splitLine("A||C", '|', fields, MAX_FIELDS) == 3 && fields[1] == "", "empty middle field kept");
    check(splitLine("1|2|3|4|5|6|7|8|9|10|11|12|13|14", '|', fields, MAX_FIELDS) == 14,
          "too many fields are counted without writing outside the array");

    cout << "=== Eligibility ===\n";
    check(canUseParkingType(false, TYPE_STANDARD), "regular student may use Standard");
    check(!canUseParkingType(false, TYPE_ACCESSIBLE), "regular student may NOT use Accessible");
    check(canUseParkingType(true, TYPE_ACCESSIBLE), "permit holder may use Accessible");
    check(canUseParkingType(true, TYPE_STANDARD), "permit holder may use Standard");

    cout << "=== Initial building ===\n";
    initializeDefaultSpaces(data);
    check(data.spaceCount == 250, "250 spaces created");
    bool distributionOK = true;
    for (int floor = 1; floor <= NUMBER_OF_FLOORS; floor++)
    {
        if (countSpacesByFloorAndType(data, floor, TYPE_STANDARD) != 40 ||
            countSpacesByFloorAndType(data, floor, TYPE_ACCESSIBLE) != 10)
            distributionOK = false;
    }
    check(distributionOK, "every floor has 40 Standard + 10 Accessible");

    cout << "=== Approved layout limits (maintenance) ===\n";
    check(!hasTypeQuota(data, 2, TYPE_STANDARD), "full floor: no room for a 41st Standard space");
    check(!hasTypeQuota(data, 2, TYPE_ACCESSIBLE), "full floor: no room for an 11th Accessible space");
    ParkingSpace removed = data.spaces[findParkingSpace(data.spaces, data.spaceCount, buildParkingID(2, 45))];
    removeParkingSpaceAt(data, findParkingSpace(data.spaces, data.spaceCount, removed.parkingID));
    check(hasTypeQuota(data, 2, TYPE_ACCESSIBLE), "after deleting F2-P45: one Accessible space may be re-added");
    check(!hasTypeQuota(data, 2, TYPE_STANDARD), "after deleting F2-P45: Standard still at its limit");
    insertParkingSpaceSorted(data, removed);
    check(data.spaceCount == 250 && data.spaces[findParkingSpace(data.spaces, data.spaceCount, removed.parkingID)]
                                        .parkingType == TYPE_ACCESSIBLE, "re-added space restores 250 spaces");

    cout << "=== Vehicle types ===\n";
    check(isValidVehicleType("Sedan") && isValidVehicleType("Other"), "listed vehicle types accepted");
    check(!isValidVehicleType("Truck") && !isValidVehicleType("sedan"), "unlisted vehicle types rejected");

    int recFloor = 0;
    string recType;
    check(recommendForStudent(data, false, recFloor, recType) && recFloor == 1 && recType == TYPE_STANDARD,
          "empty building: regular student -> Floor 1 Standard");
    check(recommendForStudent(data, true, recFloor, recType) && recFloor == 1 && recType == TYPE_ACCESSIBLE,
          "empty building: permit holder -> Floor 1 Accessible");

    cout << "=== Brief example (section 19) ===\n";
    fill(data, 1, TYPE_STANDARD, 40, 0);  fill(data, 1, TYPE_ACCESSIBLE, 10, 0);
    fill(data, 2, TYPE_STANDARD, 40, 0);  fill(data, 2, TYPE_ACCESSIBLE, 9, 0);
    fill(data, 3, TYPE_STANDARD, 30, 8);  fill(data, 3, TYPE_ACCESSIBLE, 10, 0);
    fill(data, 4, TYPE_STANDARD, 36, 0);  fill(data, 4, TYPE_ACCESSIBLE, 7, 2);
    fill(data, 5, TYPE_STANDARD, 34, 0);  fill(data, 5, TYPE_ACCESSIBLE, 8, 0);
    synchronizeAvailability(data);

    check(getCapacityInfo(data, 3, TYPE_STANDARD).available == 2, "F3 Standard: 40 - 30 parked - 8 pending = 2");
    check(getCapacityInfo(data, 4, TYPE_ACCESSIBLE).available == 1, "F4 Accessible: 10 - 7 - 2 = 1");
    check(getFloorStatusForStudent(data, 1, false) == "Blocked (full)", "F1 Blocked for regular student");
    check(getFloorStatusForStudent(data, 2, false) == "Unavailable for you", "F2 unavailable for regular student");
    check(getFloorStatusForStudent(data, 2, true) == "Available", "F2 available for permit holder");
    check(recommendForStudent(data, false, recFloor, recType) && recFloor == 3, "regular student -> Floor 3");
    check(recommendForStudent(data, true, recFloor, recType) && recFloor == 2 && recType == TYPE_ACCESSIBLE,
          "permit holder -> Floor 2 Accessible");

    cout << "=== Pending -> Parked does not deduct capacity twice ===\n";
    // نبحث عن أول تخصيص Pending في الطابق 3 ونحوله إلى Parked في موقف حر
    int before = getCapacityInfo(data, 3, TYPE_STANDARD).available;
    int pendingIndex = -1;
    for (int i = 0; i < data.assignmentCount; i++)
        if (data.assignments[i].floorNumber == 3 && data.assignments[i].status == STATUS_PENDING)
        {
            pendingIndex = i;
            break;
        }
    string freeSpace = buildParkingID(3, 31);
    check(validateParkingConfirmation(data, pendingIndex, freeSpace, false) == "", "free F3 space can be confirmed");
    check(validateParkingConfirmation(data, pendingIndex, buildParkingID(3, 1), false) != "", "occupied space rejected");
    check(validateParkingConfirmation(data, pendingIndex, buildParkingID(3, 45), false) != "",
          "Accessible space rejected for regular student");
    check(validateParkingConfirmation(data, pendingIndex, buildParkingID(2, 31), false) != "",
          "space on another floor rejected");
    data.assignments[pendingIndex].status = STATUS_PARKED;
    data.assignments[pendingIndex].parkingID = freeSpace;
    synchronizeAvailability(data);
    check(getCapacityInfo(data, 3, TYPE_STANDARD).available == before, "available capacity unchanged after confirm");

    cout << "=== Release returns capacity ===\n";
    data.assignments[pendingIndex].status = STATUS_RELEASED;
    synchronizeAvailability(data);
    check(getCapacityInfo(data, 3, TYPE_STANDARD).available == before + 1, "capacity +1 after release");
    check(data.spaces[findParkingSpace(data.spaces, data.spaceCount, freeSpace)].isAvailable,
          "released space is available again");

    cout << "\nUnit tests: " << passed << " passed, " << failed << " failed.\n";
    return failed == 0 ? 0 : 1;
}
