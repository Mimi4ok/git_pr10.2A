// gitpr10.2A.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
using namespace std;

enum Specialty { CS, INF, MATH_ECON, PHYS_INF, LABOR };

struct Student
{
    string lastName;
    int course;
    Specialty spec;
    int physics;
    int math;
    int informatics;
};

string SpecialtyToString(Specialty s)
{
    switch (s)
    {
    case CS: return "Computer Science";
    case INF: return "Informatics";
    case MATH_ECON: return "Mathematics & Economy";
    case PHYS_INF: return "Physics & Informatics";
    case LABOR: return "Labor Education";
    }
    return "";
}

void EnterStudents(Student* students, int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << "\nEnter data for student #" << i + 1 << ":\n";
        cout << "Last name: "; cin >> students[i].lastName;
        do { cout << "Course (1-6): "; cin >> students[i].course; } while (students[i].course < 1 || students[i].course > 6);
        int sp; do { cout << "Specialty (0-CS,1-INF,2-MATH_ECON,3-PHYS_INF,4-LABOR): "; cin >> sp; } while (sp < 0 || sp > 4);
        students[i].spec = (Specialty)sp;
        do { cout << "Physics grade (0-5): "; cin >> students[i].physics; } while (students[i].physics < 0 || students[i].physics > 5);
        do { cout << "Math grade (0-5): "; cin >> students[i].math; } while (students[i].math < 0 || students[i].math > 5);
        do { cout << "Informatics grade (0-5): "; cin >> students[i].informatics; } while (students[i].informatics < 0 || students[i].informatics > 5);
    }
}

void DisplayTable(Student* students, int n)
{
    const int wNo = 5, wLast = 15, wCourse = 8, wSpec = 22, wPhys = 8, wMath = 8, wInf = 12;
    int tableWidth = wNo + wLast + wCourse + wSpec + wPhys + wMath + wInf + 16;
    cout << string(tableWidth, '-') << endl;
    cout << setw((tableWidth - 18) / 2) << "" << "Student Records" << setw((tableWidth - 18) / 2) << "" << endl;
    cout << string(tableWidth, '-') << endl;
    cout << "| " << setw(wNo) << left << "No"
        << "| " << setw(wLast) << left << "Last Name"
        << "| " << setw(wCourse) << left << "Course"
        << "| " << setw(wSpec) << left << "Specialty"
        << "| " << setw(wPhys) << left << "Physics"
        << "| " << setw(wMath) << left << "Math"
        << "| " << setw(wInf) << left << "Informatics"
        << " |" << endl;
    cout << string(tableWidth, '-') << endl;
    for (int i = 0; i < n; i++)
    {
        cout << "| " << setw(wNo) << left << i + 1
            << "| " << setw(wLast) << left << students[i].lastName
            << "| " << setw(wCourse) << left << students[i].course
            << "| " << setw(wSpec) << left << SpecialtyToString(students[i].spec)
            << "| " << setw(wPhys) << left << students[i].physics
            << "| " << setw(wMath) << left << students[i].math
            << "| " << setw(wInf) << left << students[i].informatics
            << " |" << endl;
    }
    cout << string(tableWidth, '-') << endl;
}

void SortStudents(Student* students, int n)
{
    sort(students, students + n, [](const Student& a, const Student& b)
        {
            if (a.spec != b.spec) return a.spec < b.spec;
            if (a.course != b.course) return a.course < b.course;
            return a.lastName < b.lastName;
        });
}

void CreateIndexArray(Student* students, int* indexArr, int n)
{
    for (int i = 0; i < n; i++) indexArr[i] = i;
    sort(indexArr, indexArr + n, [students](int a, int b)
        {
            if (students[a].spec != students[b].spec) return students[a].spec < students[b].spec;
            if (students[a].course != students[b].course) return students[a].course < students[b].course;
            return students[a].lastName < students[b].lastName;
        });
}

void DisplayTableByIndex(Student* students, int* indexArr, int n)
{
    const int wNo = 5, wLast = 15, wCourse = 8, wSpec = 22, wPhys = 8, wMath = 8, wInf = 12;
    int tableWidth = wNo + wLast + wCourse + wSpec + wPhys + wMath + wInf + 16;
    cout << string(tableWidth, '-') << endl;
    cout << setw((tableWidth - 25) / 2) << "" << "Student Table (Index Array)" << setw((tableWidth - 25) / 2) << "" << endl;
    cout << string(tableWidth, '-') << endl;
    cout << "| " << setw(wNo) << left << "No"
        << "| " << setw(wLast) << left << "Last Name"
        << "| " << setw(wCourse) << left << "Course"
        << "| " << setw(wSpec) << left << "Specialty"
        << "| " << setw(wPhys) << left << "Physics"
        << "| " << setw(wMath) << left << "Math"
        << "| " << setw(wInf) << left << "Informatics"
        << " |" << endl;
    cout << string(tableWidth, '-') << endl;
    for (int i = 0; i < n; i++)
    {
        int idx = indexArr[i];
        cout << "| " << setw(wNo) << left << i + 1
            << "| " << setw(wLast) << left << students[idx].lastName
            << "| " << setw(wCourse) << left << students[idx].course
            << "| " << setw(wSpec) << left << SpecialtyToString(students[idx].spec)
            << "| " << setw(wPhys) << left << students[idx].physics
            << "| " << setw(wMath) << left << students[idx].math
            << "| " << setw(wInf) << left << students[idx].informatics
            << " |" << endl;
    }
    cout << string(tableWidth, '-') << endl;
}

int BinarySearch(Student* students, int n, string lastName, Specialty spec, int course)
{
    int left = 0, right = n - 1;
    while (left <= right)
    {
        int mid = (left + right) / 2;
        if (students[mid].spec < spec || (students[mid].spec == spec && students[mid].course < course) ||
            (students[mid].spec == spec && students[mid].course == course && students[mid].lastName < lastName)) left = mid + 1;
        else if (students[mid].spec > spec || (students[mid].spec == spec && students[mid].course > course) ||
            (students[mid].spec == spec && students[mid].course == course && students[mid].lastName > lastName)) right = mid - 1;
        else return mid;
    }
    return -1;
}

int main()
{
    int n;
    cout << "Enter number of students: "; cin >> n;
    if (n <= 0) return 0;

    Student* students = new Student[n];
    EnterStudents(students, n);

    int* indexArr = new int[n];

    int choice;
    do {
        cout << "\n--- Menu ---\n";
        cout << "1. Display student table\n";
        cout << "2. Physically sort students\n";
        cout << "3. Create and display index array\n";
        cout << "4. Binary search student\n";
        cout << "0. Exit\n";
        cout << "Select option: "; cin >> choice;

        switch (choice)
        {
        case 1: DisplayTable(students, n); break;
        case 2: SortStudents(students, n); cout << "Students sorted.\n"; break;
        case 3: CreateIndexArray(students, indexArr, n); DisplayTableByIndex(students, indexArr, n); break;
        case 4:
        {
            SortStudents(students, n);
            string lname; int sp, course;
            cout << "Enter last name: "; cin >> lname;
            cout << "Enter specialty (0-CS,1-INF,2-MATH_ECON,3-PHYS_INF,4-LABOR): "; cin >> sp;
            cout << "Enter course: "; cin >> course;
            int idx = BinarySearch(students, n, lname, (Specialty)sp, course);
            if (idx != -1) cout << "Student found: " << students[idx].lastName << ", " << SpecialtyToString(students[idx].spec) << ", course " << students[idx].course << endl;
            else cout << "Student not found.\n";
        } break;
        case 0: cout << "Exiting program.\n"; break;
        default: cout << "Invalid option.\n";
        }

    } while (choice != 0);

    delete[] students;
    delete[] indexArr;
    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
