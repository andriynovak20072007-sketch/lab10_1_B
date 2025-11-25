#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h> 
using namespace std;

enum Specialty 
{
    ComputerScience,      // Комп’ютерні науки
    Informatics,          // Інформатика
    MathEconomy,          // Математика та економіка
    PhysicsIT,            // Фізика та інформатика
    LaborTraining         // Трудове навчання
};

union ThirdMark 
{
    int programming;
    int numericMethods;
    int pedagogy;
};

struct Student 
{
    string surname;
    int course;
    Specialty spec;
    int physics;
    int math;
    ThirdMark third;
};

string SpecToString(Specialty s) 
{
    switch (s) 
    {
    case ComputerScience: return "КН";
    case Informatics: return "Інф";
    case MathEconomy: return "МЕ";
    case PhysicsIT: return "ФІ";
    case LaborTraining: return "Труд";
    }
    return "";
}

void InputStudents(Student* arr, int n) 
{
    for (int i = 0; i < n; i++) {
        cout << "\nСтудент #" << i + 1 << endl;
        int specInput;
        cout << "Введіть прізвище: ";
        cin >> arr[i].surname;
        cout << "Введіть курс: ";
        cin >> arr[i].course;
        cout << "Оберіть спеціальність:\n";
        cout << "0 - Комп’ютерні науки\n";
        cout << "1 - Інформатика\n";
        cout << "2 - Математика та економіка\n";
        cout << "3 - Фізика та інформатика\n";
        cout << "4 - Трудове навчання\n";
        cout << "Ваш вибір: ";
        cin >> specInput;
        arr[i].spec = (Specialty)specInput;
        cout << "Оцінка з фізики: ";
        cin >> arr[i].physics;
        cout << "Оцінка з математики: ";
        cin >> arr[i].math;
        switch (arr[i].spec) 
        {
        case ComputerScience:
            cout << "Оцінка з програмування: ";
            cin >> arr[i].third.programming;
            break;
        case Informatics:
            cout << "Оцінка з чисельних методів: ";
            cin >> arr[i].third.numericMethods;
            break;
        default:
            cout << "Оцінка з педагогіки: ";
            cin >> arr[i].third.pedagogy;
            break;
        }

        cout << "-------------------------------------\n";
    }
}

void PrintStudents(Student* arr, int n) 
{
    cout << "\n============================================================================================================\n";
    cout << "| " << setw(2) << "№" << " | "
        << setw(12) << "Прізвище" << " | "
        << setw(4) << "Курс" << " | "
        << setw(4) << "Спец" << " | "
        << setw(7) << "Фізика" << " | "
        << setw(11) << "Математика" << " | "
        << setw(14) << "Програмування" << " | "
        << setw(15) << "Чисельні методи" << " | "
        << setw(11) << "Педагогіка" << " |\n";
    cout << "============================================================================================================\n";

    for (int i = 0; i < n; i++) 
    {
        cout << "| " << setw(2) << i + 1 << " | "
            << setw(12) << arr[i].surname << " | "
            << setw(4) << arr[i].course << " | "
            << setw(4) << SpecToString(arr[i].spec) << " | "
            << setw(7) << arr[i].physics << " | "
            << setw(11) << arr[i].math;

        if (arr[i].spec == ComputerScience) {
            cout << " | " << setw(14) << arr[i].third.programming
                << " | " << setw(16) << "-"
                << " | " << setw(10) << "-" << " |\n";
        }
        else if (arr[i].spec == Informatics) {
            cout << " | " << setw(14) << "-"
                << " | " << setw(16) << arr[i].third.numericMethods
                << " | " << setw(10) << "-" << " |\n";
        }
        else {
            cout << " | " << setw(14) << "-"
                << " | " << setw(16) << "-"
                << " | " << setw(10) << arr[i].third.pedagogy << " |\n";
        }
    }
    cout << "============================================================================================================\n";
}

int CountLowAverage(Student* arr, int n)
{
    int count = 0;

    for (int i = 0; i < n; i++)
    {
        double avg;
        if (arr[i].spec == ComputerScience)
            avg = (arr[i].physics + arr[i].math + arr[i].third.programming) / 3.0;
        else if (arr[i].spec == Informatics)
            avg = (arr[i].physics + arr[i].math + arr[i].third.numericMethods) / 3.0;
        else
            avg = (arr[i].physics + arr[i].math + arr[i].third.pedagogy) / 3.0;
        if (avg < 4.0)
            count++;
    }
    return count;
}

string GetLowestAverageSubject(Student* arr, int n) 
{
    double sumPhysics = 0;
    double sumMath = 0;
    double sumThird = 0;
    int countPhysics = 0;
    int countMath = 0;
    int countThird = 0;
    for (int i = 0; i < n; i++) 
    {
        sumPhysics += arr[i].physics;
        sumMath += arr[i].math;
        countPhysics++;
        countMath++;
        if (arr[i].spec == ComputerScience) 
        {
            sumThird += arr[i].third.programming;
        }
        else if (arr[i].spec == Informatics) 
        {
            sumThird += arr[i].third.numericMethods;
        }
        else 
        {
            sumThird += arr[i].third.pedagogy;
        }
        countThird++;
    }
    double avgPhys = sumPhysics / countPhysics;
    double avgMath = sumMath / countMath;
    double avgThird = sumThird / countThird;
    double minAvg = avgPhys;
    string subject = "Фізика";
    if (avgMath < minAvg) {
        minAvg = avgMath;
        subject = "Математика";
    }
    if (avgThird < minAvg) {
        subject = "Третій предмет";
    }
    return subject;
}

int main() 
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    int n;
    cout << "Введіть кількість студентів: ";
    cin >> n;
    Student* group = new Student[n];
    InputStudents(group, n);
    PrintStudents(group, n);
    int lowCount = CountLowAverage(group, n);
    cout << "\nКількість студентів із середнім балом нижче 4: " << lowCount << endl;
    cout << "Предмет з найменшим середнім балом: "
        << GetLowestAverageSubject(group, n) << endl;
    delete[] group;
    return 0;
}