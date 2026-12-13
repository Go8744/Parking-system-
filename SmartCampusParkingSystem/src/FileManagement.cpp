// =====================================================================
// الملف: FileManagement.cpp  (File Management Module)
// الهدف: تحميل البيانات من الملفات النصية عند التشغيل، وحفظها بعد كل
//        عملية ناجحة، والتحقق من اتساقها.
//
// صيغة الملفات: كل سجل في سطر واحد، والحقول مفصولة بالرمز |
//   الأسطر التي تبدأ بـ # تعليقات توضيحية يتجاهلها البرنامج.
//   الحقل الفارغ يُكتب "-" حتى لا يختلط بفاصلين متتاليين.
//
// سياسة الأمان في الملفات:
//   1) لا نكتب فوق الملف الأصلي مباشرة: نكتب ملفًا مؤقتًا .tmp ثم نستبدل
//      به الملف الأصلي بعد نجاح الكتابة كاملة. لو فشلت الكتابة في المنتصف
//      يبقى الملف الأصلي سليمًا.
//   2) الأسطر التالفة لا تُحذف بصمت: نحفظ نسخة احتياطية .bak من الملف
//      الأصلي قبل أن يحدث أي حفظ جديد، ونعرض تحذيرًا.
//   3) ملف التخصيصات هو "مصدر الحقيقة" لحالة الإشغال؛ حالة Available/
//      Occupied في ملف المواقف نسخة مساعدة نعيد مزامنتها عند التشغيل.
// =====================================================================

#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
#include "Functions.h"

using namespace std;

// ---------------------------------------------------------------------
// buildFilePath: تكوين مسار الملف داخل مجلد البيانات، مثل data/vehicles.txt
// الرمز / يعمل على Windows و Linux عند فتح الملفات من C++.
// ---------------------------------------------------------------------
string buildFilePath(string folder, string fileName)
{
    return folder + "/" + fileName;
}

// ---------------------------------------------------------------------
// splitLine: تقسيم سطر إلى حقول باستخدام الفاصل |
// المعاملات: fields = مصفوفة تُملأ بالحقول، maxFields = حجمها.
// القيمة المرجعة: العدد الحقيقي للحقول في السطر (قد يكون أكبر من maxFields،
// وعندها لا نخزن الزائد حتى لا نكتب خارج حدود المصفوفة، لكن المستدعي
// يعرف أن السطر غير صالح لأن عدد الحقول غير مطابق).
// ---------------------------------------------------------------------
int splitLine(string line, char delimiter, string fields[], int maxFields)
{
    int count = 0;
    string current = "";

    for (int i = 0; i < (int)line.length(); i++)
    {
        if (line[i] == delimiter)
        {
            if (count < maxFields)
                fields[count] = trim(current);
            count++;
            current = "";
        }
        else
        {
            current += line[i];
        }
    }
    // الحقل الأخير بعد آخر فاصل
    if (count < maxFields)
        fields[count] = trim(current);
    count++;
    return count;
}

// ---------------------------------------------------------------------
// backupFile: نسخ الملف كما هو إلى ملف بالاسم نفسه مع إضافة .bak
// تُستخدم عند اكتشاف أسطر تالفة، حتى لا تضيع البيانات الأصلية.
// ---------------------------------------------------------------------
bool backupFile(string path)
{
    ifstream source(path.c_str(), ios::binary);
    if (!source)
        return false;
    ofstream backup((path + ".bak").c_str(), ios::binary);
    if (!backup)
        return false;

    backup << source.rdbuf();   // نسخ المحتوى بالكامل
    return !backup.fail();
}

// ---------------------------------------------------------------------
// replaceFile: استبدال الملف الأصلي بالملف المؤقت بعد نجاح الكتابة.
// على Linux/macOS تستبدل rename الملف مباشرة. على Windows تفشل rename إذا
// كان الملف الهدف موجودًا، لذلك نحذفه أولًا ثم نعيد المحاولة.
// ---------------------------------------------------------------------
bool replaceFile(string tempPath, string finalPath)
{
    if (rename(tempPath.c_str(), finalPath.c_str()) == 0)
        return true;

    remove(finalPath.c_str());
    if (rename(tempPath.c_str(), finalPath.c_str()) == 0)
        return true;

    remove(tempPath.c_str());
    return false;
}

// ---------------------------------------------------------------------
// دوال مساعدة داخلية للرسائل (static = مرئية داخل هذا الملف فقط)
// ---------------------------------------------------------------------
static void reportSkippedLine(string fileName, int lineNumber, string reason)
{
    printWarning(fileName + " line " + to_string(lineNumber) + " skipped: " + reason + ".");
}

// إذا وُجدت أسطر تالفة: ننشئ نسخة احتياطية قبل أي حفظ قد يكتب فوقها.
static void handleInvalidLines(string path, int invalidLines)
{
    if (invalidLines == 0)
        return;
    if (backupFile(path))
        printWarning(to_string(invalidLines) + " invalid line(s) ignored. Original kept in " + path + ".bak");
    else
        printWarning(to_string(invalidLines) + " invalid line(s) ignored. Backup could not be created!");
}

// =====================================================================
//                              التحميل
// =====================================================================

// ---------------------------------------------------------------------
// loadStudents: تحميل الطلاب المسجلين مسبقًا (الصيغة: StudentID|Yes/No).
// القيمة المرجعة: false إذا تعذر فتح الملف؛ بدونه لا يمكن السماح بأي دخول.
// البرنامج لا يكتب في هذا الملف أبدًا: الطالب لا يضيف نفسه ولا يغير تصريحه.
// ---------------------------------------------------------------------
bool loadStudents(SystemData& data)
{
    string path = buildFilePath(data.dataFolder, STUDENTS_FILE);
    ifstream inFile(path.c_str());
    if (!inFile)
        return false;

    string line;
    int lineNumber = 0;
    int invalidLines = 0;

    while (getline(inFile, line))
    {
        lineNumber++;
        line = trim(line);
        if (line.empty() || line[0] == '#')
            continue;   // سطر فارغ أو تعليق

        string fields[MAX_FIELDS];
        int fieldCount = splitLine(line, FIELD_DELIMITER, fields, MAX_FIELDS);

        // نحدد سبب الرفض (إن وجد) بسلسلة شروط if / else if
        string reason = "";
        if (fieldCount != 2)
            reason = "expected 2 fields";
        else if (!isValidStudentIDFormat(fields[0]))
            reason = "invalid Student ID";
        else if (fields[1] != "Yes" && fields[1] != "No")
            reason = "permit must be Yes or No";
        else if (findStudent(data.students, data.studentCount, fields[0]) != -1)
            reason = "duplicate Student ID";
        else if (data.studentCount >= MAX_STUDENTS)
            reason = "student storage is full";

        if (reason != "")
        {
            reportSkippedLine(STUDENTS_FILE, lineNumber, reason);
            invalidLines++;
            continue;
        }

        Student student;
        student.studentID = fields[0];
        student.hasAccessiblePermit = (fields[1] == "Yes");
        data.students[data.studentCount] = student;
        data.studentCount++;
    }

    // لا ننشئ نسخة احتياطية هنا لأن البرنامج لا يكتب في ملف الطلاب أبدًا
    if (invalidLines > 0)
        printWarning(to_string(invalidLines) + " invalid line(s) in " + STUDENTS_FILE + " were ignored.");
    return true;
}

// ---------------------------------------------------------------------
// loadVehicles: تحميل المركبات (الصيغة: Plate|Type|StudentID).
// إذا لم يوجد الملف فهذا تشغيل أول طبيعي ونبدأ بلا مركبات.
// ---------------------------------------------------------------------
void loadVehicles(SystemData& data)
{
    string path = buildFilePath(data.dataFolder, VEHICLES_FILE);
    ifstream inFile(path.c_str());
    if (!inFile)
    {
        printInfo(VEHICLES_FILE + " not found. Starting with no vehicle records.");
        return;
    }

    string line;
    int lineNumber = 0;
    int invalidLines = 0;

    while (getline(inFile, line))
    {
        lineNumber++;
        line = trim(line);
        if (line.empty() || line[0] == '#')
            continue;

        string fields[MAX_FIELDS];
        int fieldCount = splitLine(line, FIELD_DELIMITER, fields, MAX_FIELDS);

        // نتحقق أن نوع المركبة من القائمة المسموحة
        bool knownType = (fieldCount == 3) && isValidVehicleType(fields[1]);

        string plate = (fieldCount >= 1) ? normalizePlate(fields[0]) : "";
        string reason = "";
        if (fieldCount != 3)
            reason = "expected 3 fields";
        else if (!isValidPlate(plate))
            reason = "invalid plate number";
        else if (!knownType)
            reason = "unknown vehicle type";
        else if (!isValidStudentIDFormat(fields[2]))
            reason = "invalid last Student ID";
        else if (findVehicleByPlate(data.vehicles, data.vehicleCount, plate) != -1)
            reason = "duplicate plate number";
        else if (data.vehicleCount >= MAX_VEHICLES)
            reason = "vehicle storage is full";

        if (reason != "")
        {
            reportSkippedLine(VEHICLES_FILE, lineNumber, reason);
            invalidLines++;
            continue;
        }

        Vehicle vehicle;
        vehicle.plateNumber = plate;
        vehicle.vehicleType = fields[1];
        vehicle.lastStudentID = fields[2];
        data.vehicles[data.vehicleCount] = vehicle;
        data.vehicleCount++;
    }
    inFile.close();
    handleInvalidLines(path, invalidLines);
}

// ---------------------------------------------------------------------
// loadParkingSpaces: تحميل المواقف (ParkingID|Floor|Number|Type|Availability).
// القيمة المرجعة: false إذا لم يوجد الملف (يقرر المستدعي إنشاء المبنى).
// نتحقق أن الطابق والرقم داخل السطر يطابقان المعرف نفسه، حتى لا يوجد
// سجل يقول B01-F03-P07 بينما الطابق المكتوب 4.
// ---------------------------------------------------------------------
bool loadParkingSpaces(SystemData& data)
{
    string path = buildFilePath(data.dataFolder, PARKING_SPACES_FILE);
    ifstream inFile(path.c_str());
    if (!inFile)
        return false;

    string line;
    int lineNumber = 0;
    int invalidLines = 0;

    while (getline(inFile, line))
    {
        lineNumber++;
        line = trim(line);
        if (line.empty() || line[0] == '#')
            continue;

        string fields[MAX_FIELDS];
        int fieldCount = splitLine(line, FIELD_DELIMITER, fields, MAX_FIELDS);

        int idFloor = 0, idNumber = 0, floorValue = 0, numberValue = 0;
        string parkingID = (fieldCount >= 1) ? toUpperCase(fields[0]) : "";

        string reason = "";
        if (fieldCount != 5)
            reason = "expected 5 fields";
        else if (!parseParkingID(parkingID, idFloor, idNumber))
            reason = "invalid Parking ID";
        else if (!parseInteger(fields[1], floorValue) || !parseInteger(fields[2], numberValue) ||
                 floorValue != idFloor || numberValue != idNumber)
            reason = "floor/number do not match the Parking ID";
        else if (!isValidParkingType(fields[3]))
            reason = "invalid parking type";
        else if (fields[4] != AVAILABLE_TEXT && fields[4] != OCCUPIED_TEXT)
            reason = "availability must be Available or Occupied";
        else if (findParkingSpace(data.spaces, data.spaceCount, parkingID) != -1)
            reason = "duplicate Parking ID";
        else if (!hasTypeQuota(data, floorValue, fields[3]))
            reason = "exceeds the approved " + fields[3] + " spaces for floor " + twoDigits(floorValue);
        else if (data.spaceCount >= MAX_PARKING_SPACES)
            reason = "parking storage is full";

        if (reason != "")
        {
            reportSkippedLine(PARKING_SPACES_FILE, lineNumber, reason);
            invalidLines++;
            continue;
        }

        ParkingSpace space;
        space.parkingID     = parkingID;
        space.floorNumber   = floorValue;
        space.parkingNumber = numberValue;
        space.parkingType   = fields[3];
        space.isAvailable   = (fields[4] == AVAILABLE_TEXT);
        // insertParkingSpaceSorted تضمن الترتيب حتى لو كان الملف غير مرتب
        insertParkingSpaceSorted(data, space);
    }
    inFile.close();
    handleInvalidLines(path, invalidLines);
    return true;
}

// ---------------------------------------------------------------------
// validateAssignmentFields: دالة مساعدة داخلية تفحص سجل تخصيص بعد قراءته.
// القيمة المرجعة: "" إذا كان صالحًا، وإلا سبب الرفض.
// قواعد الحالة:
//   Pending  -> لا يوجد موقف فعلي بعد (parkingID = "-")
//   Parked   -> يجب وجود parkingID صحيح وفي الطابق نفسه
//   Released -> سجل تاريخي؛ قد يحتوي parkingID أو "-" (إذا أُلغي قبل التأكيد)
// ---------------------------------------------------------------------
static string validateAssignmentFields(const ParkingAssignment& a, const SystemData& data)
{
    if (a.assignmentID <= 0)
        return "invalid assignment ID";
    for (int i = 0; i < data.assignmentCount; i++)
        if (data.assignments[i].assignmentID == a.assignmentID)
            return "duplicate assignment ID";
    if (!isValidStudentIDFormat(a.studentID))
        return "invalid Student ID";
    if (!isValidPlate(a.plateNumber))
        return "invalid plate number";
    if (!isValidVehicleType(a.vehicleType))
        return "unknown vehicle type";
    if (a.floorNumber < 1 || a.floorNumber > NUMBER_OF_FLOORS)
        return "floor out of range";
    if (!isValidParkingType(a.parkingType))
        return "invalid parking type";
    if (a.status != STATUS_PENDING && a.status != STATUS_PARKED && a.status != STATUS_RELEASED)
        return "invalid status";
    if (a.entryDate == EMPTY_FIELD || a.entryTime == EMPTY_FIELD)
        return "missing entry date/time";

    if (a.status == STATUS_PENDING && a.parkingID != EMPTY_FIELD)
        return "Pending assignment must not have a Parking ID";

    if (a.parkingID != EMPTY_FIELD)
    {
        int floorNumber = 0, parkingNumber = 0;
        if (!parseParkingID(a.parkingID, floorNumber, parkingNumber))
            return "invalid Parking ID";
        if (floorNumber != a.floorNumber)
            return "Parking ID is not on the assignment floor";
    }
    else if (a.status == STATUS_PARKED)
    {
        return "Parked assignment without a Parking ID";
    }
    return "";
}

// ---------------------------------------------------------------------
// loadParkingAssignments: تحميل التخصيصات بحالاتها الثلاث (12 حقلًا).
// يحفظ كل تخصيص لوحة المركبة ونوعها وقت الزيارة، فيبقى السجل التاريخي
// صحيحًا حتى لو عُدِّل سجل المركبة أو حُذف لاحقًا.
// بهذا نستعيد Pending و Parked بعد إعادة التشغيل ونحافظ على سجل Released.
// ---------------------------------------------------------------------
void loadParkingAssignments(SystemData& data)
{
    string path = buildFilePath(data.dataFolder, ASSIGNMENTS_FILE);
    ifstream inFile(path.c_str());
    if (!inFile)
    {
        printInfo(ASSIGNMENTS_FILE + " not found. Starting with no assignment records.");
        return;
    }

    string line;
    int lineNumber = 0;
    int invalidLines = 0;

    while (getline(inFile, line))
    {
        lineNumber++;
        line = trim(line);
        if (line.empty() || line[0] == '#')
            continue;

        string fields[MAX_FIELDS];
        int fieldCount = splitLine(line, FIELD_DELIMITER, fields, MAX_FIELDS);

        string reason = "";
        ParkingAssignment a;
        int idValue = 0, floorValue = 0;

        if (fieldCount != 12)
            reason = "expected 12 fields";
        else if (!parseInteger(fields[0], idValue) || !parseInteger(fields[4], floorValue))
            reason = "assignment ID and floor must be numbers";
        else if (data.assignmentCount >= MAX_ASSIGNMENTS)
            reason = "assignment storage is full";
        else
        {
            a.assignmentID         = idValue;
            a.studentID            = fields[1];
            a.plateNumber          = normalizePlate(fields[2]);
            a.vehicleType          = fields[3];
            a.floorNumber          = floorValue;
            a.parkingType          = fields[5];
            a.parkingID            = toUpperCase(fields[6]);
            a.entryDate            = fields[7];
            a.entryTime            = fields[8];
            a.confirmationDateTime = fields[9];
            a.releaseDateTime      = fields[10];
            a.status               = fields[11];
            reason = validateAssignmentFields(a, data);
        }

        if (reason != "")
        {
            reportSkippedLine(ASSIGNMENTS_FILE, lineNumber, reason);
            invalidLines++;
            continue;
        }

        data.assignments[data.assignmentCount] = a;
        data.assignmentCount++;
    }
    inFile.close();
    handleInvalidLines(path, invalidLines);
}

// =====================================================================
//                               الحفظ
// =====================================================================
// كل دالة حفظ: تكتب ملفًا مؤقتًا، تتحقق من نجاح الكتابة، ثم تستبدل الأصلي.
// القيمة المرجعة: true فقط إذا اكتمل الحفظ فعليًا. المستدعي لا يعرض نجاح
// العملية ولا يفتح البوابة إلا إذا كانت النتيجة true.

bool saveVehicles(const SystemData& data)
{
    string finalPath = buildFilePath(data.dataFolder, VEHICLES_FILE);
    string tempPath  = finalPath + ".tmp";

    ofstream outFile(tempPath.c_str());
    if (!outFile)
        return false;

    outFile << "# Smart Campus Parking System - Vehicle records (no ownership; any registered student may use any vehicle)\n";
    outFile << "# Format: PlateNumber|VehicleType|LastStudentID\n";
    for (int i = 0; i < data.vehicleCount; i++)
    {
        const Vehicle& v = data.vehicles[i];
        outFile << v.plateNumber << FIELD_DELIMITER << v.vehicleType << FIELD_DELIMITER
                << v.lastStudentID << "\n";
    }

    outFile.close();
    if (outFile.fail())
    {
        remove(tempPath.c_str());
        return false;
    }
    return replaceFile(tempPath, finalPath);
}

// saveParkingSpaces: تحفظ المواقف الـ 250 (أو العدد الحالي) بالطريقة الآمنة نفسها:
// الكتابة في ملف .tmp ثم استبدال الأصلي. ترجع false إذا فشلت الكتابة،
// فتتراجع الدالة المستدعية عن التعديل ولا تعرض رسالة نجاح.
bool saveParkingSpaces(const SystemData& data)
{
    string finalPath = buildFilePath(data.dataFolder, PARKING_SPACES_FILE);
    string tempPath  = finalPath + ".tmp";

    ofstream outFile(tempPath.c_str());
    if (!outFile)
        return false;

    outFile << "# Smart Campus Parking System - Parking spaces of building " << BUILDING_ID << "\n";
    outFile << "# Format: ParkingID|FloorNumber|ParkingNumber|ParkingType|Availability\n";
    outFile << "# Availability is rebuilt from Parked assignments every time the program starts.\n";
    for (int i = 0; i < data.spaceCount; i++)
    {
        const ParkingSpace& s = data.spaces[i];
        outFile << s.parkingID << FIELD_DELIMITER << s.floorNumber << FIELD_DELIMITER
                << s.parkingNumber << FIELD_DELIMITER << s.parkingType << FIELD_DELIMITER
                << (s.isAvailable ? AVAILABLE_TEXT : OCCUPIED_TEXT) << "\n";
    }

    outFile.close();
    if (outFile.fail())
    {
        remove(tempPath.c_str());
        return false;
    }
    return replaceFile(tempPath, finalPath);
}

// saveParkingAssignments: تحفظ كل التخصيصات (النشطة والتاريخية) في 12 حقلًا.
// هذا الملف هو "مصدر الحقيقة" للإشغال والسعة، لذلك فشل حفظه يلغي العملية
// (مثلًا لا تُفتح البوابة عند الدخول).
bool saveParkingAssignments(const SystemData& data)
{
    string finalPath = buildFilePath(data.dataFolder, ASSIGNMENTS_FILE);
    string tempPath  = finalPath + ".tmp";

    ofstream outFile(tempPath.c_str());
    if (!outFile)
        return false;

    outFile << "# Smart Campus Parking System - Parking assignments (active and history)\n";
    outFile << "# Format: AssignmentID|StudentID|PlateNumber|VehicleType|FloorNumber|ParkingType|ParkingID|"
               "EntryDate|EntryTime|ConfirmationDateTime|ReleaseDateTime|Status\n";
    for (int i = 0; i < data.assignmentCount; i++)
    {
        const ParkingAssignment& a = data.assignments[i];
        outFile << a.assignmentID << FIELD_DELIMITER << a.studentID << FIELD_DELIMITER
                << a.plateNumber << FIELD_DELIMITER << a.vehicleType << FIELD_DELIMITER
                << a.floorNumber << FIELD_DELIMITER
                << a.parkingType << FIELD_DELIMITER << a.parkingID << FIELD_DELIMITER
                << a.entryDate << FIELD_DELIMITER << a.entryTime << FIELD_DELIMITER
                << a.confirmationDateTime << FIELD_DELIMITER << a.releaseDateTime << FIELD_DELIMITER
                << a.status << "\n";
    }

    outFile.close();
    if (outFile.fail())
    {
        remove(tempPath.c_str());
        return false;
    }
    return replaceFile(tempPath, finalPath);
}

// =====================================================================
//                       الاتساق بين المواقف والتخصيصات
// =====================================================================

// ---------------------------------------------------------------------
// synchronizeAvailability: إعادة بناء حالة كل موقف من التخصيصات Parked.
// الموقف مشغول إذا وُجد تخصيص Parked يشير إليه، ومتاح في غير ذلك.
// القيمة المرجعة: عدد المواقف التي تغيرت حالتها (كانت غير متطابقة).
// ---------------------------------------------------------------------
int synchronizeAvailability(SystemData& data)
{
    int changed = 0;
    for (int i = 0; i < data.spaceCount; i++)
    {
        bool shouldBeAvailable = (findParkedAssignmentBySpace(data, data.spaces[i].parkingID) == -1);
        if (data.spaces[i].isAvailable != shouldBeAvailable)
        {
            data.spaces[i].isAvailable = shouldBeAvailable;
            changed++;
        }
    }
    return changed;
}

// دالة مساعدة: تسجيل مشكلة وطباعتها عند الطلب.
static void reportProblem(int& problems, bool showDetails, string message)
{
    problems++;
    if (showDetails)
        printWarning(message);
}

// ---------------------------------------------------------------------
// checkDataConsistency: فحص العلاقات بين السجلات النشطة.
// لا نحذف أو نعدل أي سجل هنا؛ نكتفي بالإبلاغ حتى لا تضيع بيانات بصمت.
// التخصيصات Released لا تُفحص لأنها لقطة تاريخية قد تذكر مركبة حُذفت لاحقًا.
// القيمة المرجعة: عدد المشكلات المكتشفة.
// ---------------------------------------------------------------------
int checkDataConsistency(const SystemData& data, bool showDetails)
{
    int problems = 0;

    for (int i = 0; i < data.assignmentCount; i++)
    {
        const ParkingAssignment& a = data.assignments[i];
        if (!isActiveStatus(a.status))
            continue;

        string label = "Assignment #" + to_string(a.assignmentID);

        // 1) الطالب مسجل؟ وإذا كان النوع Accessible هل لديه تصريح؟
        int s = findStudent(data.students, data.studentCount, a.studentID);
        if (s == -1)
            reportProblem(problems, showDetails, label + ": student " + a.studentID + " is not registered.");
        else if (a.parkingType == TYPE_ACCESSIBLE && !data.students[s].hasAccessiblePermit)
            reportProblem(problems, showDetails, label + ": Accessible parking without a permit.");

        // 2) مركبة التخصيص النشط موجودة في سجلات المركبات؟
        // (لا نفحص "الملكية": أي طالب مسجل يستطيع الدخول بأي مركبة.)
        int v = findVehicleByPlate(data.vehicles, data.vehicleCount, a.plateNumber);
        if (v == -1)
            reportProblem(problems, showDetails, label + ": vehicle " + a.plateNumber +
                                                 " is not in the vehicle records.");

        // 3) Parked: الموقف موجود ويطابق الطابق والنوع؟
        if (a.status == STATUS_PARKED)
        {
            int p = findParkingSpace(data.spaces, data.spaceCount, a.parkingID);
            if (p == -1)
                reportProblem(problems, showDetails, label + ": parking space " + a.parkingID + " does not exist.");
            else if (data.spaces[p].parkingType != a.parkingType)
                reportProblem(problems, showDetails, label + ": parking type does not match " + a.parkingID + ".");
        }

        // 4) تكرار التخصيصات النشطة (نقارن فقط مع ما بعده لتجنب التكرار)
        for (int j = i + 1; j < data.assignmentCount; j++)
        {
            const ParkingAssignment& b = data.assignments[j];
            if (!isActiveStatus(b.status))
                continue;
            if (b.studentID == a.studentID)
                reportProblem(problems, showDetails, "Student " + a.studentID + " has more than one active assignment.");
            if (b.plateNumber == a.plateNumber)
                reportProblem(problems, showDetails, "Vehicle " + a.plateNumber + " has more than one active assignment.");
            if (a.status == STATUS_PARKED && b.status == STATUS_PARKED && a.parkingID == b.parkingID)
                reportProblem(problems, showDetails, "Two vehicles are recorded in " + a.parkingID + ".");
        }
    }

    // 5) لا يتجاوز (Parked + Pending) عدد المواقف لكل طابق ونوع
    for (int floor = 1; floor <= NUMBER_OF_FLOORS; floor++)
    {
        for (int t = 0; t < 2; t++)
        {
            string type = (t == 0) ? TYPE_STANDARD : TYPE_ACCESSIBLE;
            CapacityInfo info = getCapacityInfo(data, floor, type);
            if (info.parked + info.pending > info.total)
                reportProblem(problems, showDetails, "Floor " + twoDigits(floor) + " " + type + ": " +
                              to_string(info.parked + info.pending) + " active assignments exceed " +
                              to_string(info.total) + " spaces.");
        }
    }

    // 6) حالة الموقف المحفوظة تطابق التخصيصات؟
    for (int i = 0; i < data.spaceCount; i++)
    {
        bool shouldBeAvailable = (findParkedAssignmentBySpace(data, data.spaces[i].parkingID) == -1);
        if (data.spaces[i].isAvailable != shouldBeAvailable)
            reportProblem(problems, showDetails, data.spaces[i].parkingID +
                          ": availability does not match the parking assignments.");
    }
    return problems;
}

// ---------------------------------------------------------------------
// loadAllData: تحميل كل البيانات عند بدء التشغيل بالترتيب الصحيح:
//   1) الطلاب (إلزامي)  2) المواقف (أو إنشاء المبنى الابتدائي)
//   3) المركبات  4) التخصيصات  5) مزامنة حالة المواقف  6) فحص الاتساق
// القيمة المرجعة: false إذا تعذر تشغيل النظام (لا يوجد طلاب مسجلون).
// ---------------------------------------------------------------------
bool loadAllData(SystemData& data)
{
    data.studentCount = 0;
    data.vehicleCount = 0;
    data.spaceCount = 0;
    data.assignmentCount = 0;

    printSystemHeader();
    cout << "  Loading system data from folder: " << data.dataFolder << "\n";

    if (!loadStudents(data))
    {
        printError("Cannot open " + buildFilePath(data.dataFolder, STUDENTS_FILE) + ".");
        printInfo("Run the program from the project folder that contains the '" +
                  data.dataFolder + "' folder.");
        return false;
    }
    if (data.studentCount == 0)
    {
        printError("No valid registered students were found. Access cannot be granted.");
        return false;
    }

    bool spacesFileFound = loadParkingSpaces(data);
    if (!spacesFileFound || data.spaceCount == 0)
    {
        printInfo("No parking space records found. Creating the initial building layout.");
        initializeDefaultSpaces(data);
        if (!saveParkingSpaces(data))
            printWarning("The initial parking layout could not be saved to a file.");
    }

    loadVehicles(data);
    loadParkingAssignments(data);

    int corrected = synchronizeAvailability(data);
    if (corrected > 0)
    {
        printWarning(to_string(corrected) + " parking availability value(s) did not match the "
                     "assignments and were rebuilt.");
        if (!saveParkingSpaces(data))
            printWarning("The corrected parking availability could not be saved.");
    }

    int problems = checkDataConsistency(data, true);
    if (problems > 0)
        printWarning(to_string(problems) + " consistency problem(s) found. Records were kept unchanged; "
                     "review them in Maintenance Mode.");

    int active = 0;
    for (int i = 0; i < data.assignmentCount; i++)
        if (isActiveStatus(data.assignments[i].status))
            active++;

    printField("Registered students", to_string(data.studentCount));
    printField("Parking spaces", to_string(data.spaceCount));
    printField("Vehicle records", to_string(data.vehicleCount));
    printField("Assignment records", to_string(data.assignmentCount) + " (" + to_string(active) + " active)");
    printSuccess("System data loaded.");
    return true;
}
