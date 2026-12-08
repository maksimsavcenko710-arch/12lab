// Лабораторна робота № 12.2. Послідовний пошук у бінарному файлі
// Рівень В), варіант 23
// 1. Вивести прізвища студентів, які вчаться без трійок («відмінно» і «добре»).
// 2. Обчислити кількість студентів, які отримали з фізики оцінку «5».

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

enum Speciality
{
    COMPUTER_SCIENCE,    // Комп'ютерні науки
    INFORMATICS,         // Інформатика
    MATH_ECONOMICS,      // Математика та економіка
    PHYSICS_INFORMATICS, // Фізика та інформатика
    LABOR_TRAINING       // Трудове навчання
};

// третя оцінка залежить від спеціальності
union ThirdGrade
{
    int programming;      // Комп'ютерні науки
    int numericalMethods; // Інформатика
    int pedagogy;         // решта спеціальностей
};

struct Student
{
    char surname[32];
    int course;
    Speciality speciality;
    int physics;
    int math;
    ThirdGrade third;
};

// ---------- допоміжні функції ----------

const char* specialityName(Speciality s)
{
    switch (s)
    {
    case COMPUTER_SCIENCE:    return "Комп'ютерні науки";
    case INFORMATICS:         return "Інформатика";
    case MATH_ECONOMICS:      return "Математика та економіка";
    case PHYSICS_INFORMATICS: return "Фізика та інформатика";
    default:                  return "Трудове навчання";
    }
}

// повертає третю оцінку студента (залежно від спеціальності)
int getThirdGrade(const Student& s)
{
    switch (s.speciality)
    {
    case COMPUTER_SCIENCE: return s.third.programming;
    case INFORMATICS:      return s.third.numericalMethods;
    default:               return s.third.pedagogy;
    }
}

// записує третю оцінку у відповідне поле об'єднання
void setThirdGrade(Student& s, int grade)
{
    switch (s.speciality)
    {
    case COMPUTER_SCIENCE: s.third.programming = grade;      break;
    case INFORMATICS:      s.third.numericalMethods = grade; break;
    default:               s.third.pedagogy = grade;         break;
    }
}

// перевіряє, що студент не має трійок (і двійок) з жодного предмету
bool hasNoThrees(const Student& s)
{
    return s.physics >= 4 && s.math >= 4 && getThirdGrade(s) >= 4;
}

// ---------- введення ----------

// вводить ціле число з перевіркою діапазону
int inputInt(const string& prompt, int min, int max)
{
    int x;
    do
    {
        cout << prompt;
        cin >> x;
    } while (x < min || x > max);
    return x;
}

// вводить дані одного студента
Student inputStudent()
{
    Student s;
    string surname;

    cout << "Прізвище: ";
    cin >> surname;
    size_t n = surname.copy(s.surname, sizeof(s.surname) - 1);
    s.surname[n] = '\0';

    s.course = inputInt("Курс (1-6): ", 1, 6);

    cout << "Спеціальність:" << endl
         << "  0 - " << specialityName(COMPUTER_SCIENCE) << endl
         << "  1 - " << specialityName(INFORMATICS) << endl
         << "  2 - " << specialityName(MATH_ECONOMICS) << endl
         << "  3 - " << specialityName(PHYSICS_INFORMATICS) << endl
         << "  4 - " << specialityName(LABOR_TRAINING) << endl;
    s.speciality = static_cast<Speciality>(inputInt("Ваш вибір: ", 0, 4));

    s.physics = inputInt("Оцінка з фізики (2-5): ", 2, 5);
    s.math = inputInt("Оцінка з математики (2-5): ", 2, 5);

    switch (s.speciality)
    {
    case COMPUTER_SCIENCE:
        setThirdGrade(s, inputInt("Оцінка з програмування (2-5): ", 2, 5));
        break;
    case INFORMATICS:
        setThirdGrade(s, inputInt("Оцінка з чисельних методів (2-5): ", 2, 5));
        break;
    default:
        setThirdGrade(s, inputInt("Оцінка з педагогіки (2-5): ", 2, 5));
        break;
    }
    return s;
}

// ---------- робота з файлом ----------

// формує файл структур
bool createStudentFile(const string& fileName, int count)
{
    ofstream f(fileName, ios::binary);
    if (!f)
        return false;
    for (int i = 1; i <= count; i++)
    {
        cout << endl << "Студент № " << i << endl;
        Student s = inputStudent();
        f.write(reinterpret_cast<const char*>(&s), sizeof(Student));
    }
    return true;
}

// виводить рядок-роздільник таблиці
void printLine()
{
    cout << string(4 + 16 + 6 + 25 + 8 + 11 + 14 + 16 + 11 + 10, '-') << endl;
}

// виводить файл у вигляді таблиці
bool printStudentTable(const string& fileName)
{
    ifstream f(fileName, ios::binary);
    if (!f)
        return false;

    cout << endl << "Список студентів групи" << endl;
    printLine();
    cout << "|" << setw(3) << left << "№"
         << "|" << setw(15) << left << "Прізвище"
         << "|" << setw(5) << left << "Курс"
         << "|" << setw(24) << left << "Спеціальність"
         << "|" << setw(7) << left << "Фізика"
         << "|" << setw(10) << left << "Математика"
         << "|" << setw(13) << left << "Програмування"
         << "|" << setw(15) << left << "Чисельні методи"
         << "|" << setw(10) << left << "Педагогіка"
         << "|" << endl;
    printLine();

    Student s;
    int i = 0;
    while (f.read(reinterpret_cast<char*>(&s), sizeof(Student)))
    {
        i++;
        cout << "|" << setw(3) << left << i
             << "|" << setw(15) << left << s.surname
             << "|" << setw(5) << left << s.course
             << "|" << setw(24) << left << specialityName(s.speciality)
             << "|" << setw(7) << left << s.physics
             << "|" << setw(10) << left << s.math;

        // заповнена лише одна з трьох клітинок
        for (int k = 0; k < 3; k++)
        {
            int widths[3] = { 13, 15, 10 };
            bool filled = (k == 0 && s.speciality == COMPUTER_SCIENCE) ||
                          (k == 1 && s.speciality == INFORMATICS) ||
                          (k == 2 && s.speciality != COMPUTER_SCIENCE && s.speciality != INFORMATICS);
            cout << "|" << setw(widths[k]) << left;
            if (filled)
                cout << getThirdGrade(s);
            else
                cout << "";
        }
        cout << "|" << endl;
    }
    printLine();
    return true;
}

// 1) виводить прізвища студентів, які вчаться без трійок
bool printSurnamesWithoutThrees(const string& fileName)
{
    ifstream f(fileName, ios::binary);
    if (!f)
        return false;

    Student s;
    bool found = false;
    while (f.read(reinterpret_cast<char*>(&s), sizeof(Student)))
        if (hasNoThrees(s))
        {
            cout << s.surname << endl;
            found = true;
        }
    if (!found)
        cout << "Таких студентів немає" << endl;
    return true;
}

// 2) обчислює кількість студентів з оцінкою «5» з фізики
int countPhysicsFive(const string& fileName)
{
    ifstream f(fileName, ios::binary);
    if (!f)
        return -1;

    Student s;
    int count = 0;
    while (f.read(reinterpret_cast<char*>(&s), sizeof(Student)))
        if (s.physics == 5)
            count++;
    return count;
}

int main()
{
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
    string fileName;
    cout << "Ім'я файлу: ";
    cin >> fileName;

    int n = inputInt("Кількість студентів: ", 1, 1000);
    if (!createStudentFile(fileName, n))
    {
        cout << "Помилка: не вдалося створити файл" << endl;
        return 1;
    }

    printStudentTable(fileName);

    cout << endl << "Студенти, які вчаться без трійок:" << endl;
    printSurnamesWithoutThrees(fileName);

    int k = countPhysicsFive(fileName);
    cout << endl << "Кількість студентів з оцінкою 5 з фізики: " << k << endl;
    return 0;
}
