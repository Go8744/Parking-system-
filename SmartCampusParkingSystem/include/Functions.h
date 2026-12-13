// =====================================================================
// الملف: Functions.h
// الهدف: يحتوي على "النماذج الأولية" (Function Prototypes) لكل دوال
//        المشروع مقسمة حسب الوحدات الوظيفية. كل ملف .cpp يضمّ هذا الملف
//        حتى يعرف المترجم توقيع أي دالة قبل استدعائها من ملف آخر.
//
// قاعدة في تمرير المعاملات اتبعناها في المشروع:
//   - string بالقيمة (بدون &): الدالة تقرأ النص فقط.
//   - int& أو string&: الدالة "تُرجع" قيمة إضافية عبر هذا المعامل.
//   - SystemData& data: الدالة قد تعدّل البيانات (إضافة/حذف/تحديث).
//   - const SystemData& data: الدالة تقرأ فقط، و & لتجنب نسخ هيكل كبير.
//   - const Vehicle vehicles[]: مصفوفة للقراءة فقط (المصفوفات لا تُنسخ أصلًا).
// =====================================================================

#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <string>
#include "Constants.h"
#include "Structures.h"

// =====================================================================
// Utilities.cpp — أدوات عامة: النصوص، المدخلات، التاريخ والوقت، الطباعة
// =====================================================================
std::string trim(std::string text);
std::string toUpperCase(std::string text);
bool        isAllDigits(std::string text);
bool        parseInteger(std::string text, int& value);
std::string twoDigits(int number);

std::string readLine(std::string prompt);
int         readInteger(std::string prompt, int minValue, int maxValue);
bool        readYesNo(std::string prompt);

std::string getCurrentDate();
std::string getCurrentTime();
std::string getCurrentDateTime();

void        printLine(char symbol);
void        printCentered(std::string text);
void        printSystemHeader();
void        printTitle(std::string title);
void        printField(std::string label, std::string value);
void        printSuccess(std::string message);
void        printError(std::string message);
void        printWarning(std::string message);
void        printInfo(std::string message);
std::string formatPercentage(double value);

// =====================================================================
// StudentAccess.cpp — التحقق من الرقم الجامعي والتصاريح والجلسة
// =====================================================================
bool isValidStudentIDFormat(std::string studentID);
int  findStudent(const Student students[], int studentCount, std::string studentID);
bool hasAccessiblePermission(const SystemData& data, std::string studentID);
int  studentAccessScreen(const SystemData& data);
void displayStudentMenu(const SystemData& data, int studentIndex);

// =====================================================================
// VehicleManagement.cpp — سجلات المركبات (دون ملكية ودون حد لكل طالب)
// =====================================================================
std::string normalizePlate(std::string plate);
bool        isValidPlate(std::string plate);
bool        isValidVehicleType(std::string type);
int         findVehicleByPlate(const Vehicle vehicles[], int vehicleCount, std::string plate);
std::string readVehicleType();
std::string readPlateNumber(std::string prompt);
bool        readEntryVehicle(const SystemData& data, std::string& plate, std::string& vehicleType);
int         readVehicleRecord(const SystemData& data, std::string purpose);
void        addVehicle(SystemData& data, std::string studentID);
void        updateVehicle(SystemData& data);
void        deleteVehicle(SystemData& data);
void        searchVehicle(const SystemData& data, std::string studentID);
void        displayMyVehicleHistory(const SystemData& data, std::string studentID);
void        vehicleRecordsMenu(SystemData& data, std::string studentID);
void        removeVehicleAt(SystemData& data, int index);
void        insertVehicleAt(SystemData& data, int index, Vehicle vehicle);

// =====================================================================
// ParkingManagement.cpp — سجلات المواقف والبحث وأدوات الصيانة
// =====================================================================
std::string buildParkingID(int floorNumber, int parkingNumber);
bool        parseParkingID(std::string parkingID, int& floorNumber, int& parkingNumber);
int         findParkingSpace(const ParkingSpace spaces[], int spaceCount, std::string parkingID);
std::string buildLocationText(const ParkingSpace& space);
bool        isValidParkingType(std::string type);
int         getTypeQuota(std::string type);
bool        hasTypeQuota(const SystemData& data, int floorNumber, std::string type);
void        initializeDefaultSpaces(SystemData& data);
void        displayParkingInformation(const SystemData& data, int spaceIndex, int studentIndex);
void        searchParkingSpace(const SystemData& data, int studentIndex);
int         insertParkingSpaceSorted(SystemData& data, ParkingSpace space);
void        removeParkingSpaceAt(SystemData& data, int index);

bool        maintenanceLogin();
void        runMaintenanceMode(SystemData& data);
void        displayParkingSpacesList(const SystemData& data);
void        addParkingSpace(SystemData& data);
void        updateParkingSpace(SystemData& data);
void        deleteParkingSpace(SystemData& data);
void        displayAssignmentRecords(const SystemData& data);
void        runConsistencyCheck(SystemData& data);

// =====================================================================
// ParkingAssignment.cpp — حساب السعة، اقتراح الطابق، التخصيص على مرحلتين،
//                         البوابة، العثور على المركبة، المغادرة
// =====================================================================
int          calculateAvailableCapacity(int totalSpaces, int parkedCount, int pendingCount);
int          countSpacesByFloorAndType(const SystemData& data, int floorNumber, std::string type);
int          countAssignments(const SystemData& data, int floorNumber, std::string type, std::string status);
CapacityInfo getCapacityInfo(const SystemData& data, int floorNumber, std::string type);
bool         canUseParkingType(bool hasPermit, std::string type);
std::string  getFloorStatusForStudent(const SystemData& data, int floorNumber, bool hasPermit);
int          recommendNearestFloor(const SystemData& data, std::string type);
bool         recommendForStudent(const SystemData& data, bool hasPermit, int& floorNumber, std::string& type);
void         displayAvailableFloors(const SystemData& data, bool hasPermit, int recommendedFloor);
void         viewAvailableFloors(const SystemData& data, int studentIndex);

bool         isActiveStatus(std::string status);
int          findActiveAssignmentByStudent(const SystemData& data, std::string studentID);
int          findActiveAssignmentByPlate(const SystemData& data, std::string plate);
int          findParkedAssignmentBySpace(const SystemData& data, std::string parkingID);
int          getNextAssignmentID(const SystemData& data);

bool         chooseFloorAndType(const SystemData& data, bool hasPermit, int& floorNumber, std::string& type);
bool         createPendingAssignment(SystemData& data, int studentIndex, std::string plate,
                                     std::string vehicleType, int floorNumber, std::string type);
void         enterParkingBuilding(SystemData& data, int studentIndex);
void         displayEntryConfirmation(const ParkingAssignment& assignment);
void         simulateParking(const ParkingAssignment& assignment);
void         openGate();
void         closeGate();

std::string  validateParkingConfirmation(const SystemData& data, int assignmentIndex,
                                         std::string parkingID, bool hasPermit);
void         confirmParkingLocation(SystemData& data, int studentIndex);
bool         cancelPendingAssignment(SystemData& data, int assignmentIndex);
void         resumePendingEntry(SystemData& data, int studentIndex);
void         findMyVehicle(const SystemData& data, int studentIndex);
void         exitParkingBuilding(SystemData& data, int studentIndex);
void         displayAssignmentDetails(const ParkingAssignment& assignment);
void         displayActiveAssignmentSummary(const SystemData& data, std::string studentID);

// =====================================================================
// Reports.cpp — الخريطة النصية والإحصائيات
// =====================================================================
double calculatePercentage(int part, int total);
double calculateOccupancyRate(int parkedCount, int totalSpaces);
double calculateCapacityUtilization(int parkedCount, int pendingCount, int totalSpaces);
void   displayFloorMap(const SystemData& data, int floorNumber, bool hasPermit, std::string highlightParkingID);
void   displayParkingMap(const SystemData& data, int studentIndex);
void   displayParkingStatistics(const SystemData& data, int studentIndex);

// =====================================================================
// FileManagement.cpp — تحميل البيانات وحفظها والتحقق من اتساقها
// =====================================================================
std::string buildFilePath(std::string folder, std::string fileName);
int         splitLine(std::string line, char delimiter, std::string fields[], int maxFields);
bool        backupFile(std::string path);
bool        replaceFile(std::string tempPath, std::string finalPath);

bool loadStudents(SystemData& data);
void loadVehicles(SystemData& data);
bool loadParkingSpaces(SystemData& data);
void loadParkingAssignments(SystemData& data);
bool saveVehicles(const SystemData& data);
bool saveParkingSpaces(const SystemData& data);
bool saveParkingAssignments(const SystemData& data);

int  synchronizeAvailability(SystemData& data);
int  checkDataConsistency(const SystemData& data, bool showDetails);
bool loadAllData(SystemData& data);

// =====================================================================
// main.cpp
// =====================================================================
void runStudentSession(SystemData& data, int studentIndex);

#endif
