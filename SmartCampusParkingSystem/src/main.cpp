// =====================================================================
// Smart Campus Parking System — Project 15 — CS-210 Programming Methodologies
// King Faisal University — College of Computer Science and Information Technology
// ---------------------------------------------------------------------
// الملف: main.cpp
// الهدف: نقطة بداية البرنامج. يحمّل البيانات، ثم يكرر:
//   شاشة دخول الطالب  ->  قائمة خدمات الطالب  ->  Logout  ->  الطالب التالي
// حتى يُطلب إيقاف النظام أو يُرفض رقم غير مسجل.
//
// طريقة التشغيل:
//   SmartParking            يستخدم مجلد البيانات الافتراضي data
//   SmartParking <folder>   يستخدم مجلدًا آخر (تستعمله الاختبارات)
//
// ملاحظة النزاهة الأكاديمية: هذا نموذج مرجعي تعليمي أُعِدّ بمساعدة أداة
// ذكاء اصطناعي (Claude). لا يُسلَّم بوصفه عمل الطلاب، ويجب الإفصاح عن
// استخدام أدوات AI وتوثيق المساهمات الحقيقية لكل عضو في المجموعة.
// =====================================================================

#include <iostream>
#include <string>
#include "Functions.h"

using namespace std;

// ---------------------------------------------------------------------
// runStudentSession: جلسة الطالب بعد نجاح التحقق.
// حلقة while تعرض القائمة، و switch ينفذ الخدمة المختارة.
//
// قبل عرض القائمة في كل دورة نستدعي resumePendingEntry: إذا كان لدى الطالب
// دخول لم يُستكمل (Pending) بسبب إغلاق البرنامج، يُلزم بتأكيد رقم موقفه أو
// إلغاء الدخول أولًا. بذلك لا تظهر القائمة أبدًا وهناك Pending معلّق.
//
// الخيار 0 (Logout) ينهي الجلسة فقط ولا يحرر أي موقف؛ التخصيص Parked يبقى
// محفوظًا في الملف ويستطيع الطالب الرجوع إليه لاحقًا (Find My Vehicle).
// ---------------------------------------------------------------------
void runStudentSession(SystemData& data, int studentIndex)
{
    bool loggedIn = true;

    while (loggedIn)
    {
        resumePendingEntry(data, studentIndex);

        displayStudentMenu(data, studentIndex);
        int choice = readInteger("Enter your choice: ", 0, 8);

        switch (choice)
        {
            case 1: enterParkingBuilding(data, studentIndex); break;
            case 2: findMyVehicle(data, studentIndex); break;
            case 3: exitParkingBuilding(data, studentIndex); break;
            case 4: vehicleRecordsMenu(data, data.students[studentIndex].studentID); break;
            case 5: viewAvailableFloors(data, studentIndex); break;
            case 6: displayParkingMap(data, studentIndex); break;
            case 7: searchParkingSpace(data, studentIndex); break;
            case 8: displayParkingStatistics(data, studentIndex); break;
            case 0:
                printSuccess("Logged out. Logout ends this session only;");
                printInfo("any active parking assignment is kept.");
                loggedIn = false;
                break;
        }
    }
}

// main: نقطة بداية البرنامج.
// argc و argv: عدد ووسائط سطر الأوامر. إذا كُتب اسم مجلد بعد اسم البرنامج
// (مثل SmartParking.exe tests\fixtures\base) نقرأ البيانات منه بدل مجلد data،
// وهذا ما تستخدمه الاختبارات حتى لا تتغير بيانات التشغيل الأصلية.
int main(int argc, char* argv[])
{
    // static: المصفوفات كبيرة (آلاف السجلات)، فنضعها في الذاكرة الثابتة بدل
    // الـ Stack الذي قد يكون صغيرًا (حوالي 1 MB في Windows) فينهار البرنامج.
    static SystemData data;

    data.dataFolder = DEFAULT_DATA_FOLDER;
    if (argc > 1)
        data.dataFolder = argv[1];

    if (!loadAllData(data))
    {
        printCentered("System cannot start. Gate Closed.");
        return 1;
    }

    bool running = true;
    while (running)
    {
        int result = studentAccessScreen(data);

        if (result >= 0)
            runStudentSession(data, result);      // طالب مسجل
        else if (result == LOGIN_MAINTENANCE)
            runMaintenanceMode(data);             // أداة الصيانة
        else
            running = false;                      // إيقاف أو رفض دخول
    }

    cout << "\n";
    printLine('=');
    printCentered("System shut down. All changes were already saved.");
    printLine('=');
    return 0;
}
