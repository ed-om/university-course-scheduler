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

// Add a course
void addCourse() {
    if (courseCount >= MAX_COURSES) {
        cout << "Course storage is full." << endl;
        return;
    }

    string code;

    cout << "Enter course code: ";
    getline(cin, code);

    if (code.empty()) {
        cout << "Course code cannot be empty." << endl;
        return;
    }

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
    if (!(cin >> courses[courseCount].creditHours)) {
        cout << "Invalid credit hours." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cout << "Enter expected students: ";
    if (!(cin >> courses[courseCount].expectedStudents)) {
        cout << "Invalid number of students." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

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

// Linear search for a course
void searchCourseLinear() {
    string code;

    cout << "Enter course code to search: ";
    getline(cin, code);

    for (int i = 0; i < courseCount; i++) {
        if (courses[i].courseCode == code) {
            cout << "Course found!" << endl;
            cout << "Code: " << courses[i].courseCode << endl;
            cout << "Name: " << courses[i].courseName << endl;
            cout << "Credit hours: "
                 << courses[i].creditHours << endl;
            cout << "Expected students: "
                 << courses[i].expectedStudents << endl;
            return;
        }
    }

    cout << "Course not found." << endl;
}

// Insertion sort by course code
void sortCoursesByCode() {
    for (int i = 1; i < courseCount; i++) {
        Course key = courses[i];
        int j = i - 1;

        while (j >= 0 &&
               courses[j].courseCode > key.courseCode) {
            courses[j + 1] = courses[j];
            j--;
        }

        courses[j + 1] = key;
    }

    cout << "Courses sorted by course code." << endl;
}

// Binary search for a course
void searchCourseBinary() {
    if (courseCount == 0) {
        cout << "No courses available to search." << endl;
        return;
    }

    // Binary search requires sorted course codes
    sortCoursesByCode();

    string code;
    cout << "Enter course code to search: ";
    getline(cin, code);

    int low = 0;
    int high = courseCount - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (courses[mid].courseCode == code) {
            cout << "Course found!" << endl;
            cout << "Code: " << courses[mid].courseCode << endl;
            cout << "Name: " << courses[mid].courseName << endl;
            cout << "Credit hours: "
                 << courses[mid].creditHours << endl;
            cout << "Expected students: "
                 << courses[mid].expectedStudents << endl;
            return;
        }

        if (courses[mid].courseCode < code) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    cout << "Course not found." << endl;
}

void updateCourse() {
    string code;

    cout << "Enter course code to update: ";
    getline(cin, code);

    for (int i = 0; i < courseCount; i++) {
        if (courses[i].courseCode == code) {
            cout << "Enter new course name: ";
            getline(cin, courses[i].courseName);

            int creditHours;
            cout << "Enter new credit hours: ";

            if (!(cin >> creditHours) || creditHours <= 0) {
                cout << "Invalid credit hours. Update cancelled." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return;
            }

            int expectedStudents;
            cout << "Enter new expected students: ";

            if (!(cin >> expectedStudents) || expectedStudents < 0) {
                cout << "Invalid number of students. Update cancelled." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            courses[i].creditHours = creditHours;
            courses[i].expectedStudents = expectedStudents;

            cout << "Course updated successfully!" << endl;
            return;
        }
    }

    cout << "Course not found." << endl;
}

void removeCourse() {
    string code;

    cout << "Enter course code to remove: ";
    getline(cin, code);

    for (int i = 0; i < courseCount; i++) {
        if (courses[i].courseCode == code) {
            // Shift remaining courses one position to the left
            for (int j = i; j < courseCount - 1; j++) {
                courses[j] = courses[j + 1];
            }

            courseCount--;

            cout << "Course removed successfully!" << endl;
            return;
        }
    }

    cout << "Course not found." << endl;
}
void addStudent() {
    if (studentCount >= MAX_STUDENTS) {
        cout << "Student storage is full." << endl;
        return;
    }

    string id;
    cout << "Enter student ID: ";
    getline(cin, id);

    if (id.empty()) {
        cout << "Student ID cannot be empty." << endl;
        return;
    }

    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentId == id) {
            cout << "Student ID already exists." << endl;
            return;
        }
    }

    students[studentCount].studentId = id;

    cout << "Enter full name: ";
    getline(cin, students[studentCount].fullName);

    cout << "Enter department: ";
    getline(cin, students[studentCount].department);

    cout << "Enter year: ";
    if (!(cin >> students[studentCount].year)) {
        cout << "Invalid year." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (students[studentCount].year <= 0) {
        cout << "Year must be greater than zero." << endl;
        return;
    }

    cout << "Enter group ID: ";
    getline(cin, students[studentCount].groupId);

    studentCount++;
    cout << "Student added successfully!" << endl;
}

void displayStudents() {
    if (studentCount == 0) {
        cout << "No students available." << endl;
        return;
    }

    for (int i = 0; i < studentCount; i++) {
        cout << "\nStudent ID: "
             << students[i].studentId << endl;

        cout << "Full Name: "
             << students[i].fullName << endl;

        cout << "Department: "
             << students[i].department << endl;

        cout << "Year: "
             << students[i].year << endl;

        cout << "Group ID: "
             << students[i].groupId << endl;
    }
}
void searchStudentLinear() {
    string id;

    cout << "Enter student ID to search: ";
    getline(cin, id);

    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentId == id) {
            cout << "Student found!" << endl;
            cout << "Student ID: " << students[i].studentId << endl;
            cout << "Full Name: " << students[i].fullName << endl;
            cout << "Department: " << students[i].department << endl;
            cout << "Year: " << students[i].year << endl;
            cout << "Group ID: " << students[i].groupId << endl;
            return;
        }
    }

    cout << "Student not found." << endl;
}

// Selection sort by student ID
void sortStudentsById() {
    for (int i = 0; i < studentCount - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < studentCount; j++) {
            if (students[j].studentId < students[minIndex].studentId) {
                minIndex = j;
            }
        }

        if (minIndex != i) {
            Student temp = students[i];
            students[i] = students[minIndex];
            students[minIndex] = temp;
        }
    }

    cout << "Students sorted by student ID." << endl;
}
void searchStudentBinary() {
    if (studentCount == 0) {
        cout << "No students available to search." << endl;
        return;
    }

    // Sort student IDs before binary search
    sortStudentsById();

    string id;
    cout << "Enter student ID to search: ";
    getline(cin, id);

    int low = 0;
    int high = studentCount - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (students[mid].studentId == id) {
            cout << "Student found!" << endl;
            cout << "Student ID: " << students[mid].studentId << endl;
            cout << "Full Name: " << students[mid].fullName << endl;
            cout << "Department: " << students[mid].department << endl;
            cout << "Year: " << students[mid].year << endl;
            cout << "Group ID: " << students[mid].groupId << endl;
            return;
        }

        if (students[mid].studentId < id)
            low = mid + 1;
        else
            high = mid - 1;
    }

    cout << "Student not found." << endl;
}

void updateStudent() {
    string id;

    cout << "Enter student ID to update: ";
    getline(cin, id);

    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentId == id) {
            cout << "Enter new full name: ";
            getline(cin, students[i].fullName);

            cout << "Enter new department: ";
            getline(cin, students[i].department);

            int newYear;
            cout << "Enter new year: ";

            if (!(cin >> newYear) || newYear <= 0) {
                cout << "Invalid year. Update cancelled." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter new group ID: ";
            getline(cin, students[i].groupId);

            students[i].year = newYear;

            cout << "Student updated successfully!" << endl;
            return;
        }
    }

    cout << "Student not found." << endl;
}

void removeStudent() {
    string id;

    cout << "Enter student ID to remove: ";
    getline(cin, id);

    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentId == id) {
            // Shift the remaining students left
            for (int j = i; j < studentCount - 1; j++) {
                students[j] = students[j + 1];
            }

            studentCount--;

            cout << "Student removed successfully!" << endl;
            return;
        }
    }

    cout << "Student not found." << endl;
}
int main() {
    addCourse();
    addCourse();

    cout << "\nAll courses:" << endl;
    displayCourses();

    cout << "\nLinear search:" << endl;
    searchCourseLinear();

    cout << "\nSorting courses:" << endl;
    sortCoursesByCode();
    displayCourses();

    cout << "\nBinary search:" << endl;
    searchCourseBinary();

    return 0;
}