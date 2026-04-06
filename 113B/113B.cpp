#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <cstring>
#include <cmath>
#include <Windows.h>

using namespace std;

enum Kurs { I = 1, II, III, IV, V, VI };
enum Spec { ME, MF, FI, In, KN };

struct Student
{
    char prizv[51];
    int kurs;
    int spec;
    int fiz_otsin;
    int mat_otsin;
    union
    {
        int prog_otsin;
        int chm_otsin;
        int ped_otsin;
    };
};

int ReadIntInRange(const string& prompt, int minValue, int maxValue);
double ReadDouble(const string& prompt);
void ReadCString(const string& prompt, char s[], int size);

int GetThirdMark(const Student& s);
double AverageMark(const Student& s);
const char* SpecStr(int s);
const char* KursStr(int k);

int GetStudentCount(const string& fname);
bool ReadStudent(const string& fname, int pos, Student& s);
bool WriteStudent(const string& fname, int pos, const Student& s);

bool ComesBefore(const Student& a, const Student& b);
bool EqualKey(const Student& s, const char prizv[], int spec, double avg);

void CreateFile(const string& fname, int N);
void PrintThirdMarkColumns(const Student& s);
void PrintFile(const string& fname);
void SortFile(const string& fname);
int* IndexSort(const string& fname, int N);
void PrintByIndex(const string& fname, int* I, int N);
int BinSearchSortedFile(const string& fname, const char prizv[], int spec, double avg);
void PrintOneStudent(const Student& s);

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    string dataFileName;
    cout << "Введіть ім'я бінарного файлу даних: ";
    getline(cin, dataFileName);

    int menuItem;
    do
    {
        cout << "\nМеню програми:\n";
        cout << " [1] - створити файл даних\n";
        cout << " [2] - вивести файл даних\n";
        cout << " [3] - фізично впорядкувати файл даних\n";
        cout << " [4] - індексне впорядкування та вивід\n";
        cout << " [5] - бінарний пошук у впорядкованому файлі\n";
        cout << " [0] - вихід\n\n";

        menuItem = ReadIntInRange("Введіть пункт меню: ", 0, 5);
        cout << endl;

        switch (menuItem)
        {
        case 1:
        {
            int N = ReadIntInRange("Введіть кількість студентів: ", 1, 1000);
            CreateFile(dataFileName, N);
            break;
        }

        case 2:
            PrintFile(dataFileName);
            break;

        case 3:
            SortFile(dataFileName);
            break;

        case 4:
        {
            int N = GetStudentCount(dataFileName);
            if (N == 0)
            {
                cout << "Файл порожній або не відкрито.\n";
                break;
            }

            int* I = IndexSort(dataFileName, N);
            PrintByIndex(dataFileName, I, N);
            delete[] I;
            break;
        }

        case 5:
        {
            char prizv[51];
            int spec;
            double avg;

            ReadCString("Введіть прізвище: ", prizv, 51);
            spec = ReadIntInRange("Введіть спеціальність (0 - ME, 1 - MF, 2 - FI, 3 - In, 4 - KN): ", 0, 4);
            avg = ReadDouble("Введіть середній бал: ");

            int pos = BinSearchSortedFile(dataFileName, prizv, spec, avg);
            if (pos == -1)
                cout << "Студента не знайдено.\n";
            else
            {
                Student s;
                ReadStudent(dataFileName, pos, s);
                cout << "Студента знайдено у записі № " << pos + 1 << endl;
                PrintOneStudent(s);
            }
            break;
        }
        }
    } while (menuItem != 0);

    return 0;
}

int ReadIntInRange(const string& prompt, int minValue, int maxValue)
{
    int value;
    do
    {
        cout << prompt;
        cin >> value;
        if (!cin.fail() && value >= minValue && value <= maxValue)
        {
            cin.ignore(10000, '\n');
            return value;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка вводу.\n";
    } while (true);
}

double ReadDouble(const string& prompt)
{
    double value;
    do
    {
        cout << prompt;
        cin >> value;
        if (!cin.fail())
        {
            cin.ignore(10000, '\n');
            return value;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка вводу.\n";
    } while (true);
}

void ReadCString(const string& prompt, char s[], int size)
{
    string temp;
    do
    {
        cout << prompt;
        getline(cin, temp);
        if (!temp.empty() && temp.length() < (size_t)size)
        {
            strcpy_s(s, size, temp.c_str());
            return;
        }
        cout << "Помилка вводу.\n";
    } while (true);
}

int GetThirdMark(const Student& s)
{
    switch (s.spec)
    {
    case KN: return s.prog_otsin;
    case In: return s.chm_otsin;
    case ME:
    case MF:
    case FI:
        return s.ped_otsin;
    default:
        return 0;
    }
}

double AverageMark(const Student& s)
{
    return (s.fiz_otsin + s.mat_otsin + GetThirdMark(s)) / 3.0;
}

const char* SpecStr(int s)
{
    switch (s)
    {
    case ME: return "ME";
    case MF: return "MF";
    case FI: return "FI";
    case In: return "In";
    case KN: return "KN";
    default: return "?";
    }
}

const char* KursStr(int k)
{
    switch (k)
    {
    case I: return "I";
    case II: return "II";
    case III: return "III";
    case IV: return "IV";
    case V: return "V";
    case VI: return "VI";
    default: return "?";
    }
}

int GetStudentCount(const string& fname)
{
    ifstream f(fname, ios::binary);
    if (!f) return 0;
    f.seekg(0, ios::end);
    return (int)(f.tellg() / sizeof(Student));
}

bool ReadStudent(const string& fname, int pos, Student& s)
{
    ifstream f(fname, ios::binary);
    if (!f) return false;
    f.seekg(pos * sizeof(Student), ios::beg);
    f.read((char*)&s, sizeof(Student));
    return !f.fail();
}

bool WriteStudent(const string& fname, int pos, const Student& s)
{
    fstream f(fname, ios::in | ios::out | ios::binary);
    if (!f) return false;
    f.seekp(pos * sizeof(Student), ios::beg);
    f.write((char*)&s, sizeof(Student));
    return !f.fail();
}

bool ComesBefore(const Student& a, const Student& b)
{
    double avgA = AverageMark(a);
    double avgB = AverageMark(b);

    if (avgA != avgB) return avgA < avgB;
    if (a.spec != b.spec) return a.spec < b.spec;
    return strcmp(a.prizv, b.prizv) < 0;
}

bool EqualKey(const Student& s, const char prizv[], int spec, double avg)
{
    return strcmp(s.prizv, prizv) == 0 &&
        s.spec == spec &&
        fabs(AverageMark(s) - avg) < 0.001;
}

void CreateFile(const string& fname, int N)
{
    ofstream f(fname, ios::binary);
    if (!f)
    {
        cout << "Не вдалося створити файл.\n";
        return;
    }

    Student s;
    for (int i = 0; i < N; i++)
    {
        cout << "Студент № " << i + 1 << ":\n";
        ReadCString("  прізвище: ", s.prizv, 51);
        s.kurs = ReadIntInRange("  курс (1 - I, 2 - II, 3 - III, 4 - IV, 5 - V, 6 - VI): ", 1, 6);
        s.spec = ReadIntInRange("  спеціальність (0 - ME, 1 - MF, 2 - FI, 3 - In, 4 - KN): ", 0, 4);
        s.fiz_otsin = ReadIntInRange("  оцінка з фізики (1..5): ", 1, 5);
        s.mat_otsin = ReadIntInRange("  оцінка з математики (1..5): ", 1, 5);

        switch (s.spec)
        {
        case KN:
            s.prog_otsin = ReadIntInRange("  оцінка з програмування (1..5): ", 1, 5);
            break;
        case In:
            s.prog_otsin = ReadIntInRange("  оцінка з чисельних методів (1..5): ", 1, 5);
            break;
        case ME:
        case MF:
        case FI:
            s.prog_otsin = ReadIntInRange("  оцінка з педагогіки (1..5): ", 1, 5);
            break;
        }

        f.write((char*)&s, sizeof(Student));
        cout << endl;
    }

    cout << "Файл даних створено.\n";
}

void PrintThirdMarkColumns(const Student& s)
{
    switch (s.spec)
    {
    case KN:
        cout << "| " << setw(13) << right << s.prog_otsin
            << "| " << setw(16) << right << ""
            << "| " << setw(10) << right << "";
        break;
    case In:
        cout << "| " << setw(13) << right << ""
            << "| " << setw(16) << right << s.prog_otsin
            << "| " << setw(10) << right << "";
        break;
    case ME:
    case MF:
    case FI:
        cout << "| " << setw(13) << right << ""
            << "| " << setw(16) << right << ""
            << "| " << setw(10) << right << s.prog_otsin;
        break;
    }
}

void PrintFile(const string& fname)
{
    ifstream f(fname, ios::binary);
    if (!f)
    {
        cout << "Файл не відкрито.\n";
        return;
    }

    Student s;
    int i = 0;

    cout << "============================================================================================================================\n";
    cout << "| № |    Прізвище    | Курс | Спец. | Фізика | Математика | Програмування | Чисельні методи | Педагогіка |\n";
    cout << "----------------------------------------------------------------------------------------------------------------------------\n";

    while (f.read((char*)&s, sizeof(Student)))
    {
        cout << "| " << setw(1) << right << ++i << " ";
        cout << "| " << setw(14) << left << s.prizv;
        cout << "| " << setw(5) << left << KursStr(s.kurs);
        cout << "| " << setw(6) << left << SpecStr(s.spec);
        cout << "| " << setw(7) << right << s.fiz_otsin;
        cout << "| " << setw(11) << right << s.mat_otsin;
        PrintThirdMarkColumns(s);
        cout << " |\n";
    }

    cout << "============================================================================================================================\n";
}

void SortFile(const string& fname)
{
    int N = GetStudentCount(fname);
    if (N <= 1)
    {
        cout << "Недостатньо записів для впорядкування.\n";
        return;
    }

    for (int i = 0; i < N - 1; i++)
    {
        for (int j = 0; j < N - i - 1; j++)
        {
            Student a, b;
            ReadStudent(fname, j, a);
            ReadStudent(fname, j + 1, b);

            if (!ComesBefore(a, b))
            {
                WriteStudent(fname, j, b);
                WriteStudent(fname, j + 1, a);
            }
        }
    }

    cout << "Файл фізично впорядковано.\n";
}

int* IndexSort(const string& fname, int N)
{
    int* I = new int[N];
    for (int i = 0; i < N; i++)
        I[i] = i;

    for (int i = 1; i < N; i++)
    {
        int value = I[i];
        int j = i - 1;

        while (j >= 0)
        {
            Student a, b;
            ReadStudent(fname, I[j], a);
            ReadStudent(fname, value, b);

            if (ComesBefore(a, b))
                break;

            I[j + 1] = I[j];
            j--;
        }
        I[j + 1] = value;
    }

    return I;
}

void PrintByIndex(const string& fname, int* I, int N)
{
    cout << "============================================= ІНДЕКСНО ВПОРЯДКОВАНІ ДАНІ =============================================\n";
    cout << "| № |    Прізвище    | Курс | Спец. | Фізика | Математика | Програмування | Чисельні методи | Педагогіка |\n";
    cout << "----------------------------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < N; i++)
    {
        Student s;
        ReadStudent(fname, I[i], s);

        cout << "| " << setw(1) << right << i + 1 << " ";
        cout << "| " << setw(14) << left << s.prizv;
        cout << "| " << setw(5) << left << KursStr(s.kurs);
        cout << "| " << setw(6) << left << SpecStr(s.spec);
        cout << "| " << setw(7) << right << s.fiz_otsin;
        cout << "| " << setw(11) << right << s.mat_otsin;
        PrintThirdMarkColumns(s);
        cout << " |\n";
    }

    cout << "======================================================================================================================\n";
}

int BinSearchSortedFile(const string& fname, const char prizv[], int spec, double avg)
{
    int L = 0, R = GetStudentCount(fname) - 1;

    while (L <= R)
    {
        int m = (L + R) / 2;
        Student s;
        ReadStudent(fname, m, s);

        if (EqualKey(s, prizv, spec, avg))
            return m;

        double avgM = AverageMark(s);

        if (avgM < avg) L = m + 1;
        else if (avgM > avg) R = m - 1;
        else if (s.spec < spec) L = m + 1;
        else if (s.spec > spec) R = m - 1;
        else if (strcmp(s.prizv, prizv) < 0) L = m + 1;
        else R = m - 1;
    }

    return -1;
}

void PrintOneStudent(const Student& s)
{
    cout << "Прізвище: " << s.prizv << endl;
    cout << "Курс: " << KursStr(s.kurs) << endl;
    cout << "Спеціальність: " << SpecStr(s.spec) << endl;
    cout << "Фізика: " << s.fiz_otsin << endl;
    cout << "Математика: " << s.mat_otsin << endl;

    switch (s.spec)
    {
    case KN:
        cout << "Програмування: " << s.prog_otsin << endl;
        break;
    case In:
        cout << "Чисельні методи: " << s.chm_otsin << endl;
        break;
    case ME:
    case MF:
    case FI:
        cout << "Педагогіка: " << s.ped_otsin << endl;
        break;
    }

    cout << "Середній бал: " << fixed << setprecision(2) << AverageMark(s) << endl;
}