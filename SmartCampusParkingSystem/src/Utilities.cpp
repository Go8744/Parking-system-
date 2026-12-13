// =====================================================================
// الملف: Utilities.cpp  (Input Validation Module + أدوات عامة)
// الهدف: دوال صغيرة تستخدمها كل الوحدات الأخرى:
//   - معالجة النصوص (حذف المسافات، تحويل الأحرف الكبيرة، فحص الأرقام).
//   - قراءة المدخلات بأمان دون أن ينهار البرنامج عند إدخال خاطئ.
//   - التاريخ والوقت.
//   - تنسيق الطباعة في الشاشة النصية.
// =====================================================================

// يمنع تحذير Visual Studio من الدالة localtime (لا يؤثر على MinGW/g++).
#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include "Functions.h"

using namespace std;

// ---------------------------------------------------------------------
// trim: تحذف المسافات والفراغات من بداية النص ونهايته.
// المعامل: text = النص الأصلي.
// القيمة المرجعة: النص بعد التنظيف.
// لماذا؟ المستخدم قد يكتب " 224000001 " بمسافة زائدة، والملفات المحررة
// في Windows قد تحتوي على الرمز '\r' في نهاية السطر؛ isspace تعدّه فراغًا.
// ---------------------------------------------------------------------
string trim(string text)
{
    int start = 0;
    int end = (int)text.length() - 1;

    // نتقدم من اليسار ما دام الحرف فراغًا
    while (start <= end && isspace((unsigned char)text[start]))
        start++;

    // نتراجع من اليمين ما دام الحرف فراغًا
    while (end >= start && isspace((unsigned char)text[end]))
        end--;

    return text.substr(start, end - start + 1);
}

// ---------------------------------------------------------------------
// toUpperCase: تحول كل الأحرف الإنجليزية إلى أحرف كبيرة.
// نستخدمها لتوحيد أرقام اللوحات ومعرّفات المواقف قبل المقارنة،
// فيصبح "abc1234" و "ABC1234" نفس القيمة.
// ---------------------------------------------------------------------
string toUpperCase(string text)
{
    for (int i = 0; i < (int)text.length(); i++)
        text[i] = (char)toupper((unsigned char)text[i]);
    return text;
}

// ---------------------------------------------------------------------
// isAllDigits: ترجع true إذا كان النص غير فارغ ويتكون من أرقام فقط.
// تُستخدم للتحقق من الرقم الجامعي ومن أي رقم يكتبه المستخدم.
// ---------------------------------------------------------------------
bool isAllDigits(string text)
{
    if (text.empty())
        return false;

    for (int i = 0; i < (int)text.length(); i++)
    {
        if (!isdigit((unsigned char)text[i]))
            return false;   // وجدنا حرفًا ليس رقمًا
    }
    return true;
}

// ---------------------------------------------------------------------
// parseInteger: تحول نصًا إلى عدد صحيح بأمان.
// المعاملات: text = النص، value = (مرجع) يوضع فيه العدد الناتج.
// القيمة المرجعة: true إذا نجح التحويل، false إذا كان النص غير صالح.
// لماذا لا نستخدم cin >> number مباشرة؟ لأن إدخال حرف مثل "abc" يضع cin
// في حالة خطأ وقد يدخل البرنامج في حلقة لا نهائية. نقرأ السطر كنص ثم نتحقق.
// نحدد الطول بـ 9 خانات حتى لا يتجاوز العدد سعة النوع int.
// ---------------------------------------------------------------------
bool parseInteger(string text, int& value)
{
    text = trim(text);
    if (!isAllDigits(text) || text.length() > 9)
        return false;

    value = atoi(text.c_str());
    return true;
}

// ---------------------------------------------------------------------
// twoDigits: تكتب العدد بخانتين، مثل 3 -> "03".
// تُستخدم في معرف الموقف B01-F03-P07 وفي التاريخ والوقت.
// ---------------------------------------------------------------------
string twoDigits(int number)
{
    if (number < 10)
        return "0" + to_string(number);
    return to_string(number);
}

// ---------------------------------------------------------------------
// readLine: تعرض رسالة وتقرأ سطرًا كاملًا من المستخدم.
// إذا انتهى مصدر الإدخال (EOF)، مثل نهاية ملف اختبار أو إغلاق الشاشة،
// ننهي البرنامج بصورة منظمة؛ وهذا آمن لأننا نحفظ البيانات بعد كل عملية
// ناجحة، فلا توجد بيانات غير محفوظة.
// ---------------------------------------------------------------------
string readLine(string prompt)
{
    cout << prompt;
    string input;

    if (!getline(cin, input))
    {
        cout << "\n\n[!] Input stream closed. All saved data is kept."
             << "\n    System shutting down.\n";
        exit(0);
    }
    return trim(input);
}

// ---------------------------------------------------------------------
// readInteger: تقرأ عددًا صحيحًا ضمن مدى محدد، وتكرر السؤال حتى يكون صحيحًا.
// المعاملات: prompt = نص السؤال، minValue/maxValue = حدود المدى المسموح.
// القيمة المرجعة: عدد صحيح مضمون أنه داخل المدى.
// الحلقة while(true) لا تنتهي إلا بـ return عند إدخال قيمة صحيحة.
// ---------------------------------------------------------------------
int readInteger(string prompt, int minValue, int maxValue)
{
    while (true)
    {
        string input = readLine(prompt);
        int value = 0;

        if (!parseInteger(input, value))
        {
            printError("Please enter a whole number.");
            continue;   // نرجع لبداية الحلقة ونسأل مرة أخرى
        }
        if (value < minValue || value > maxValue)
        {
            printError("Please enter a number between " + to_string(minValue) +
                       " and " + to_string(maxValue) + ".");
            continue;
        }
        return value;
    }
}

// ---------------------------------------------------------------------
// readYesNo: سؤال نعم/لا. تقبل Y أو YES أو N أو NO بأي حالة أحرف.
// القيمة المرجعة: true = نعم، false = لا.
// ---------------------------------------------------------------------
bool readYesNo(string prompt)
{
    while (true)
    {
        string answer = toUpperCase(readLine(prompt));
        if (answer == "Y" || answer == "YES")
            return true;
        if (answer == "N" || answer == "NO")
            return false;
        printError("Please answer Y (yes) or N (no).");
    }
}

// ---------------------------------------------------------------------
// دوال التاريخ والوقت
// time(0) ترجع الوقت الحالي بالثواني، و localtime تحوله إلى أجزاء
// (يوم، شهر، سنة، ساعة، دقيقة) حسب توقيت الجهاز.
// ملاحظة: tm_mon يبدأ من 0 (يناير = 0) لذلك نضيف 1، و tm_year يُعدّ من 1900.
// ---------------------------------------------------------------------
// localtime ترجع مؤشرًا (tm*) إلى هيكل جاهز من المكتبة القياسية، لذلك نقرأ
// حقوله بالسهم -> بدل النقطة. هذا هو الموضع الوحيد الذي نتعامل فيه مع مؤشر،
// ولا نحتاج إلى حجز أو تحرير ذاكرة بأنفسنا.
// getCurrentDate: ترجع التاريخ بصيغة DD/MM/YYYY.
string getCurrentDate()
{
    time_t now = time(0);
    tm* local = localtime(&now);
    return twoDigits(local->tm_mday) + "/" + twoDigits(local->tm_mon + 1) + "/" +
           to_string(local->tm_year + 1900);
}

// getCurrentTime: ترجع الوقت بصيغة HH:MM (24 ساعة).
string getCurrentTime()
{
    time_t now = time(0);
    tm* local = localtime(&now);
    return twoDigits(local->tm_hour) + ":" + twoDigits(local->tm_min);
}

// getCurrentDateTime: تجمع التاريخ والوقت في نص واحد، ويُستخدم لوقت التأكيد والتحرير.
string getCurrentDateTime()
{
    return getCurrentDate() + " " + getCurrentTime();
}

// ---------------------------------------------------------------------
// دوال الطباعة: توحّد شكل الواجهة في كل الشاشات.
// ---------------------------------------------------------------------

// تطبع خطًا أفقيًا بطول LINE_WIDTH باستخدام الرمز المعطى مثل '=' أو '-'.
void printLine(char symbol)
{
    cout << string(LINE_WIDTH, symbol) << "\n";
}

// تطبع النص في منتصف الشاشة: نحسب عدد المسافات المطلوبة قبل النص.
void printCentered(string text)
{
    int padding = (LINE_WIDTH - (int)text.length()) / 2;
    if (padding < 0)
        padding = 0;
    cout << string(padding, ' ') << text << "\n";
}

// رأس ثابت يظهر فيه اسم الجامعة والنظام.
void printSystemHeader()
{
    cout << "\n";
    printLine('=');
    printCentered(UNIVERSITY_NAME);
    printCentered(SYSTEM_NAME);
    printLine('=');
}

// رأس الشاشة مع عنوان الخدمة الحالية.
void printTitle(string title)
{
    printSystemHeader();
    printCentered(title);
    printLine('-');
}

// تطبع سطرًا بصيغة "العنوان : القيمة" بمحاذاة ثابتة (setw) لتشكيل بطاقة مرتبة.
void printField(string label, string value)
{
    cout << "  " << left << setw(21) << label << ": " << value << "\n";
}

// رسائل موحدة: [OK] نجاح، [X] خطأ، [!] تحذير، [i] معلومة.
// توحيد البادئة يجعل الطالب يميز نوع الرسالة بسرعة.
void printSuccess(string message) { cout << "[OK] " << message << "\n"; }
void printError(string message)   { cout << "[X] "  << message << "\n"; }
void printWarning(string message) { cout << "[!] "  << message << "\n"; }
void printInfo(string message)    { cout << "[i] "  << message << "\n"; }

// ---------------------------------------------------------------------
// formatPercentage: تكتب النسبة بخانتين عشريتين، مثل 68.00 %
// نستخدم ostringstream لأننا نريد النتيجة كنص وليس طباعة مباشرة.
// ---------------------------------------------------------------------
string formatPercentage(double value)
{
    ostringstream output;
    output << fixed << setprecision(2) << value << " %";
    return output.str();
}
