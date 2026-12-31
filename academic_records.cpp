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

struct ScheduleEntry {
    string scheduleId;
    string courseCode;
    string groupId;
    string lecturerId;
    string classroomId;
    int day;
    int startPeriod;
    int durationPeriods;
};

extern ScheduleEntry timetable[200];
extern int scheduleCount;
extern ScheduleEntry requestQueue[100];
extern int front;
extern int rear;

const int MAX_COURSES = 100;
const int MAX_STUDENTS = 500;
Course courses[MAX_COURSES];
Student students[MAX_STUDENTS];
int courseCount = 0;
int studentCount = 0;

int findCourseIndex(string code) {
    for (int i = 0; i < courseCount; i++)
        if (courses[i].courseCode == code) return i;
    return -1;
}

void addCourse() {
    if (courseCount >= MAX_COURSES) { cout << "Course storage is full.\n"; return; }
    Course c;
    cout << "Enter course code: "; getline(cin, c.courseCode);
    if (c.courseCode.empty() || findCourseIndex(c.courseCode) != -1) {
        cout << "Course code is empty or already exists.\n"; return;
    }
    cout << "Enter course name: "; getline(cin, c.courseName);
    cout << "Enter credit hours: ";
    if (!(cin >> c.creditHours) || c.creditHours <= 0) {
        cout << "Invalid credit hours.\n"; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); return;
    }
    cout << "Enter expected students: ";
    if (!(cin >> c.expectedStudents) || c.expectedStudents < 0) {
        cout << "Invalid expected student count.\n"; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    courses[courseCount++] = c;
    cout << "Course added.\n";
}

void displayCourses() {
    if (courseCount == 0) { cout << "No courses available.\n"; return; }
    for (int i = 0; i < courseCount; i++)
        cout << courses[i].courseCode << " | " << courses[i].courseName
             << " | Credits: " << courses[i].creditHours
             << " | Expected students: " << courses[i].expectedStudents << "\n";
}

void searchCourseLinear() {
    string code;
    cout << "Enter course code: "; getline(cin, code);
    int index = findCourseIndex(code);
    if (index == -1) { cout << "Course not found.\n"; return; }
    cout << courses[index].courseCode << " | " << courses[index].courseName
         << " | Credits: " << courses[index].creditHours
         << " | Expected students: " << courses[index].expectedStudents << "\n";
}

// Insertion sort by course code.
void sortCoursesByCode() {
    for (int i = 1; i < courseCount; i++) {
        Course key = courses[i];
        int j = i - 1;
        while (j >= 0 && courses[j].courseCode > key.courseCode) {
            courses[j + 1] = courses[j];
            j--;
        }
        courses[j + 1] = key;
    }
    cout << "Courses sorted by course code.\n";
}

// Binary search requires the course array to be sorted first.
void searchCourseBinary() {
    if (courseCount == 0) { cout << "No courses available.\n"; return; }
    sortCoursesByCode();
    string code;
    cout << "Enter course code: "; getline(cin, code);
    int low = 0, high = courseCount - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (courses[mid].courseCode == code) {
            cout << courses[mid].courseCode << " | " << courses[mid].courseName
                 << " | Credits: " << courses[mid].creditHours
                 << " | Expected students: " << courses[mid].expectedStudents << "\n";
            return;
        }
        if (courses[mid].courseCode < code) low = mid + 1;
        else high = mid - 1;
    }
    cout << "Course not found.\n";
}

void updateCourse() {
    string code;
    cout << "Enter course code to update: "; getline(cin, code);
    int index = findCourseIndex(code);
    if (index == -1) { cout << "Course not found.\n"; return; }
    cout << "Enter new course name: "; getline(cin, courses[index].courseName);
    int credits, expected;
    cout << "Enter new credit hours: ";
    if (!(cin >> credits) || credits <= 0) {
        cout << "Invalid credit hours.\n"; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); return;
    }
    cout << "Enter new expected students: ";
    if (!(cin >> expected) || expected < 0) {
        cout << "Invalid expected student count.\n"; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    courses[index].creditHours = credits;
    courses[index].expectedStudents = expected;
    cout << "Course updated.\n";
}

void removeCourse() {
    string code;
    cout << "Enter course code to remove: "; getline(cin, code);
    int index = findCourseIndex(code);
    if (index == -1) { cout << "Course not found.\n"; return; }
    for (int i = 0; i < scheduleCount; i++) {
        if (timetable[i].courseCode == code) {
            cout << "Cannot remove a course used by a scheduled section.\n";
            return;
        }
    }
    for (int i = front; i <= rear; i++) {
        if (requestQueue[i].courseCode == code) {
            cout << "Cannot remove a course used by a pending request.\n";
            return;
        }
    }
    for (int i = index; i < courseCount - 1; i++) courses[i] = courses[i + 1];
    courseCount--;
    cout << "Course removed.\n";
}

void addStudent() {
    if (studentCount >= MAX_STUDENTS) { cout << "Student storage is full.\n"; return; }
    Student s;
    cout << "Enter student ID: "; getline(cin, s.studentId);
    if (s.studentId.empty()) { cout << "Student ID cannot be empty.\n"; return; }
    for (int i = 0; i < studentCount; i++)
        if (students[i].studentId == s.studentId) { cout << "Student ID already exists.\n"; return; }
    cout << "Enter full name: "; getline(cin, s.fullName);
    cout << "Enter department: "; getline(cin, s.department);
    cout << "Enter year: ";
    if (!(cin >> s.year) || s.year <= 0) {
        cout << "Invalid year.\n"; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter group ID: "; getline(cin, s.groupId);
    students[studentCount++] = s;
    cout << "Student added.\n";
}

void displayStudents() {
    if (studentCount == 0) { cout << "No students available.\n"; return; }
    for (int i = 0; i < studentCount; i++)
        cout << students[i].studentId << " | " << students[i].fullName
             << " | " << students[i].department << " | Year " << students[i].year
             << " | Group " << students[i].groupId << "\n";
}

void searchStudentLinear() {
    string id;
    cout << "Enter student ID: "; getline(cin, id);
    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentId == id) {
            cout << students[i].studentId << " | " << students[i].fullName
                 << " | " << students[i].department << " | Year " << students[i].year
                 << " | Group " << students[i].groupId << "\n";
            return;
        }
    }
    cout << "Student not found.\n";
}

// Selection sort by student ID.
void sortStudentsById() {
    for (int i = 0; i < studentCount - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < studentCount; j++)
            if (students[j].studentId < students[minIndex].studentId) minIndex = j;
        if (minIndex != i) {
            Student temp = students[i];
            students[i] = students[minIndex];
            students[minIndex] = temp;
        }
    }
    cout << "Students sorted by ID.\n";
}

void searchStudentBinary() {
    if (studentCount == 0) { cout << "No students available.\n"; return; }
    sortStudentsById();
    string id;
    cout << "Enter student ID: "; getline(cin, id);
    int low = 0, high = studentCount - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (students[mid].studentId == id) {
            cout << students[mid].studentId << " | " << students[mid].fullName
                 << " | " << students[mid].department << " | Year " << students[mid].year
                 << " | Group " << students[mid].groupId << "\n";
            return;
        }
        if (students[mid].studentId < id) low = mid + 1;
        else high = mid - 1;
    }
    cout << "Student not found.\n";
}

void updateStudent() {
    string id;
    cout << "Enter student ID to update: "; getline(cin, id);
    int index = -1;
    for (int i = 0; i < studentCount; i++)
        if (students[i].studentId == id) { index = i; break; }
    if (index == -1) { cout << "Student not found.\n"; return; }
    cout << "Enter new full name: "; getline(cin, students[index].fullName);
    cout << "Enter new department: "; getline(cin, students[index].department);
    cout << "Enter new year: ";
    int year;
    if (!(cin >> year) || year <= 0) {
        cout << "Invalid year.\n"; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter new group ID: "; getline(cin, students[index].groupId);
    students[index].year = year;
    cout << "Student updated.\n";
}

void removeStudent() {
    string id;
    cout << "Enter student ID to remove: "; getline(cin, id);
    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentId == id) {
            for (int j = i; j < studentCount - 1; j++) students[j] = students[j + 1];
            studentCount--;
            cout << "Student removed.\n";
            return;
        }
    }
    cout << "Student not found.\n";
}
