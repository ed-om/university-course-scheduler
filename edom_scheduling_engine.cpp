#include <iostream>
#include <string>
#include <limits>
#include <fstream>
#include <sstream>

using namespace std;

// ============================================================
// SHARED STRUCTURES AND CONSTANTS
// ============================================================
const int MAX_COURSES = 100;
const int MAX_STUDENTS = 500;
const int MAX_SCHEDULE = 200;
const int MAX_REQUESTS = 100;
const int MAX_SECTIONS = 100;
const int MAX_HISTORY = 100;
const int MAX_PERIODS_PER_DAY = 8; // Confirm this with your group.

const int ADD_ACTION = 1;
const int REMOVE_ACTION = 2;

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

struct Lecturer {
    string lecturerId;
    string fullName;
    string department;
};

struct Classroom {
    string classroomId;
    int capacity;
    string roomType;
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

// Shared timetable and request-queue storage is declared here
// so all modules can use it.
ScheduleEntry timetable[MAX_SCHEDULE];
int scheduleCount = 0;
ScheduleEntry requestQueue[MAX_REQUESTS];
int front = 0;
int rear = -1;

// ============================================================
// PHASE 1: COURSE AND STUDENT ARRAYS
// ============================================================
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
    if (courseCount >= MAX_COURSES) {
        cout << "Course storage is full.\n";
        return;
    }

    Course c;

    cout << "Enter course code: ";
    getline(cin, c.courseCode);

    if (c.courseCode.empty() || findCourseIndex(c.courseCode) != -1) {
        cout << "Empty or duplicate course code.\n";
        return;
    }

    cout << "Enter course name: ";
    getline(cin, c.courseName);

    cout << "Enter credit hours: ";

    if (!(cin >> c.creditHours) || c.creditHours <= 0) {
        cout << "Invalid credit hours.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cout << "Enter expected students: ";

    if (!(cin >> c.expectedStudents) || c.expectedStudents < 0) {
        cout << "Invalid expected student count.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    courses[courseCount++] = c;

    cout << "Course added successfully.\n";
}

void displayCourses() {
    if (courseCount == 0) {
        cout << "No courses available.\n";
        return;
    }

    for (int i = 0; i < courseCount; i++) {
        cout << "\nCourse Code: " << courses[i].courseCode
             << "\nCourse Name: " << courses[i].courseName
             << "\nCredit Hours: " << courses[i].creditHours
             << "\nExpected Students: "
             << courses[i].expectedStudents << "\n";
    }
}

void searchCourseLinear() {
    string code;

    cout << "Enter course code to search: ";
    getline(cin, code);

    int i = findCourseIndex(code);

    if (i == -1) {
        cout << "Course not found.\n";
        return;
    }

    cout << "Course found: " << courses[i].courseCode << " | "
         << courses[i].courseName
         << " | Credits: " << courses[i].creditHours
         << " | Expected students: "
         << courses[i].expectedStudents << "\n";
}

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

void searchCourseBinary() {
    if (courseCount == 0) {
        cout << "No courses available.\n";
        return;
    }

    sortCoursesByCode();

    string code;

    cout << "Enter course code to search: ";
    getline(cin, code);

    int low = 0;
    int high = courseCount - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (courses[mid].courseCode == code) {
            cout << "Course found: " << courses[mid].courseCode << " | "
                 << courses[mid].courseName
                 << " | Credits: " << courses[mid].creditHours
                 << " | Expected students: "
                 << courses[mid].expectedStudents << "\n";
            return;
        }

        if (courses[mid].courseCode < code)
            low = mid + 1;
        else
            high = mid - 1;
    }

    cout << "Course not found.\n";
}

void updateCourse() {
    string code;

    cout << "Enter course code to update: ";
    getline(cin, code);

    int i = findCourseIndex(code);

    if (i == -1) {
        cout << "Course not found.\n";
        return;
    }

    cout << "Enter new course name: ";
    getline(cin, courses[i].courseName);

    int credits, expected;

    cout << "Enter new credit hours: ";

    if (!(cin >> credits) || credits <= 0) {
        cout << "Invalid credit hours.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cout << "Enter new expected students: ";

    if (!(cin >> expected) || expected < 0) {
        cout << "Invalid expected student count.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    courses[i].creditHours = credits;
    courses[i].expectedStudents = expected;

    cout << "Course updated.\n";
}

void removeCourse() {
    string code;

    cout << "Enter course code to remove: ";
    getline(cin, code);

    int i = findCourseIndex(code);

    if (i == -1) {
        cout << "Course not found.\n";
        return;
    }

    for (int s = 0; s < scheduleCount; s++) {
        if (timetable[s].courseCode == code) {
            cout << "Cannot remove a course used by the current timetable.\n";
            return;
        }
    }

    for (int q = front; q <= rear; q++) {
        if (requestQueue[q].courseCode == code) {
            cout << "Cannot remove a course used by a pending request.\n";
            return;
        }
    }

    for (int j = i; j < courseCount - 1; j++)
        courses[j] = courses[j + 1];

    courseCount--;

    cout << "Course removed.\n";
}

void addStudent() {
    if (studentCount >= MAX_STUDENTS) {
        cout << "Student storage is full.\n";
        return;
    }

    Student s;

    cout << "Enter student ID: ";
    getline(cin, s.studentId);

    if (s.studentId.empty()) {
        cout << "Student ID cannot be empty.\n";
        return;
    }

    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentId == s.studentId) {
            cout << "Student ID already exists.\n";
            return;
        }
    }

    cout << "Enter full name: ";
    getline(cin, s.fullName);

    cout << "Enter department: ";
    getline(cin, s.department);

    cout << "Enter year: ";

    if (!(cin >> s.year) || s.year <= 0) {
        cout << "Invalid year.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter group ID: ";
    getline(cin, s.groupId);

    students[studentCount++] = s;

    cout << "Student added successfully.\n";
}

void displayStudents() {
    if (studentCount == 0) {
        cout << "No students available.\n";
        return;
    }

    for (int i = 0; i < studentCount; i++)
        cout << "\nStudent ID: " << students[i].studentId
             << "\nFull Name: " << students[i].fullName
             << "\nDepartment: " << students[i].department
             << "\nYear: " << students[i].year
             << "\nGroup ID: " << students[i].groupId << "\n";
}

void searchStudentLinear() {
    string id;

    cout << "Enter student ID to search: ";
    getline(cin, id);

    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentId == id) {
            cout << "Student found: " << students[i].studentId << " | "
                 << students[i].fullName << " | "
                 << students[i].department
                 << " | Year " << students[i].year
                 << " | " << students[i].groupId << "\n";
            return;
        }
    }

    cout << "Student not found.\n";
}

void sortStudentsById() {
    for (int i = 0; i < studentCount - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < studentCount; j++)
            if (students[j].studentId < students[minIndex].studentId)
                minIndex = j;

        if (minIndex != i) {
            Student temp = students[i];
            students[i] = students[minIndex];
            students[minIndex] = temp;
        }
    }

    cout << "Students sorted by ID.\n";
}

void searchStudentBinary() {
    if (studentCount == 0) {
        cout << "No students available.\n";
        return;
    }

    sortStudentsById();

    string id;

    cout << "Enter student ID to search: ";
    getline(cin, id);

    int low = 0;
    int high = studentCount - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (students[mid].studentId == id) {
            cout << "Student found: " << students[mid].studentId << " | "
                 << students[mid].fullName << " | "
                 << students[mid].department
                 << " | Year " << students[mid].year
                 << " | " << students[mid].groupId << "\n";
            return;
        }

        if (students[mid].studentId < id)
            low = mid + 1;
        else
            high = mid - 1;
    }

    cout << "Student not found.\n";
}

void updateStudent() {
    string id;

    cout << "Enter student ID to update: ";
    getline(cin, id);

    int i = -1;

    for (int j = 0; j < studentCount; j++)
        if (students[j].studentId == id) {
            i = j;
            break;
        }

    if (i == -1) {
        cout << "Student not found.\n";
        return;
    }

    cout << "Enter new full name: ";
    getline(cin, students[i].fullName);

    cout << "Enter new department: ";
    getline(cin, students[i].department);

    cout << "Enter new year: ";

    int year;

    if (!(cin >> year) || year <= 0) {
        cout << "Invalid year.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter new group ID: ";
    getline(cin, students[i].groupId);

    students[i].year = year;

    cout << "Student updated.\n";
}

void removeStudent() {
    string id;

    cout << "Enter student ID to remove: ";
    getline(cin, id);

    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentId == id) {
            for (int j = i; j < studentCount - 1; j++)
                students[j] = students[j + 1];

            studentCount--;

            cout << "Student removed.\n";
            return;
        }
    }

    cout << "Student not found.\n";
}

// ============================================================
// PHASE 1: LECTURER LINKED LIST AND CLASSROOM DOUBLY LINKED LIST
// ============================================================
struct LecturerNode {
    Lecturer data;
    LecturerNode* next;
};

LecturerNode* lecturerHead = NULL;

struct ClassroomNode {
    Classroom data;
    ClassroomNode* next;
    ClassroomNode* prev;
};

ClassroomNode* classroomHead = NULL;
ClassroomNode* classroomTail = NULL;

LecturerNode* searchLecturer(string id) {
    LecturerNode* temp = lecturerHead;

    while (temp != NULL) {
        if (temp->data.lecturerId == id)
            return temp;

        temp = temp->next;
    }

    return NULL;
}

ClassroomNode* searchClassroom(string id) {
    ClassroomNode* temp = classroomHead;

    while (temp != NULL) {
        if (temp->data.classroomId == id)
            return temp;

        temp = temp->next;
    }

    return NULL;
}

bool appendLecturerRecord(Lecturer l) {
    if (l.lecturerId.empty() || searchLecturer(l.lecturerId) != NULL)
        return false;

    LecturerNode* node = new LecturerNode;

    node->data = l;
    node->next = NULL;

    if (lecturerHead == NULL)
        lecturerHead = node;
    else {
        LecturerNode* temp = lecturerHead;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = node;
    }

    return true;
}

bool appendClassroomRecord(Classroom r) {
    if (r.classroomId.empty() || r.capacity <= 0 ||
        searchClassroom(r.classroomId) != NULL)
        return false;

    ClassroomNode* node = new ClassroomNode;

    node->data = r;
    node->next = NULL;
    node->prev = NULL;

    if (classroomHead == NULL)
        classroomHead = classroomTail = node;
    else {
        classroomTail->next = node;
        node->prev = classroomTail;
        classroomTail = node;
    }

    return true;
}

void addLecturer() {
    Lecturer l;

    cout << "Enter Lecturer ID: ";
    cin >> l.lecturerId;

    if (searchLecturer(l.lecturerId) != NULL) {
        cout << "Lecturer ID already exists.\n";
        return;
    }

    cout << "Enter Full Name: ";
    getline(cin >> ws, l.fullName);

    cout << "Enter Department: ";
    getline(cin, l.department);

    if (appendLecturerRecord(l))
        cout << "Lecturer added successfully.\n";
}

void displayLecturers() {
    if (lecturerHead == NULL) {
        cout << "No lecturers available.\n";
        return;
    }

    LecturerNode* temp = lecturerHead;

    while (temp != NULL) {
        cout << "\nLecturer ID: " << temp->data.lecturerId
             << "\nFull Name: " << temp->data.fullName
             << "\nDepartment: " << temp->data.department << "\n";

        temp = temp->next;
    }
}

void updateLecturer() {
    string id;

    cout << "Enter Lecturer ID: ";
    cin >> id;

    LecturerNode* temp = searchLecturer(id);

    if (temp == NULL) {
        cout << "Lecturer not found.\n";
        return;
    }

    cout << "Enter New Full Name: ";
    getline(cin >> ws, temp->data.fullName);

    cout << "Enter New Department: ";
    getline(cin, temp->data.department);

    cout << "Lecturer updated.\n";
}

void removeLecturer() {
    string id;

    cout << "Enter Lecturer ID: ";
    cin >> id;

    LecturerNode* temp = lecturerHead;
    LecturerNode* prev = NULL;

    while (temp != NULL && temp->data.lecturerId != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "Lecturer not found.\n";
        return;
    }

    for (int i = 0; i < scheduleCount; i++)
        if (timetable[i].lecturerId == id) {
            cout << "Cannot remove a lecturer assigned to the timetable.\n";
            return;
        }

    for (int q = front; q <= rear; q++)
        if (requestQueue[q].lecturerId == id) {
            cout << "Cannot remove a lecturer assigned to a pending request.\n";
            return;
        }

    if (prev == NULL)
        lecturerHead = temp->next;
    else
        prev->next = temp->next;

    delete temp;

    cout << "Lecturer removed.\n";
}

void freeLecturers() {
    while (lecturerHead != NULL) {
        LecturerNode* temp = lecturerHead;
        lecturerHead = lecturerHead->next;
        delete temp;
    }
}

void addClassroom() {
    Classroom r;

    cout << "Enter Classroom ID: ";
    cin >> r.classroomId;

    if (searchClassroom(r.classroomId) != NULL) {
        cout << "Classroom ID already exists.\n";
        return;
    }

    cout << "Enter Capacity: ";

    if (!(cin >> r.capacity) || r.capacity <= 0) {
        cout << "Capacity must be positive.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cout << "Enter Room Type: ";
    getline(cin >> ws, r.roomType);

    if (appendClassroomRecord(r))
        cout << "Classroom added successfully.\n";
}

void displayClassroomsForward() {
    if (classroomHead == NULL) {
        cout << "No classrooms available.\n";
        return;
    }

    ClassroomNode* temp = classroomHead;

    while (temp != NULL) {
        cout << "\nClassroom ID: " << temp->data.classroomId
             << "\nCapacity: " << temp->data.capacity
             << "\nRoom Type: " << temp->data.roomType << "\n";

        temp = temp->next;
    }
}

void displayClassroomsBackward() {
    if (classroomTail == NULL) {
        cout << "No classrooms available.\n";
        return;
    }

    ClassroomNode* temp = classroomTail;

    while (temp != NULL) {
        cout << "\nClassroom ID: " << temp->data.classroomId
             << "\nCapacity: " << temp->data.capacity
             << "\nRoom Type: " << temp->data.roomType << "\n";

        temp = temp->prev;
    }
}

void updateClassroom() {
    string id;

    cout << "Enter Classroom ID: ";
    cin >> id;

    ClassroomNode* temp = searchClassroom(id);

    if (temp == NULL) {
        cout << "Classroom not found.\n";
        return;
    }

    int capacity;

    cout << "Enter New Capacity: ";

    if (!(cin >> capacity) || capacity <= 0) {
        cout << "Capacity must be positive.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    temp->data.capacity = capacity;

    cout << "Enter New Room Type: ";
    getline(cin >> ws, temp->data.roomType);

    cout << "Classroom updated.\n";
}

void removeClassroom() {
    string id;

    cout << "Enter Classroom ID: ";
    cin >> id;

    ClassroomNode* temp = searchClassroom(id);

    if (temp == NULL) {
        cout << "Classroom not found.\n";
        return;
    }

    for (int i = 0; i < scheduleCount; i++)
        if (timetable[i].classroomId == id) {
            cout << "Cannot remove a classroom used in the timetable.\n";
            return;
        }

    for (int q = front; q <= rear; q++)
        if (requestQueue[q].classroomId == id) {
            cout << "Cannot remove a classroom reserved by a pending request.\n";
            return;
        }

    if (temp == classroomHead)
        classroomHead = temp->next;

    if (temp == classroomTail)
        classroomTail = temp->prev;

    if (temp->prev != NULL)
        temp->prev->next = temp->next;

    if (temp->next != NULL)
        temp->next->prev = temp->prev;

    delete temp;

    cout << "Classroom removed.\n";
}

void freeClassrooms() {
    while (classroomHead != NULL) {
        ClassroomNode* temp = classroomHead;
        classroomHead = classroomHead->next;
        delete temp;
    }

    classroomTail = NULL;
}
// ============================================================
// PHASE 2: BST INDEX (EFRATA'S IMPLEMENTATION)
// ============================================================
struct BSTNode {
    ScheduleEntry data;
    BSTNode* left;
    BSTNode* right;
};

BSTNode* scheduleRoot = NULL;

BSTNode* insertSchedule(BSTNode* root, ScheduleEntry entry) {
    if (root == NULL) {
        BSTNode* node = new BSTNode;

        node->data = entry;
        node->left = NULL;
        node->right = NULL;

        return node;
    }

    if (entry.scheduleId < root->data.scheduleId)
        root->left = insertSchedule(root->left, entry);
    else if (entry.scheduleId > root->data.scheduleId)
        root->right = insertSchedule(root->right, entry);

    return root;
}

BSTNode* searchSchedule(BSTNode* root, string id) {
    if (root == NULL || root->data.scheduleId == id)
        return root;

    if (id < root->data.scheduleId)
        return searchSchedule(root->left, id);

    return searchSchedule(root->right, id);
}

BSTNode* findMinimum(BSTNode* root) {
    if (root == NULL)
        return NULL;

    while (root->left != NULL)
        root = root->left;

    return root;
}

BSTNode* deleteSchedule(BSTNode* root, string id) {
    if (root == NULL)
        return NULL;

    if (id < root->data.scheduleId)
        root->left = deleteSchedule(root->left, id);

    else if (id > root->data.scheduleId)
        root->right = deleteSchedule(root->right, id);

    else {
        if (root->left == NULL) {
            BSTNode* temp = root->right;
            delete root;
            return temp;
        }

        if (root->right == NULL) {
            BSTNode* temp = root->left;
            delete root;
            return temp;
        }

        BSTNode* successor = findMinimum(root->right);

        root->data = successor->data;

        root->right =
            deleteSchedule(root->right, successor->data.scheduleId);
    }

    return root;
}

void displaySchedulesInOrder(BSTNode* root) {
    if (root == NULL)
        return;

    displaySchedulesInOrder(root->left);

    cout << root->data.scheduleId << "\n";

    displaySchedulesInOrder(root->right);
}

BSTNode* freeScheduleTree(BSTNode* root) {
    if (root == NULL)
        return NULL;

    freeScheduleTree(root->left);
    freeScheduleTree(root->right);

    delete root;

    return NULL;
}

// ============================================================
// PHASE 1: TIMETABLE ARRAY, QUEUE, STACK, AND BASIC CONFLICTS
// ============================================================
struct Action {
    int actionType;
    ScheduleEntry entry;
};

Action history[MAX_HISTORY];
int top = -1;

string getDayName(int day) {
    switch (day) {
        case 1: return "Monday";
        case 2: return "Tuesday";
        case 3: return "Wednesday";
        case 4: return "Thursday";
        case 5: return "Friday";
        default: return "Invalid Day";
    }
}

bool timeOverlaps(ScheduleEntry a, ScheduleEntry b) {
    if (a.day != b.day)
        return false;

    return a.startPeriod < b.startPeriod + b.durationPeriods &&
           b.startPeriod < a.startPeriod + a.durationPeriods;
}

bool scheduleIdExists(string id) {
    for (int i = 0; i < scheduleCount; i++)
        if (timetable[i].scheduleId == id)
            return true;

    return false;
}

bool checkScheduleConflict(ScheduleEntry proposed) {
    bool conflict = false;

    for (int i = 0; i < scheduleCount; i++) {
        if (timeOverlaps(timetable[i], proposed)) {
            if (timetable[i].lecturerId == proposed.lecturerId) {
                cout << "Lecturer " << proposed.lecturerId
                     << " is already scheduled ("
                     << timetable[i].scheduleId
                     << ") at this time.\n";

                conflict = true;
            }

            if (timetable[i].classroomId == proposed.classroomId) {
                cout << "Classroom " << proposed.classroomId
                     << " is occupied ("
                     << timetable[i].scheduleId
                     << ") at this time.\n";

                conflict = true;
            }

            if (timetable[i].groupId == proposed.groupId) {
                cout << "Student group " << proposed.groupId
                     << " already has a class ("
                     << timetable[i].scheduleId
                     << ") at this time.\n";

                conflict = true;
            }
        }
    }

    return conflict;
}

void pushHistory(int actionType, ScheduleEntry entry) {
    if (top == MAX_HISTORY - 1) {
        cout << "Undo history is full. Action will not be recorded.\n";
        return;
    }

    history[++top].actionType = actionType;
    history[top].entry = entry;
}

bool validScheduleResources(ScheduleEntry entry) {
    int c = findCourseIndex(entry.courseCode);

    if (c == -1) {
        cout << "Course code does not exist.\n";
        return false;
    }

    if (searchLecturer(entry.lecturerId) == NULL) {
        cout << "Lecturer ID does not exist.\n";
        return false;
    }

    ClassroomNode* room = searchClassroom(entry.classroomId);

    if (room == NULL) {
        cout << "Classroom ID does not exist.\n";
        return false;
    }

    if (room->data.capacity < courses[c].expectedStudents) {
        cout << "Classroom capacity is insufficient for this course.\n";
        return false;
    }

    return true;
}

bool addScheduleEntry(ScheduleEntry entry, bool recordHistory = true) {
    if (scheduleCount >= MAX_SCHEDULE) {
        cout << "Timetable is full.\n";
        return false;
    }

    if (entry.scheduleId.empty() || scheduleIdExists(entry.scheduleId)) {
        cout << "Empty or duplicate schedule ID.\n";
        return false;
    }

    if (entry.day < 1 || entry.day > 5) {
        cout << "Day must be 1 (Mon) through 5 (Fri).\n";
        return false;
    }

    if (entry.startPeriod < 1 || entry.durationPeriods < 1 ||
        entry.startPeriod + entry.durationPeriods - 1 > MAX_PERIODS_PER_DAY) {

        cout << "Invalid period range. Maximum periods per day: "
             << MAX_PERIODS_PER_DAY << ".\n";

        return false;
    }

    if (entry.courseCode.empty() || entry.groupId.empty() ||
        entry.lecturerId.empty() || entry.classroomId.empty()) {

        cout << "Schedule entry is missing a required field.\n";
        return false;
    }

    if (!validScheduleResources(entry))
        return false;

    if (checkScheduleConflict(entry)) {
        cout << "Schedule rejected due to conflict.\n";
        return false;
    }

    timetable[scheduleCount++] = entry;

    // Keep the BST synchronized with the timetable array.
    scheduleRoot = insertSchedule(scheduleRoot, entry);

    cout << "Scheduled " << entry.scheduleId
         << " (" << entry.courseCode << ").\n";

    if (recordHistory)
        pushHistory(ADD_ACTION, entry);

    return true;
}

bool removeScheduleEntry(string id, bool recordHistory = true) {
    int index = -1;

    for (int i = 0; i < scheduleCount; i++) {
        if (timetable[i].scheduleId == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        cout << "Schedule entry " << id << " not found.\n";
        return false;
    }

    ScheduleEntry removed = timetable[index];

    for (int i = index; i < scheduleCount - 1; i++)
        timetable[i] = timetable[i + 1];

    scheduleCount--;

    // Remove the same entry from the BST.
    scheduleRoot = deleteSchedule(scheduleRoot, id);

    cout << "Removed schedule entry " << id << ".\n";

    if (recordHistory)
        pushHistory(REMOVE_ACTION, removed);

    return true;
}

void displayTimetable() {
    cout << "\n--- CURRENT UNIVERSITY TIMETABLE ---\n";

    if (scheduleCount == 0) {
        cout << "No classes currently scheduled.\n";
        return;
    }

    for (int i = 0; i < scheduleCount; i++) {
        ScheduleEntry e = timetable[i];

        cout << e.scheduleId
             << " | Course: " << e.courseCode
             << " | Group: " << e.groupId
             << " | Lecturer: " << e.lecturerId
             << " | Room: " << e.classroomId
             << " | Day: " << getDayName(e.day)
             << " | Periods: " << e.startPeriod << "-"
             << e.startPeriod + e.durationPeriods - 1
             << " | Duration: " << e.durationPeriods << "\n";
    }
}

void searchScheduleByCourse(string code) {
    bool found = false;

    cout << "\n--- SEARCH RESULTS FOR COURSE: "
         << code << " ---\n";

    for (int i = 0; i < scheduleCount; i++) {
        if (timetable[i].courseCode == code) {
            ScheduleEntry e = timetable[i];

            cout << e.scheduleId
                 << " | Group: " << e.groupId
                 << " | Lecturer: " << e.lecturerId
                 << " | Room: " << e.classroomId
                 << " | Day: " << getDayName(e.day)
                 << " | Periods: " << e.startPeriod << "-"
                 << e.startPeriod + e.durationPeriods - 1 << "\n";

            found = true;
        }
    }

    if (!found)
        cout << "No timetable entries found for this course.\n";
}

bool enqueueRequest(ScheduleEntry req) {
    if (rear == MAX_REQUESTS - 1) {
        cout << "Pending request queue is full.\n";
        return false;
    }

    if (req.scheduleId.empty() || scheduleIdExists(req.scheduleId)) {
        cout << "Request has an empty or already scheduled ID.\n";
        return false;
    }

    for (int i = front; i <= rear; i++) {
        if (requestQueue[i].scheduleId == req.scheduleId) {
            cout << "Duplicate pending schedule ID.\n";
            return false;
        }
    }

    requestQueue[++rear] = req;

    cout << "Enqueued request " << req.scheduleId << ".\n";

    return true;
}

bool dequeueRequest(ScheduleEntry& out) {
    if (front > rear) {
        cout << "Pending request queue is empty.\n";
        return false;
    }

    out = requestQueue[front++];

    if (front > rear) {
        front = 0;
        rear = -1;
    }

    return true;
}

void addPendingRequest() {
    ScheduleEntry s;

    cout << "Schedule ID: ";
    cin >> s.scheduleId;

    cout << "Course code: ";
    cin >> s.courseCode;

    cout << "Student group ID: ";
    cin >> s.groupId;

    cout << "Lecturer ID: ";
    cin >> s.lecturerId;

    cout << "Fixed classroom ID (enter - for any suitable room): ";
    cin >> s.classroomId;

    if (s.classroomId == "-")
        s.classroomId = "";

    cout << "Duration in periods: ";

    if (!(cin >> s.durationPeriods)) {
        cout << "Invalid duration.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    // Zero values indicate that the section is not yet scheduled.
    s.day = 0;
    s.startPeriod = 0;

    if (findCourseIndex(s.courseCode) == -1 ||
        searchLecturer(s.lecturerId) == NULL ||
        s.groupId.empty() ||
        s.durationPeriods < 1 ||
        s.durationPeriods > MAX_PERIODS_PER_DAY) {

        cout << "Invalid pending section: check course, lecturer, group, and duration.\n";
        return;
    }

    if (!s.classroomId.empty() && searchClassroom(s.classroomId) == NULL) {
        cout << "The requested classroom does not exist.\n";
        return;
    }

    enqueueRequest(s);
}

void processNextRequest() {
    ScheduleEntry next;

    if (!dequeueRequest(next))
        return;

    cout << "Processing request " << next.scheduleId << ".\n";

    if (next.day == 0 || next.startPeriod == 0 ||
        next.classroomId.empty()) {

        cout << "This is an unscheduled request. Use automatic timetable generation.\n";
        enqueueRequest(next);
        return;
    }

    if (!addScheduleEntry(next, true))
        cout << "Request could not be scheduled.\n";
}

void undoLastAction() {
    if (top == -1) {
        cout << "Nothing to undo; history stack is empty.\n";
        return;
    }

    Action last = history[top--];

    cout << "Reversing last action on "
         << last.entry.scheduleId << ".\n";

    if (last.actionType == ADD_ACTION)
        removeScheduleEntry(last.entry.scheduleId, false);

    else if (last.actionType == REMOVE_ACTION) {
        if (!addScheduleEntry(last.entry, false))
            cout << "Could not restore the removed entry because current constraints reject it.\n";
    }
}

// ============================================================
// PHASE 2: FIKIRTE'S CONFLICT GRAPH
// ============================================================
ScheduleEntry vertices[MAX_SECTIONS];
int graph[MAX_SECTIONS][MAX_SECTIONS];
int sectionCount = 0;
int vertexDegrees[MAX_SECTIONS];

void clearConflictGraph(bool clearVertices = false) {
    for (int i = 0; i < MAX_SECTIONS; i++)
        for (int j = 0; j < MAX_SECTIONS; j++)
            graph[i][j] = 0;

    if (clearVertices)
        sectionCount = 0;
}

bool addSectionVertex(ScheduleEntry entry) {
    if (sectionCount >= MAX_SECTIONS || entry.scheduleId.empty())
        return false;

    for (int i = 0; i < sectionCount; i++)
        if (vertices[i].scheduleId == entry.scheduleId)
            return false;

    vertices[sectionCount++] = entry;

    return true;
}

bool hasResourceConflict(const ScheduleEntry& a,
                         const ScheduleEntry& b) {
    if (!a.lecturerId.empty() && a.lecturerId == b.lecturerId)
        return true;

    if (!a.groupId.empty() && a.groupId == b.groupId)
        return true;

    if (!a.classroomId.empty() && !b.classroomId.empty() &&
        a.classroomId == b.classroomId)
        return true;

    return false;
}

void addConflictEdge(int a, int b) {
    if (a < 0 || a >= sectionCount ||
        b < 0 || b >= sectionCount || a == b)
        return;

    graph[a][b] = 1;
    graph[b][a] = 1;
}

void buildConflictGraph() {
    clearConflictGraph(false);

    for (int i = 0; i < sectionCount; i++) {
        for (int j = i + 1; j < sectionCount; j++) {
            if (hasResourceConflict(vertices[i], vertices[j]))
                addConflictEdge(i, j);
        }
    }
}

void calculateVertexDegrees() {
    for (int i = 0; i < sectionCount; i++) {
        vertexDegrees[i] = 0;

        for (int j = 0; j < sectionCount; j++)
            if (graph[i][j] == 1)
                vertexDegrees[i]++;
    }
}

void displayConflictGraph() {
    if (sectionCount == 0) {
        cout << "Conflict graph is empty.\n";
        return;
    }

    cout << "\n--- Conflict Graph ---\n";

    for (int i = 0; i < sectionCount; i++) {
        cout << "[" << i << "] "
             << vertices[i].scheduleId << " -> ";

        bool found = false;

        for (int j = 0; j < sectionCount; j++) {
            if (graph[i][j] == 1) {
                if (found)
                    cout << ", ";

                cout << vertices[j].scheduleId;
                found = true;
            }
        }

        if (!found)
            cout << "None";

        cout << " (degree " << vertexDegrees[i] << ")\n";
    }
}

void displayConflictPairs() {
    bool found = false;

    cout << "\n--- Conflict Pairs ---\n";

    for (int i = 0; i < sectionCount; i++) {
        for (int j = i + 1; j < sectionCount; j++) {
            if (graph[i][j] == 1) {
                found = true;

                cout << vertices[i].scheduleId
                     << " <-> " << vertices[j].scheduleId
                     << " | Shared: ";

                bool reason = false;

                if (!vertices[i].lecturerId.empty() &&
                    vertices[i].lecturerId == vertices[j].lecturerId) {

                    cout << "Lecturer " << vertices[i].lecturerId;
                    reason = true;
                }

                if (!vertices[i].groupId.empty() &&
                    vertices[i].groupId == vertices[j].groupId) {

                    if (reason)
                        cout << ", ";

                    cout << "Group " << vertices[i].groupId;
                    reason = true;
                }

                if (!vertices[i].classroomId.empty() &&
                    vertices[i].classroomId == vertices[j].classroomId) {

                    if (reason)
                        cout << ", ";

                    cout << "Classroom " << vertices[i].classroomId;
                }

                cout << "\n";
            }
        }
    }

    if (!found)
        cout << "No conflict pairs found.\n";
}

void breadthFirstSearch(int start) {
    if (start < 0 || start >= sectionCount) {
        cout << "Invalid BFS start index.\n";
        return;
    }

    bool visited[MAX_SECTIONS] = {false};

    int q[MAX_SECTIONS];
    int f = 0;
    int r = 0;

    visited[start] = true;
    q[r++] = start;

    cout << "BFS: ";

    while (f < r) {
        int current = q[f++];

        cout << vertices[current].scheduleId << " ";

        for (int j = 0; j < sectionCount; j++) {
            if (graph[current][j] == 1 && !visited[j]) {
                visited[j] = true;
                q[r++] = j;
            }
        }
    }

    cout << "\n";
}

void dfsHelper(int current, bool visited[]) {
    visited[current] = true;

    cout << vertices[current].scheduleId << " ";

    for (int j = 0; j < sectionCount; j++) {
        if (graph[current][j] == 1 && !visited[j])
            dfsHelper(j, visited);
    }
}

void depthFirstSearch(int start) {
    if (start < 0 || start >= sectionCount) {
        cout << "Invalid DFS start index.\n";
        return;
    }

    bool visited[MAX_SECTIONS] = {false};

    cout << "DFS: ";

    dfsHelper(start, visited);

    cout << "\n";
}

bool verifyMatrixProperties() {
    for (int i = 0; i < sectionCount; i++) {
        if (graph[i][i] != 0)
            return false;

        for (int j = i + 1; j < sectionCount; j++)
            if (graph[i][j] != graph[j][i])
                return false;
    }

    return true;
}

void traverseAllComponents() {
    bool visited[MAX_SECTIONS] = {false};

    int component = 0;

    for (int i = 0; i < sectionCount; i++) {
        if (!visited[i]) {
            cout << "Component " << ++component << ": ";

            dfsHelper(i, visited);

            cout << "\n";
        }
    }
}

void buildGraphFromPendingQueue() {
    clearConflictGraph(true);

    for (int i = front; i <= rear; i++)
        addSectionVertex(requestQueue[i]);

    buildConflictGraph();

    calculateVertexDegrees();
}
// ============================================================
// EDOM: AUTOMATIC SCHEDULING ENGINE
// ============================================================

bool canPlaceSection(ScheduleEntry candidate) {
    if (candidate.scheduleId.empty() ||
        candidate.courseCode.empty() ||
        candidate.groupId.empty() ||
        candidate.lecturerId.empty() ||
        candidate.classroomId.empty())
        return false;

    if (candidate.day < 1 || candidate.day > 5 ||
        candidate.startPeriod < 1 ||
        candidate.durationPeriods < 1 ||
        candidate.startPeriod + candidate.durationPeriods - 1 >
            MAX_PERIODS_PER_DAY)
        return false;

    if (scheduleIdExists(candidate.scheduleId))
        return false;

    int courseIndex = findCourseIndex(candidate.courseCode);

    if (courseIndex == -1 ||
        searchLecturer(candidate.lecturerId) == NULL)
        return false;

    ClassroomNode* room = searchClassroom(candidate.classroomId);

    if (room == NULL ||
        room->data.capacity < courses[courseIndex].expectedStudents)
        return false;

    // Compare against every existing timetable entry.
    for (int i = 0; i < scheduleCount; i++) {
        if (timeOverlaps(candidate, timetable[i])) {
            if (candidate.lecturerId == timetable[i].lecturerId ||
                candidate.groupId == timetable[i].groupId ||
                candidate.classroomId == timetable[i].classroomId)
                return false;
        }
    }

    return true;
}

// Find a suitable classroom for a candidate section.
// A fixed room is respected; otherwise, available rooms are searched.
ClassroomNode* findAvailableClassroom(
    ScheduleEntry section,
    int day,
    int period
) {
    int courseIndex = findCourseIndex(section.courseCode);

    if (courseIndex == -1)
        return NULL;

    // If a room was specified, do not substitute another room.
    if (!section.classroomId.empty()) {
        ClassroomNode* room = searchClassroom(section.classroomId);

        if (room == NULL ||
            room->data.capacity < courses[courseIndex].expectedStudents)
            return NULL;

        ScheduleEntry candidate = section;

        candidate.day = day;
        candidate.startPeriod = period;

        return canPlaceSection(candidate) ? room : NULL;
    }

    // Search the doubly linked classroom list.
    ClassroomNode* room = classroomHead;

    while (room != NULL) {
        if (room->data.capacity >= courses[courseIndex].expectedStudents) {
            ScheduleEntry candidate = section;

            candidate.classroomId = room->data.classroomId;
            candidate.day = day;
            candidate.startPeriod = period;

            if (canPlaceSection(candidate))
                return room;
        }

        room = room->next;
    }

    return NULL;
}

string getUnscheduledReason(ScheduleEntry s) {
    int c = findCourseIndex(s.courseCode);

    if (c == -1)
        return "Course does not exist.";

    if (searchLecturer(s.lecturerId) == NULL)
        return "Lecturer does not exist.";

    if (s.durationPeriods < 1 ||
        s.durationPeriods > MAX_PERIODS_PER_DAY)
        return "Invalid duration.";

    if (!s.classroomId.empty()) {
        ClassroomNode* r = searchClassroom(s.classroomId);

        if (r == NULL)
            return "Requested classroom does not exist.";

        if (r->data.capacity < courses[c].expectedStudents)
            return "Requested classroom capacity is insufficient.";
    }
    else {
        bool enough = false;

        ClassroomNode* r = classroomHead;

        while (r != NULL) {
            if (r->data.capacity >= courses[c].expectedStudents)
                enough = true;

            r = r->next;
        }

        if (!enough)
            return "No classroom has sufficient capacity.";
    }

    return "No conflict-free day, period, and classroom combination is available.";
}

// Records the sections that could not be scheduled.
ScheduleEntry unscheduledEntries[MAX_REQUESTS];
string unscheduledReasons[MAX_REQUESTS];
int unscheduledCount = 0;

void generateTimetable() {
    if (front > rear) {
        cout << "There are no pending requests to schedule.\n";
        return;
    }

    // 1. Build the graph from all pending sections.
    buildGraphFromPendingQueue();

    if (sectionCount == 0) {
        cout << "No valid pending vertices were found.\n";
        return;
    }

    // 2. Initialize the vertex ordering array.
    int order[MAX_SECTIONS];

    for (int i = 0; i < sectionCount; i++)
        order[i] = i;

    // 3. Greedy ordering: highest graph degree first.
    // Sort indices, not vertices, so graph positions remain unchanged.
    for (int i = 0; i < sectionCount - 1; i++) {
        for (int j = 0; j < sectionCount - i - 1; j++) {
            if (vertexDegrees[order[j]] <
                vertexDegrees[order[j + 1]]) {

                int temp = order[j];
                order[j] = order[j + 1];
                order[j + 1] = temp;
            }
        }
    }

    // 4. Copy pending vertices before clearing the queue.
    ScheduleEntry pending[MAX_SECTIONS];

    int pendingCount = sectionCount;

    for (int i = 0; i < pendingCount; i++)
        pending[i] = vertices[i];

    // Only unsuccessful requests will be returned to the queue.
    front = 0;
    rear = -1;

    unscheduledCount = 0;

    int scheduledCount = 0;

    // 5. Process sections in descending degree order.
    for (int position = 0;
         position < pendingCount;
         position++) {

        ScheduleEntry section = pending[order[position]];

        bool scheduled = false;

        if (findCourseIndex(section.courseCode) == -1 ||
            searchLecturer(section.lecturerId) == NULL ||
            section.groupId.empty() ||
            section.durationPeriods < 1 ||
            section.durationPeriods > MAX_PERIODS_PER_DAY ||
            scheduleIdExists(section.scheduleId)) {

            // Invalid request will be reported as unscheduled.
        }
        else {
            int finalStart =
                MAX_PERIODS_PER_DAY - section.durationPeriods + 1;

            // 6. Try every day and valid starting period.
            for (int day = 1; day <= 5 && !scheduled; day++) {
                for (int period = 1;
                     period <= finalStart && !scheduled;
                     period++) {

                    // 7. Find a suitable classroom.
                    ClassroomNode* room =
                        findAvailableClassroom(section, day, period);

                    if (room != NULL) {
                        ScheduleEntry candidate = section;

                        candidate.classroomId = room->data.classroomId;
                        candidate.day = day;
                        candidate.startPeriod = period;

                        // 8. Validate and accept the placement.
                        if (canPlaceSection(candidate) &&
                            addScheduleEntry(candidate, true)) {

                            scheduled = true;
                            scheduledCount++;
                        }
                    }
                }
            }
        }

        // 9. Report and requeue sections that could not be scheduled.
        if (!scheduled && unscheduledCount < MAX_REQUESTS) {
            unscheduledEntries[unscheduledCount] = section;

            unscheduledReasons[unscheduledCount] =
                getUnscheduledReason(section);

            unscheduledCount++;

            enqueueRequest(section);
        }
    }

    cout << "\nAutomatic scheduling complete.\n"
         << "Successfully scheduled: " << scheduledCount << "\n"
         << "Still unscheduled: " << unscheduledCount << "\n";
}

void displayUnscheduledSections() {
    if (unscheduledCount == 0) {
        cout << "No unscheduled sections reported in the last scheduling run.\n";
        return;
    }

    cout << "\n--- UNSCHEDULED SECTIONS ---\n";

    for (int i = 0; i < unscheduledCount; i++) {
        cout << unscheduledEntries[i].scheduleId
             << " | Course: " << unscheduledEntries[i].courseCode
             << " | Group: " << unscheduledEntries[i].groupId
             << " | Reason: " << unscheduledReasons[i] << "\n";
    }
}

void addManualTimetableEntry() {
    ScheduleEntry s;

    cout << "Schedule ID: ";
    cin >> s.scheduleId;

    cout << "Course code: ";
    cin >> s.courseCode;

    cout << "Group ID: ";
    cin >> s.groupId;

    cout << "Lecturer ID: ";
    cin >> s.lecturerId;

    cout << "Classroom ID: ";
    cin >> s.classroomId;

    cout << "Day (1=Mon ... 5=Fri): ";
    cin >> s.day;

    cout << "Starting period: ";
    cin >> s.startPeriod;

    cout << "Duration: ";
    cin >> s.durationPeriods;

    addScheduleEntry(s, true);
}

void removeScheduleFromMenu() {
    string id;

    cout << "Enter schedule ID to remove: ";
    cin >> id;

    removeScheduleEntry(id, true);
}

void searchScheduleById() {
    string id;

    cout << "Enter schedule ID: ";
    cin >> id;

    BSTNode* found = searchSchedule(scheduleRoot, id);

    if (found == NULL) {
        cout << "Schedule not found.\n";
        return;
    }

    ScheduleEntry s = found->data;

    cout << s.scheduleId
         << " | Course: " << s.courseCode
         << " | Group: " << s.groupId
         << " | Lecturer: " << s.lecturerId
         << " | Room: " << s.classroomId
         << " | " << getDayName(s.day)
         << " | Periods " << s.startPeriod << "-"
         << s.startPeriod + s.durationPeriods - 1 << "\n";
}

// ============================================================
// FILE HANDLING: FIVE REQUIRED FILES + PENDING REQUESTS
// Fields are separated with '|'. Avoid '|' inside text fields.
// ============================================================
bool splitRecord(const string& line,
                 string fields[],
                 int expected) {
    int index = 0;
    string current;

    for (size_t i = 0; i < line.size(); i++) {
        if (line[i] == '|') {
            if (index >= expected - 1)
                return false;

            fields[index++] = current;
            current.clear();
        }
        else {
            current += line[i];
        }
    }

    if (index != expected - 1)
        return false;

    fields[index] = current;

    return true;
}

bool parseIntValue(const string& value, int& result) {
    stringstream ss(value);

    ss >> result;

    return !ss.fail() && ss.eof();
}

void saveAllData() {
    bool ok = true;

    fstream file;

    // Save courses.
    file.open("courses.txt", ios::out | ios::trunc);

    if (!file.is_open())
        ok = false;
    else {
        for (int i = 0; i < courseCount; i++) {
            file << courses[i].courseCode << "|"
                 << courses[i].courseName << "|"
                 << courses[i].creditHours << "|"
                 << courses[i].expectedStudents << "\n";
        }

        if (!file.good())
            ok = false;

        file.close();
    }

    // Save students.
    file.open("students.txt", ios::out | ios::trunc);

    if (!file.is_open())
        ok = false;
    else {
        for (int i = 0; i < studentCount; i++) {
            file << students[i].studentId << "|"
                 << students[i].fullName << "|"
                 << students[i].department << "|"
                 << students[i].year << "|"
                 << students[i].groupId << "\n";
        }

        if (!file.good())
            ok = false;

        file.close();
    }

    // Save lecturers from the linked list.
    file.open("lecturers.txt", ios::out | ios::trunc);

    if (!file.is_open())
        ok = false;
    else {
        LecturerNode* l = lecturerHead;

        while (l != NULL) {
            file << l->data.lecturerId << "|"
                 << l->data.fullName << "|"
                 << l->data.department << "\n";

            l = l->next;
        }

        if (!file.good())
            ok = false;

        file.close();
    }

    // Save classrooms from the doubly linked list.
    file.open("classrooms.txt", ios::out | ios::trunc);

    if (!file.is_open())
        ok = false;
    else {
        ClassroomNode* r = classroomHead;

        while (r != NULL) {
            file << r->data.classroomId << "|"
                 << r->data.capacity << "|"
                 << r->data.roomType << "\n";

            r = r->next;
        }

        if (!file.good())
            ok = false;

        file.close();
    }

    // Save scheduled timetable entries.
    file.open("timetable.txt", ios::out | ios::trunc);

    if (!file.is_open())
        ok = false;
    else {
        for (int i = 0; i < scheduleCount; i++) {
            ScheduleEntry s = timetable[i];

            file << s.scheduleId << "|"
                 << s.courseCode << "|"
                 << s.groupId << "|"
                 << s.lecturerId << "|"
                 << s.classroomId << "|"
                 << s.day << "|"
                 << s.startPeriod << "|"
                 << s.durationPeriods << "\n";
        }

        if (!file.good())
            ok = false;

        file.close();
    }

    // Also preserve pending requests so they are not lost.
    file.open("pending_requests.txt", ios::out | ios::trunc);

    if (!file.is_open())
        ok = false;
    else {
        for (int i = front; i <= rear; i++) {
            ScheduleEntry s = requestQueue[i];

            file << s.scheduleId << "|"
                 << s.courseCode << "|"
                 << s.groupId << "|"
                 << s.lecturerId << "|"
                 << s.classroomId << "|"
                 << s.day << "|"
                 << s.startPeriod << "|"
                 << s.durationPeriods << "\n";
        }

        if (!file.good())
            ok = false;

        file.close();
    }

    if (ok)
        cout << "All data saved successfully (including pending requests).\n";
    else
        cout << "One or more files could not be saved. Check file permissions and disk space.\n";
}

void resetAllData() {
    freeLecturers();
    freeClassrooms();

    courseCount = 0;
    studentCount = 0;
    scheduleCount = 0;

    front = 0;
    rear = -1;

    top = -1;

    unscheduledCount = 0;

    scheduleRoot = freeScheduleTree(scheduleRoot);

    clearConflictGraph(true);
}

void loadCourses() {
    fstream file("courses.txt", ios::in);

    if (!file.is_open()) {
        cout << "courses.txt not found.\n";
        return;
    }

    string line;

    while (getline(file, line) && courseCount < MAX_COURSES) {
        string f[4];
        int credits, expected;

        if (!splitRecord(line, f, 4) ||
            !parseIntValue(f[2], credits) ||
            !parseIntValue(f[3], expected) ||
            f[0].empty() ||
            credits <= 0 ||
            expected < 0 ||
            findCourseIndex(f[0]) != -1)
            continue;

        courses[courseCount].courseCode = f[0];
        courses[courseCount].courseName = f[1];
        courses[courseCount].creditHours = credits;
        courses[courseCount].expectedStudents = expected;

        courseCount++;
    }

    file.close();
}

void loadStudents() {
    fstream file("students.txt", ios::in);

    if (!file.is_open()) {
        cout << "students.txt not found.\n";
        return;
    }

    string line;

    while (getline(file, line) && studentCount < MAX_STUDENTS) {
        string f[5];
        int year;
        bool duplicate = false;

        if (!splitRecord(line, f, 5) ||
            !parseIntValue(f[3], year) ||
            f[0].empty() ||
            f[4].empty() ||
            year <= 0)
            continue;

        for (int i = 0; i < studentCount; i++)
            if (students[i].studentId == f[0])
                duplicate = true;

        if (duplicate)
            continue;

        students[studentCount].studentId = f[0];
        students[studentCount].fullName = f[1];
        students[studentCount].department = f[2];
        students[studentCount].year = year;
        students[studentCount].groupId = f[4];

        studentCount++;
    }

    file.close();
}

void loadLecturers() {
    fstream file("lecturers.txt", ios::in);

    if (!file.is_open()) {
        cout << "lecturers.txt not found.\n";
        return;
    }

    string line;

    while (getline(file, line)) {
        string f[3];

        if (!splitRecord(line, f, 3) || f[0].empty())
            continue;

        Lecturer l;

        l.lecturerId = f[0];
        l.fullName = f[1];
        l.department = f[2];

        appendLecturerRecord(l);
    }

    file.close();
}

void loadClassrooms() {
    fstream file("classrooms.txt", ios::in);

    if (!file.is_open()) {
        cout << "classrooms.txt not found.\n";
        return;
    }

    string line;

    while (getline(file, line)) {
        string f[3];
        int capacity;

        if (!splitRecord(line, f, 3) ||
            !parseIntValue(f[1], capacity) ||
            f[0].empty() ||
            capacity <= 0)
            continue;

        Classroom r;

        r.classroomId = f[0];
        r.capacity = capacity;
        r.roomType = f[2];

        appendClassroomRecord(r);
    }

    file.close();
}

void loadTimetable() {
    fstream file("timetable.txt", ios::in);

    if (!file.is_open()) {
        cout << "timetable.txt not found.\n";
        return;
    }

    string line;

    while (getline(file, line) && scheduleCount < MAX_SCHEDULE) {
        string f[8];
        ScheduleEntry s;

        if (!splitRecord(line, f, 8) ||
            !parseIntValue(f[5], s.day) ||
            !parseIntValue(f[6], s.startPeriod) ||
            !parseIntValue(f[7], s.durationPeriods))
            continue;

        s.scheduleId = f[0];
        s.courseCode = f[1];
        s.groupId = f[2];
        s.lecturerId = f[3];
        s.classroomId = f[4];

        // This validates references, capacity, time, and conflicts.
        // It also rebuilds the BST from accepted records.
        addScheduleEntry(s, false);
    }

    file.close();
}

void loadPendingRequests() {
    fstream file("pending_requests.txt", ios::in);

    if (!file.is_open()) {
        cout << "pending_requests.txt not found.\n";
        return;
    }

    string line;

    while (getline(file, line) && rear < MAX_REQUESTS - 1) {
        string f[8];
        ScheduleEntry s;

        if (!splitRecord(line, f, 8) ||
            !parseIntValue(f[5], s.day) ||
            !parseIntValue(f[6], s.startPeriod) ||
            !parseIntValue(f[7], s.durationPeriods))
            continue;

        s.scheduleId = f[0];
        s.courseCode = f[1];
        s.groupId = f[2];
        s.lecturerId = f[3];
        s.classroomId = f[4];

        if (findCourseIndex(s.courseCode) == -1 ||
            searchLecturer(s.lecturerId) == NULL ||
            s.groupId.empty() ||
            s.durationPeriods < 1 ||
            s.durationPeriods > MAX_PERIODS_PER_DAY ||
            scheduleIdExists(s.scheduleId))
            continue;

        if (!s.classroomId.empty() &&
            searchClassroom(s.classroomId) == NULL)
            continue;

        enqueueRequest(s);
    }

    file.close();
}

void loadAllData() {
    resetAllData();

    // Load resources before validating timetable entries.
    loadCourses();
    loadStudents();
    loadLecturers();
    loadClassrooms();

    loadTimetable();
    loadPendingRequests();

    cout << "\nData loading complete. Courses: "
         << courseCount
         << ", Students: " << studentCount
         << ", Lecturers: ";

    int lecturers = 0;

    LecturerNode* l = lecturerHead;

    while (l != NULL) {
        lecturers++;
        l = l->next;
    }

    cout << lecturers << ", Classrooms: ";

    int rooms = 0;

    ClassroomNode* r = classroomHead;

    while (r != NULL) {
        rooms++;
        r = r->next;
    }

    cout << rooms
         << ", Timetable entries: " << scheduleCount
         << ", Pending requests: " << (rear - front + 1)
         << ".\n";

    cout << "BST rebuilt from accepted timetable entries.\n";
}

// ============================================================
// MENUS
// ============================================================

void courseStudentMenu() {
    int choice;

    do {
        cout << "\n===== COURSE & STUDENT MANAGEMENT =====\n"
             << "1. Add course\n"
             << "2. Display courses\n"
             << "3. Linear search course\n"
             << "4. Sort courses\n"
             << "5. Binary search course\n"
             << "6. Update course\n"
             << "7. Remove course\n"
             << "8. Add student\n"
             << "9. Display students\n"
             << "10. Linear search student\n"
             << "11. Sort students\n"
             << "12. Binary search student\n"
             << "13. Update student\n"
             << "14. Remove student\n"
             << "0. Back\n"
             << "Choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1: addCourse(); break;
            case 2: displayCourses(); break;
            case 3: searchCourseLinear(); break;
            case 4: sortCoursesByCode(); break;
            case 5: searchCourseBinary(); break;
            case 6: updateCourse(); break;
            case 7: removeCourse(); break;
            case 8: addStudent(); break;
            case 9: displayStudents(); break;
            case 10: searchStudentLinear(); break;
            case 11: sortStudentsById(); break;
            case 12: searchStudentBinary(); break;
            case 13: updateStudent(); break;
            case 14: removeStudent(); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

void resourceMenu() {
    int choice;

    do {
        cout << "\n===== LECTURER & CLASSROOM MANAGEMENT =====\n"
             << "1. Add lecturer\n"
             << "2. Search lecturer\n"
             << "3. Update lecturer\n"
             << "4. Remove lecturer\n"
             << "5. Display lecturers\n"
             << "6. Add classroom\n"
             << "7. Search classroom\n"
             << "8. Update classroom\n"
             << "9. Remove classroom\n"
             << "10. Display classrooms forward\n"
             << "11. Display classrooms backward\n"
             << "0. Back\n"
             << "Choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addLecturer();
                break;

            case 2: {
                string id;

                cout << "Lecturer ID: ";
                cin >> id;

                LecturerNode* p = searchLecturer(id);

                if (p)
                    cout << p->data.fullName << " | "
                         << p->data.department << "\n";
                else
                    cout << "Not found.\n";

                break;
            }

            case 3:
                updateLecturer();
                break;

            case 4:
                removeLecturer();
                break;

            case 5:
                displayLecturers();
                break;

            case 6:
                addClassroom();
                break;

            case 7: {
                string id;

                cout << "Classroom ID: ";
                cin >> id;

                ClassroomNode* p = searchClassroom(id);

                if (p)
                    cout << "Capacity: " << p->data.capacity
                         << " | " << p->data.roomType << "\n";
                else
                    cout << "Not found.\n";

                break;
            }

            case 8:
                updateClassroom();
                break;

            case 9:
                removeClassroom();
                break;

            case 10:
                displayClassroomsForward();
                break;

            case 11:
                displayClassroomsBackward();
                break;

            case 0:
                break;

            default:
                cout << "Invalid choice.\n";
        }

        if (cin.peek() == '\n')
            cin.ignore();

    } while (choice != 0);
}

void timetableMenu() {
    int choice;

    do {
        cout << "\n===== TIMETABLE & SCHEDULING =====\n"
             << "1. Add pending section request\n"
             << "2. Generate automatic timetable\n"
             << "3. Display timetable\n"
             << "4. Display unscheduled sections\n"
             << "5. Add manual timetable entry\n"
             << "6. Remove timetable entry\n"
             << "7. Undo last timetable action\n"
             << "8. Search timetable by course\n"
             << "0. Back\n"
             << "Choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addPendingRequest();
                break;

            case 2:
                generateTimetable();
                break;

            case 3:
                displayTimetable();
                break;

            case 4:
                displayUnscheduledSections();
                break;

            case 5:
                addManualTimetableEntry();
                break;

            case 6:
                removeScheduleFromMenu();
                break;

            case 7:
                undoLastAction();
                break;

            case 8: {
                string code;

                cout << "Course code: ";
                cin >> code;

                searchScheduleByCourse(code);

                break;
            }

            case 0:
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

void graphMenu() {
    buildGraphFromPendingQueue();

    if (sectionCount == 0) {
        cout << "No pending sections to graph.\n";
        return;
    }

    int choice;

    do {
        cout << "\n===== CONFLICT GRAPH =====\n"
             << "1. Display graph\n"
             << "2. Display conflict pairs\n"
             << "3. Verify matrix\n"
             << "4. BFS\n"
             << "5. DFS\n"
             << "6. Traverse all components\n"
             << "0. Back\n"
             << "Choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                displayConflictGraph();
                break;

            case 2:
                displayConflictPairs();
                break;

            case 3:
                cout << (verifyMatrixProperties()
                         ? "Matrix valid.\n"
                         : "Matrix invalid.\n");
                break;

            case 4: {
                int start;

                cout << "Starting vertex index: ";
                cin >> start;

                breadthFirstSearch(start);

                break;
            }

            case 5: {
                int start;

                cout << "Starting vertex index: ";
                cin >> start;

                depthFirstSearch(start);

                break;
            }

            case 6:
                traverseAllComponents();
                break;

            case 0:
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// ============================================================
// MAIN PROGRAM
// ============================================================

int main() {
    int choice;

    do {
        cout << "\n================================================\n"
             << " UNIVERSITY COURSE SCHEDULING & CONFLICT DETECTION\n"
             << "================================================\n"
             << "1. Course and student management\n"
             << "2. Lecturer and classroom management\n"
             << "3. Timetable and automatic scheduling\n"
             << "4. Conflict graph analysis\n"
             << "5. Search schedule by ID (BST)\n"
             << "6. Display schedule IDs in BST order\n"
             << "7. Save all data\n"
             << "8. Load all data\n"
             << "0. Exit\n"
             << "Choice: ";

        if (!(cin >> choice)) {
            cout << "Enter a valid menu number.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                courseStudentMenu();
                break;

            case 2:
                resourceMenu();
                break;

            case 3:
                timetableMenu();
                break;

            case 4:
                graphMenu();
                break;

            case 5:
                searchScheduleById();
                break;

            case 6:
                if (scheduleRoot == NULL)
                    cout << "BST is empty.\n";
                else {
                    cout << "Schedule IDs in ascending order:\n";
                    displaySchedulesInOrder(scheduleRoot);
                }
                break;

            case 7:
                saveAllData();
                break;

            case 8:
                loadAllData();
                break;

            case 0:
                scheduleRoot = freeScheduleTree(scheduleRoot);

                freeLecturers();
                freeClassrooms();

                cout << "Memory released. Goodbye.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}