// =====================================================================
// الملف: StudentAccess.cpp  (Student Access Module)
// الهدف: شاشة الدخول، التحقق من الرقم الجامعي، التعرف على التصريح،
//        وعرض قائمة خدمات الطالب.
//
// تنبيه مهم للتوثيق: التحقق من وجود الرقم الجامعي في ملف محلي ليس نظام
// مصادقة آمنًا للاستخدام الحقيقي (لا توجد كلمة مرور ولا اتصال بأنظمة
// الجامعة). هو محاكاة تعليمية لآلية التحكم بالدخول عند بوابة المبنى.
// =====================================================================

#include <iostream>
#include <string>
#include "Functions.h"

using namespace std;

// ---------------------------------------------------------------------
// isValidStudentIDFormat: تتحقق من "صيغة" الرقم الجامعي فقط.
// الشرط: 9 أرقام بالضبط، بلا أحرف أو رموز أو مسافات.
// القيمة المرجعة: true إذا كانت الصيغة صحيحة.
// ملاحظة: الصيغة الصحيحة لا تعني أن الطالب مسجل؛ ذلك تفحصه findStudent.
// ---------------------------------------------------------------------
bool isValidStudentIDFormat(string studentID)
{
    return (int)studentID.length() == STUDENT_ID_LENGTH && isAllDigits(studentID);
}

// ---------------------------------------------------------------------
// findStudent: بحث خطي (Linear Search) عن رقم جامعي داخل مصفوفة الطلاب.
// المعاملات: students = مصفوفة الطلاب، studentCount = عدد الخانات المستخدمة،
//            studentID = الرقم المطلوب.
// القيمة المرجعة: رقم الخانة (index) إذا وُجد، أو -1 إذا لم يوجد.
// لماذا نرجع index وليس نسخة من الطالب؟ لأن index يسمح لنا لاحقًا بالوصول
// إلى السجل الأصلي داخل المصفوفة، و -1 قيمة واضحة تعني "غير موجود".
// ---------------------------------------------------------------------
int findStudent(const Student students[], int studentCount, string studentID)
{
    for (int i = 0; i < studentCount; i++)   // نمر على الخانات المستخدمة فقط
    {
        if (students[i].studentID == studentID)
            return i;
    }
    return -1;
}

// ---------------------------------------------------------------------
// hasAccessiblePermission: هل يملك هذا الطالب تصريح مواقف ذوي الإعاقة؟
// يُستمد التصريح من ملف الطلاب المعرّف مسبقًا فقط؛ الطالب لا يحدده بنفسه
// ولا توجد أي دالة في واجهة الطالب تسمح بتعديله.
// ---------------------------------------------------------------------
bool hasAccessiblePermission(const SystemData& data, string studentID)
{
    int index = findStudent(data.students, data.studentCount, studentID);
    if (index == -1)
        return false;   // الطالب غير المسجل لا يملك أي صلاحية
    return data.students[index].hasAccessiblePermit;
}

// ---------------------------------------------------------------------
// studentAccessScreen: شاشة الدخول عند بوابة المبنى.
// القيمة المرجعة:
//   >= 0               : رقم خانة الطالب المسجل (تم السماح بالدخول)
//   LOGIN_SHUTDOWN     : أدخل المستخدم 0 لإيقاف المحاكاة
//   LOGIN_MAINTENANCE  : أدخل المستخدم M لفتح وضع الصيانة
//   LOGIN_DENIED       : رقم غير مسجل أو محاولات بصيغة خاطئة كثيرة
//
// منطق الحلقة: نسمح بثلاث محاولات للإدخال "بصيغة خاطئة" (فارغ، أحرف، طول
// غير صحيح) لأن ذلك غالبًا خطأ كتابة. أما الرقم بصيغة صحيحة وغير المسجل
// فيُرفض فورًا وتبقى البوابة مغلقة، حسب تصور المشروع.
// ---------------------------------------------------------------------
int studentAccessScreen(const SystemData& data)
{
    printTitle("STUDENT ACCESS");
    cout << "  Simulation controls: [0] Shut down system   [M] Maintenance mode\n\n";

    for (int attempt = 1; attempt <= MAX_LOGIN_ATTEMPTS; attempt++)
    {
        string input = readLine("Enter your Student ID: ");

        // أوامر المحاكاة (ليست أرقامًا جامعية)
        if (input == "0")
            return LOGIN_SHUTDOWN;
        if (toUpperCase(input) == "M")
            return LOGIN_MAINTENANCE;

        // 1) التحقق من الصيغة
        if (input.empty())
        {
            printError("Student ID cannot be empty.");
            continue;
        }
        if (!isValidStudentIDFormat(input))
        {
            printError("Invalid Student ID. It must contain exactly " +
                       to_string(STUDENT_ID_LENGTH) + " digits.");
            continue;
        }

        // 2) البحث في قائمة الطلاب المسجلين مسبقًا
        int studentIndex = findStudent(data.students, data.studentCount, input);
        if (studentIndex == -1)
        {
            cout << "\n";
            printLine('-');
            printCentered("Student Not Registered.");
            printCentered("Access Denied.");
            printCentered("Gate Closed.");
            printLine('-');
            return LOGIN_DENIED;
        }

        // 3) تم التحقق: نعرض بيانات الجلسة والتصريح المكتشف تلقائيًا
        const Student& student = data.students[studentIndex];
        cout << "\n";
        printSuccess("Access Granted.");
        printField("Student ID", student.studentID);
        printField("Accessible Permit",
                   student.hasAccessiblePermit ? "Yes (detected automatically)"
                                               : "No (Standard parking only)");
        displayActiveAssignmentSummary(data, student.studentID);
        return studentIndex;
    }

    // انتهت المحاولات الثلاث كلها بصيغة خاطئة
    cout << "\n";
    printError("Too many invalid attempts.");
    printCentered("Access Denied.");
    printCentered("Gate Closed.");
    return LOGIN_DENIED;
}

// ---------------------------------------------------------------------
// displayStudentMenu: تعرض قائمة الخدمات للطالب الحالي.
// رتبنا الخيارات حسب دورة الوقوف: دخول (مع تأكيد إلزامي للموقف) -> العثور
// -> مغادرة، ثم سجلات المركبات وخدمات المعلومات.
// لا يوجد خيار منفصل لتأكيد الموقف: التأكيد جزء إلزامي من عملية الدخول.
// ---------------------------------------------------------------------
void displayStudentMenu(const SystemData& data, int studentIndex)
{
    const Student& student = data.students[studentIndex];

    printSystemHeader();
    cout << "  Student ID: " << student.studentID
         << "   |   Accessible Permit: " << (student.hasAccessiblePermit ? "Yes" : "No") << "\n";
    printLine('-');
    cout << "  PARKING\n";
    cout << "   1. Enter Parking Building\n";
    cout << "   2. Find My Vehicle\n";
    cout << "   3. Exit Parking Building\n";
    cout << "  VEHICLES\n";
    cout << "   4. Vehicle Records\n";
    cout << "  INFORMATION\n";
    cout << "   5. View Available Floors\n";
    cout << "   6. View Parking Map\n";
    cout << "   7. Search Parking Space\n";
    cout << "   8. View Parking Statistics\n";
    cout << "\n   0. Logout\n";
    printLine('-');
}
