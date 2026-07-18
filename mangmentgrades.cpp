#include <iostream>
#include <string>
using namespace std;

// إنشاء مصفوفة الدرجات
int** createGrades(int students, int subjects)
{
    int** grades = new int*[students];

    for (int i = 0; i < students; i++)
    {
        grades[i] = new int[subjects];
    }

    return grades;
}

// إدخال أسماء الطلاب
void inputStudents(string students[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << "Student #" << i + 1 << ": ";
        cin >> students[i];
    }
}

// إدخال أسماء المواد
void inputSubjects(string subjects[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << "Subject #" << i + 1 << ": ";
        cin >> subjects[i];
    }
}

// إدخال الدرجات
void inputGrades(int** grades, string students[], string subjects[],
                 int studentCount, int subjectCount)
{
    for (int i = 0; i < studentCount; i++)
    {
        cout << "\nGrades for " << students[i] << ":\n";

        for (int j = 0; j < subjectCount; j++)
        {
            cout << subjects[j] << ": ";
            cin >> grades[i][j];
        }
    }
}

// طباعة الجدول
void printGrades(int** grades, string students[], string subjects[],
                 int studentCount, int subjectCount)
{
    cout << "\n==============================\n";

    cout << "Name\t";

    for (int j = 0; j < subjectCount; j++)
    {
        cout << subjects[j] << "\t";
    }

    cout << endl;

    for (int i = 0; i < studentCount; i++)
    {
        cout << students[i] << "\t";

        for (int j = 0; j < subjectCount; j++)
        {
            cout << grades[i][j] << "\t";
        }

        cout << endl;
    }
}

// حساب مجموع الطالب
int getTotal(int row[], int subjects)
{
    int sum = 0;

    for (int i = 0; i < subjects; i++)
        sum += row[i];

    return sum;
}

// حساب المتوسط
double getAverage(int row[], int subjects)
{
    return (double)getTotal(row, subjects) / subjects;
}

// أعلى درجة
int getMax(int row[], int subjects)
{
    int mx = row[0];

    for (int i = 1; i < subjects; i++)
    {
        if (row[i] > mx)
            mx = row[i];
    }

    return mx;
}

// أقل درجة
int getMin(int row[], int subjects)
{
    int mn = row[0];

    for (int i = 1; i < subjects; i++)
    {
        if (row[i] < mn)
            mn = row[i];
    }

    return mn;
}

// طباعة تقرير كل طالب
void printReport(int** grades, string students[], int studentCount, int subjectCount)
{
    cout << "\n========= STUDENT REPORT =========\n";

    for (int i = 0; i < studentCount; i++)
    {
        cout << "\nStudent: " << students[i] << endl;

        cout << "Total   = " << getTotal(grades[i], subjectCount) << endl;
        cout << "Average = " << getAverage(grades[i], subjectCount) << endl;
        cout << "Max     = " << getMax(grades[i], subjectCount) << endl;
        cout << "Min     = " << getMin(grades[i], subjectCount) << endl;
    }
}

// حذف الذاكرة
void deleteGrades(int** grades, int students)
{
    for (int i = 0; i < students; i++)
    {
        delete[] grades[i];
    }

    delete[] grades;
}

// ================= MAIN =================
int main()
{
    int students, subjects;

    cout << "Enter number of students: ";
    cin >> students;

    cout << "Enter number of subjects: ";
    cin >> subjects;

    string* studentNames = new string[students];
    string* subjectNames = new string[subjects];

    inputStudents(studentNames, students);
    inputSubjects(subjectNames, subjects);

    int** grades = createGrades(students, subjects);

    inputGrades(grades, studentNames, subjectNames, students, subjects);

    printGrades(grades, studentNames, subjectNames, students, subjects);

    printReport(grades, studentNames, students, subjects);

    deleteGrades(grades, students);
    delete[] studentNames;
    delete[] subjectNames;

    return 0;
}