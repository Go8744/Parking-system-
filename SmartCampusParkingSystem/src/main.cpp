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
// الخيار 0 (Logout) ينهي الجلسة فقط ولا يحرر أي موقف؛ التخصيص يبقى
// محفوظًا في الملف ويستطيع الطالب الرجوع إليه لاحقًا.
// ---------------------------------------------------------------------
void runStudentSession(SystemData& data, int studentIndex)
{
    bool loggedIn = true;

    while (loggedIn)
    {
        displayStudentMenu(data, studentIndex);
        int choice = readInteger("Enter your choice: ", 0, 9);

        switch (choice)
        {
            case 1: enterParkingBuilding(data, studentIndex); break;
            case 2: confirmParkingLocation(data, studentIndex); break;
            case 3: findMyVehicle(data, studentIndex); break;
            case 4: exitParkingBuilding(data, studentIndex); break;
            case 5: manageVehiclesMenu(data, data.students[studentIndex].studentID); break;
            case 6: viewAvailableFloors(data, studentIndex); break;
            case 7: displayParkingMap(data, studentIndex); break;
            case 8: searchParkingSpace(data, studentIndex); break;
            case 9: displayParkingStatistics(data, studentIndex); break;
            case 0:
                printSuccess("Logged out. Logout ends this session only;");
                printInfo("any active parking assignment is kept.");
                loggedIn = false;
                break;
        }
    }
}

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
