#include <iostream>
#include <string>
#include <limits>
using namespace std;
struct Course {
    string courseCode;
    string courseName;
    int creditHours;
    int expectedStudents;
};
struct Student {
    string studentId;
    string fullName;
    string department;
    int year;
    string groupId;
};
const int MAX_COURSES = 100;
const int MAX_STUDENTS = 500;
Course courses[MAX_COURSES];
Student students[MAX_STUDENTS];
int courseCount = 0;
int studentCount = 0;
void addCourse() {
    if (courseCount >= MAX_COURSES) {
        cout << "Course storage is full." << endl;
        return;
    }

    string code;
    cout << "Enter course code: ";
    getline(cin, code);
    for (int i = 0; i < courseCount; i++) {
        if (courses[i].courseCode == code) {
            cout << "Course code already exists." << endl;
            return;
        }
    }
    courses[courseCount].courseCode = code;

    cout << "Enter course name: ";
    getline(cin, courses[courseCount].courseName);

    cout << "Enter credit hours: ";
    cin >> courses[courseCount].creditHours;

    cout << "Enter expected students: ";
    cin >> courses[courseCount].expectedStudents;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (courses[courseCount].creditHours <= 0 ||
        courses[courseCount].expectedStudents < 0) {
        cout << "Invalid course information." << endl;
        return;
    }

    courseCount++;
    cout << "Course added successfully!" << endl;
}

// Display all courses
void displayCourses() {
    if (courseCount == 0) {
        cout << "No courses available." << endl;
        return;
    }

    for (int i = 0; i < courseCount; i++) {
        cout << "\nCourse Code: "
             << courses[i].courseCode << endl;

        cout << "Course Name: "
             << courses[i].courseName << endl;

        cout << "Credit Hours: "
             << courses[i].creditHours << endl;

        cout << "Expected Students: "
             << courses[i].expectedStudents << endl;
    }
}
int main() {
    cout << "University Course and Student Management System" << endl;
    addCourse();
    addCourse();
    displayCourses();
    return 0;
    }
