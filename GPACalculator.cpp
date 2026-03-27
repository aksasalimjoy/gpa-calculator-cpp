#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <fstream>
using namespace std;

int main() {
    vector<pair<string, pair<double, double>>> courses;  
    double totalCredits = 0, totalGradePoints = 0;

    int numCourses;
    cout << "Enter number of courses: ";
    cin >> numCourses;
    cin.ignore();  

    for (int i = 0; i < numCourses; i++) {
        string courseName;
        double credits, grade;

        cout << "\nCourse " << (i + 1) << ":" << endl;
        cout << "Name: ";
        getline(cin, courseName);
        cout << "Credits: ";
        cin >> credits;
        cout << "Grade (0-4.0): ";
        cin >> grade;
        cin.ignore();

        if (grade < 0 || grade > 4.0) {
            cout << "Invalid grade! Using 0.0." << endl;
            grade = 0.0;
        }

        courses.push_back({ courseName, {credits, grade} });
        totalCredits += credits;
        totalGradePoints += credits * grade;
    }

    double gpa = totalCredits > 0 ? totalGradePoints / totalCredits : 0.0;

    cout << fixed << setprecision(2);
    cout << "\n=== GPA Report ===" << endl;
    cout << "GPA: " << gpa << endl;

   
    cout << "\nCourses:" << endl;
    for (const auto& c : courses) {
        cout << c.first << ": " << c.second.first << "cr, Grade "
            << c.second.second << endl;
    }

   
    ofstream file("gpa_report.txt");
    file << "GPA: " << gpa << endl;
    for (const auto& c : courses) {
        file << c.first << ": " << c.second.first << "cr, " << c.second.second << endl;
    }
    file.close();
    cout << "\nSaved to gpa_report.txt" << endl;

    return 0;
}