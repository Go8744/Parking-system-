// =====================================================================
// الملف: Reports.cpp  (Parking Map and Statistics Module)
// الهدف: عرض الخريطة النصية للطوابق ولوحة الإحصائيات.
// كل الأرقام تُحسب لحظيًا من سجلات المواقف والتخصيصات الفعلية.
//
// الخصوصية: لا تعرض هذه الوحدة أي رقم لوحة أو رقم جامعي لطالب آخر.
// =====================================================================

#include <iostream>
#include <iomanip>
#include <string>
#include "Functions.h"

using namespace std;

// عدد المواقف في كل صف من صفوف الخريطة: 50 موقفًا = 5 صفوف × 10 مواقف.
const int MAP_COLUMNS = 10;

// ---------------------------------------------------------------------
// calculatePercentage: نسبة مئوية آمنة.
// إذا كان المقام صفرًا (مثلًا لا توجد مواقف) نرجع 0 بدل القسمة على صفر.
// نضرب في 100.0 (عدد عشري) حتى لا تتحول القسمة إلى قسمة أعداد صحيحة.
// ---------------------------------------------------------------------
double calculatePercentage(int part, int total)
{
    if (total <= 0)
        return 0.0;
    return part * 100.0 / total;
}

// نسبة الإشغال الفعلي = المواقف المشغولة فعلًا (Parked) / إجمالي المواقف.
double calculateOccupancyRate(int parkedCount, int totalSpaces)
{
    return calculatePercentage(parkedCount, totalSpaces);
}

// نسبة استخدام السعة = (Parked + Pending) / إجمالي المواقف.
// تكون أكبر من نسبة الإشغال لأن Pending يستهلك سعة دون شغل موقف محدد.
double calculateCapacityUtilization(int parkedCount, int pendingCount, int totalSpaces)
{
    return calculatePercentage(parkedCount + pendingCount, totalSpaces);
}

// ---------------------------------------------------------------------
// getMapCode: رمز الخلية في الخريطة (دالة مساعدة داخلية).
//   SA/SO : Standard متاح/مشغول      DA/DO : Accessible متاح/مشغول
//   DX    : Accessible لطالب بلا تصريح (لا يظهر كخيار متاح له)
//   **    : موقف مركبة الطالب نفسه    --    : لا يوجد موقف بهذا الرقم
// ---------------------------------------------------------------------
static string getMapCode(const SystemData& data, string parkingID, bool hasPermit,
                         string highlightParkingID)
{
    int index = findParkingSpace(data.spaces, data.spaceCount, parkingID);
    if (index == -1)
        return "--";
    if (parkingID == highlightParkingID)
        return "**";

    const ParkingSpace& space = data.spaces[index];
    if (space.parkingType == TYPE_ACCESSIBLE)
    {
        if (!hasPermit)
            return "DX";
        // المعامل الشرطي (شرط ? قيمة1 : قيمة2) اختصار لـ if/else يرجع قيمة:
        // إذا كان الموقف متاحًا نرجع "DA"، وإلا نرجع "DO".
        return space.isAvailable ? "DA" : "DO";
    }
    return space.isAvailable ? "SA" : "SO";
}

// ---------------------------------------------------------------------
// displayFloorMap: خريطة طابق واحد على شكل صفوف (5 × 10).
// حلقتان متداخلتان: الخارجية للصفوف والداخلية للأعمدة، ورقم الموقف
// = row * 10 + column. تحت الخريطة نعرض Pending منفصلًا لأنه حجز سعة
// وليس موقفًا محددًا، فلا يجوز إظهاره على خلية بعينها.
// ---------------------------------------------------------------------
void displayFloorMap(const SystemData& data, int floorNumber, bool hasPermit, string highlightParkingID)
{
    cout << "\n";
    printLine('-');
    printCentered("FLOOR " + twoDigits(floorNumber) + " - BUILDING " + BUILDING_ID);
    printLine('-');

    int rows = (MAX_SPACES_PER_FLOOR + MAP_COLUMNS - 1) / MAP_COLUMNS;   // تقريب للأعلى
    for (int row = 0; row < rows; row++)
    {
        cout << "  ";
        for (int column = 1; column <= MAP_COLUMNS; column++)
        {
            int number = row * MAP_COLUMNS + column;
            if (number > MAX_SPACES_PER_FLOOR)
                break;
            string parkingID = buildParkingID(floorNumber, number);
            cout << twoDigits(number) << ":" << getMapCode(data, parkingID, hasPermit, highlightParkingID) << " ";
        }
        cout << "\n";
    }

    CapacityInfo standard = getCapacityInfo(data, floorNumber, TYPE_STANDARD);
    cout << "\n  Standard   : " << standard.total << " spaces | " << standard.parked << " parked | "
         << standard.pending << " pending | " << standard.available << " available capacity\n";

    if (hasPermit)
    {
        CapacityInfo accessible = getCapacityInfo(data, floorNumber, TYPE_ACCESSIBLE);
        cout << "  Accessible : " << accessible.total << " spaces | " << accessible.parked << " parked | "
             << accessible.pending << " pending | " << accessible.available << " available capacity\n";
    }
    else
    {
        cout << "  Accessible : reserved for students with an accessible parking permit\n";
    }
}

// ---------------------------------------------------------------------
// displayParkingMap: خدمة "View Parking Map".
// إذا كانت مركبة الطالب متوقفة (Parked) نميز موقفها بالرمز ** تلقائيًا.
// ---------------------------------------------------------------------
void displayParkingMap(const SystemData& data, int studentIndex)
{
    printTitle("PARKING MAP");
    const Student& student = data.students[studentIndex];
    bool hasPermit = student.hasAccessiblePermit;

    cout << "  Legend: SA = Standard available   SO = Standard occupied\n";
    if (hasPermit)
        cout << "          DA = Accessible available DO = Accessible occupied\n";
    else
        cout << "          DX = Accessible (permit holders only)\n";
    cout << "          ** = Your vehicle         -- = No space at this number\n\n";

    int floorChoice = readInteger("Enter floor number (1-" + to_string(NUMBER_OF_FLOORS) +
                                  "), or 0 for all floors: ", 0, NUMBER_OF_FLOORS);

    // موقف مركبة الطالب (إن كانت Parked) لتمييزه في الخريطة
    string myParkingID = "";
    int a = findActiveAssignmentByStudent(data, student.studentID);
    if (a != -1 && data.assignments[a].status == STATUS_PARKED)
        myParkingID = data.assignments[a].parkingID;

    if (floorChoice == 0)
    {
        for (int floor = 1; floor <= NUMBER_OF_FLOORS; floor++)
            displayFloorMap(data, floor, hasPermit, myParkingID);
    }
    else
    {
        displayFloorMap(data, floorChoice, hasPermit, myParkingID);
    }

    cout << "\n";
    printInfo("Pending entries reserve capacity but are not shown on a specific space");
    printInfo("until the student confirms the actual parking number.");
}

// ---------------------------------------------------------------------
// displayParkingStatistics: لوحة إحصائيات مبسطة للمبنى ولكل طابق.
// نجمع الأرقام بحلقة على الطوابق والنوعين بدل الاعتماد على أرقام ثابتة.
// ---------------------------------------------------------------------
void displayParkingStatistics(const SystemData& data, int studentIndex)
{
    printTitle("PARKING STATISTICS");
    bool hasPermit = data.students[studentIndex].hasAccessiblePermit;

    int standardTotal = 0, accessibleTotal = 0;
    int parked = 0, pending = 0, available = 0;
    int availableForMe = 0;

    for (int floor = 1; floor <= NUMBER_OF_FLOORS; floor++)
    {
        CapacityInfo s = getCapacityInfo(data, floor, TYPE_STANDARD);
        CapacityInfo d = getCapacityInfo(data, floor, TYPE_ACCESSIBLE);

        standardTotal   += s.total;
        accessibleTotal += d.total;
        parked          += s.parked + d.parked;
        pending         += s.pending + d.pending;
        available       += s.available + d.available;

        availableForMe  += s.available;
        if (hasPermit)
            availableForMe += d.available;
    }
    int totalSpaces = standardTotal + accessibleTotal;

    printField("Building", BUILDING_ID + " - " + BUILDING_NAME);
    printField("Total Floors", to_string(NUMBER_OF_FLOORS));
    printField("Total Parking Spaces", to_string(totalSpaces));
    printField("Standard Spaces", to_string(standardTotal));
    printField("Accessible Spaces", to_string(accessibleTotal));
    cout << "\n";
    printField("Occupied (Parked)", to_string(parked));
    printField("Pending Entries", to_string(pending));
    printField("Active Assignments", to_string(parked + pending));
    printField("Available Capacity", to_string(available));
    printField("Available For You", to_string(availableForMe) + (hasPermit ? " (Standard + Accessible)"
                                                                          : " (Standard only)"));
    printField("Vehicle Records", to_string(data.vehicleCount));
    cout << "\n";
    printField("Occupancy Rate", formatPercentage(calculateOccupancyRate(parked, totalSpaces)));
    printField("Capacity Utilization",
               formatPercentage(calculateCapacityUtilization(parked, pending, totalSpaces)));
    cout << "  Occupancy Rate       = Parked / Total Spaces x 100\n";
    cout << "  Capacity Utilization = (Parked + Pending) / Total Spaces x 100\n";

    // جدول لكل طابق
    cout << "\n  " << left << setw(7) << "Floor" << setw(13) << "Type" << right << setw(6) << "Total"
         << setw(8) << "Parked" << setw(9) << "Pending" << setw(11) << "Available" << "\n";
    cout << "  " << string(LINE_WIDTH - 6, '-') << "\n";
    for (int floor = 1; floor <= NUMBER_OF_FLOORS; floor++)
    {
        for (int t = 0; t < 2; t++)
        {
            string type = (t == 0) ? TYPE_STANDARD : TYPE_ACCESSIBLE;
            CapacityInfo info = getCapacityInfo(data, floor, type);
            string floorLabel = (t == 0) ? ("F" + twoDigits(floor)) : "";
            string typeLabel  = (type == TYPE_ACCESSIBLE && !hasPermit) ? type + "*" : type;

            cout << "  " << left << setw(7) << floorLabel << setw(13) << typeLabel << right
                 << setw(6) << info.total << setw(8) << info.parked << setw(9) << info.pending
                 << setw(11) << info.available << "\n";
        }
    }
    cout << "  " << string(LINE_WIDTH - 6, '-') << "\n";
    if (!hasPermit)
        cout << "  * Reserved for students with an accessible parking permit.\n";
}
