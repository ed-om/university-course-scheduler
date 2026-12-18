#include <iostream>
#include <string>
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
int main() {
    cout << "University Course and Student Management System" << endl;
    return 0;
}