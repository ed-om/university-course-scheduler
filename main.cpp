#include <iostream>
#include <string>
#include <limits>
using namespace std;

// Shared type declarations must match the definitions in the module files.
struct Course { string courseCode; string courseName; int creditHours; int expectedStudents; };
struct Student { string studentId; string fullName; string department; int year; string groupId; };
struct Lecturer { string lecturerId; string fullName; string department; };
struct Classroom { string classroomId; int capacity; string roomType; };
struct LecturerNode { Lecturer data; LecturerNode* next; };
struct ClassroomNode { Classroom data; ClassroomNode* next; ClassroomNode* prev; };
struct ScheduleEntry {
    string scheduleId; string courseCode; string groupId; string lecturerId;
    string classroomId; int day; int startPeriod; int durationPeriods;
};
struct BSTNode { ScheduleEntry data; BSTNode* left; BSTNode* right; };

// Academic records
void addCourse(); void displayCourses(); void searchCourseLinear();
void sortCoursesByCode(); void searchCourseBinary(); void updateCourse(); void removeCourse();
void addStudent(); void displayStudents(); void searchStudentLinear();
void sortStudentsById(); void searchStudentBinary(); void updateStudent(); void removeStudent();

// Resource management
void addLecturer(); void displayLecturers(); void updateLecturer(); void removeLecturer();
void addClassroom(); void displayClassroomsForward(); void displayClassroomsBackward();
void updateClassroom(); void removeClassroom();

// Timetable and scheduling
void addPendingRequest(); void addManualTimetableEntry(); void displayTimetable();
void removeScheduleFromMenu(); void undoLastAction();
extern int front; extern int rear;
extern ScheduleEntry requestQueue[100];

// BST
extern BSTNode* scheduleRoot;
BSTNode* searchSchedule(BSTNode* root, string id);
void displaySchedulesInOrder(BSTNode* root);
BSTNode* freeScheduleTree(BSTNode* root);

// Graph
extern int sectionCount;
void displayConflictGraph(); void displayConflictPairs();
void breadthFirstSearch(int start); void depthFirstSearch(int start);

// Scheduling engine
void generateTimetable(); void displayUnscheduledSections();
extern ScheduleEntry vertices[];
void clearConflictGraph(bool clearVertices);
void addSectionVertex(ScheduleEntry entry);
void buildConflictGraph();

void courseStudentMenu() {
    int choice;
    do {
        cout << "\n===== COURSE & STUDENT MANAGEMENT =====\n"
             << "1. Add course\n2. Display courses\n3. Linear search course\n"
             << "4. Sort courses\n5. Binary search course\n6. Update course\n7. Remove course\n"
             << "8. Add student\n9. Display students\n10. Linear search student\n"
             << "11. Sort students\n12. Binary search student\n13. Update student\n14. Remove student\n0. Back\nChoice: ";
        if (!(cin >> choice)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); continue; }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        switch (choice) {
            case 1: addCourse(); break; case 2: displayCourses(); break;
            case 3: searchCourseLinear(); break; case 4: sortCoursesByCode(); break;
            case 5: searchCourseBinary(); break; case 6: updateCourse(); break;
            case 7: removeCourse(); break; case 8: addStudent(); break;
            case 9: displayStudents(); break; case 10: searchStudentLinear(); break;
            case 11: sortStudentsById(); break; case 12: searchStudentBinary(); break;
            case 13: updateStudent(); break; case 14: removeStudent(); break;
            case 0: break; default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

void resourceMenu() {
    int choice;
    do {
        cout << "\n===== LECTURER & CLASSROOM MANAGEMENT =====\n"
             << "1. Add lecturer\n2. Display lecturers\n3. Update lecturer\n4. Remove lecturer\n"
             << "5. Add classroom\n6. Display classrooms forward\n7. Display classrooms backward\n"
             << "8. Update classroom\n9. Remove classroom\n0. Back\nChoice: ";
        if (!(cin >> choice)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); continue; }
        switch (choice) {
            case 1: addLecturer(); break; case 2: displayLecturers(); break;
            case 3: updateLecturer(); break; case 4: removeLecturer(); break;
            case 5: addClassroom(); break; case 6: displayClassroomsForward(); break;
            case 7: displayClassroomsBackward(); break; case 8: updateClassroom(); break;
            case 9: removeClassroom(); break; case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

void timetableMenu() {
    int choice;
    do {
        cout << "\n===== TIMETABLE MANAGEMENT =====\n"
             << "1. Add pending section request\n2. Generate automatic timetable\n"
             << "3. Display timetable\n4. Display unscheduled sections\n"
             << "5. Add manual timetable entry\n6. Remove timetable entry\n"
             << "7. Undo last action\n0. Back\nChoice: ";
        if (!(cin >> choice)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); continue; }
        switch (choice) {
            case 1: addPendingRequest(); break; case 2: generateTimetable(); break;
            case 3: displayTimetable(); break; case 4: displayUnscheduledSections(); break;
            case 5: addManualTimetableEntry(); break; case 6: removeScheduleFromMenu(); break;
            case 7: undoLastAction(); break; case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

void graphMenu() {
    // Build the conflict graph from the current pending queue.
    clearConflictGraph(true);
    for (int i = front; i <= rear; i++) addSectionVertex(requestQueue[i]);
    buildConflictGraph();
    if (sectionCount == 0) { cout << "No pending sections to analyze.\n"; return; }
    int choice;
    do {
        cout << "\n===== CONFLICT GRAPH =====\n"
             << "1. Display graph\n2. Display conflict pairs\n3. BFS\n4. DFS\n0. Back\nChoice: ";
        if (!(cin >> choice)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); continue; }
        switch (choice) {
            case 1: displayConflictGraph(); break;
            case 2: displayConflictPairs(); break;
            case 3: { int start; cout << "Starting vertex index: "; cin >> start; breadthFirstSearch(start); break; }
            case 4: { int start; cout << "Starting vertex index: "; cin >> start; depthFirstSearch(start); break; }
            case 0: break; default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

void searchScheduleMenu() {
    string id;
    cout << "Enter schedule ID: "; cin >> id;
    BSTNode* result = searchSchedule(scheduleRoot, id);
    if (result == NULL) cout << "Schedule not found.\n";
    else {
        ScheduleEntry s = result->data;
        cout << s.scheduleId << " | " << s.courseCode << " | " << s.groupId
             << " | " << s.lecturerId << " | " << s.classroomId
             << " | Day " << s.day << " | Period " << s.startPeriod
             << " | Duration " << s.durationPeriods << "\n";
    }
}

int main() {
    int choice;
    do {
        cout << "\n===============================================\n"
             << " UNIVERSITY COURSE SCHEDULING SYSTEM\n"
             << "===============================================\n"
             << "1. Course and student management\n"
             << "2. Lecturer and classroom management\n"
             << "3. Timetable management\n"
             << "4. Conflict graph analysis\n"
             << "5. Search schedule by ID (BST)\n"
             << "6. Display schedule IDs in ascending order\n"
             << "0. Exit\nChoice: ";
        if (!(cin >> choice)) { cout << "Enter a valid number.\n"; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); continue; }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        switch (choice) {
            case 1: courseStudentMenu(); break;
            case 2: resourceMenu(); break;
            case 3: timetableMenu(); break;
            case 4: graphMenu(); break;
            case 5: searchScheduleMenu(); break;
            case 6: displaySchedulesInOrder(scheduleRoot); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
    scheduleRoot = freeScheduleTree(scheduleRoot);
    return 0;
}
