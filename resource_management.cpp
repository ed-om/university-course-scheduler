#include <iostream>
#include <string>
using namespace std;

struct Lecturer { string lecturerId; string fullName; string department; };
struct Classroom { string classroomId; int capacity; string roomType; };

struct LecturerNode { Lecturer data; LecturerNode* next; };
struct ClassroomNode { Classroom data; ClassroomNode* next; ClassroomNode* prev; };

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

LecturerNode* lecturerHead = NULL;
ClassroomNode* classroomHead = NULL;
ClassroomNode* classroomTail = NULL;

LecturerNode* searchLecturer(string id) {
    LecturerNode* temp = lecturerHead;
    while (temp != NULL) {
        if (temp->data.lecturerId == id) return temp;
        temp = temp->next;
    }
    return NULL;
}

ClassroomNode* searchClassroom(string id) {
    ClassroomNode* temp = classroomHead;
    while (temp != NULL) {
        if (temp->data.classroomId == id) return temp;
        temp = temp->next;
    }
    return NULL;
}

void addLecturer() {
    Lecturer l;
    cout << "Enter Lecturer ID: "; cin >> l.lecturerId;
    if (searchLecturer(l.lecturerId) != NULL) { cout << "Lecturer ID already exists.\n"; return; }
    cout << "Enter Full Name: "; getline(cin >> ws, l.fullName);
    cout << "Enter Department: "; getline(cin, l.department);
    LecturerNode* node = new LecturerNode;
    node->data = l; node->next = NULL;
    if (lecturerHead == NULL) lecturerHead = node;
    else {
        LecturerNode* temp = lecturerHead;
        while (temp->next != NULL) temp = temp->next;
        temp->next = node;
    }
    cout << "Lecturer added.\n";
}

void displayLecturers() {
    if (lecturerHead == NULL) { cout << "No lecturers available.\n"; return; }
    LecturerNode* temp = lecturerHead;
    while (temp != NULL) {
        cout << temp->data.lecturerId << " | " << temp->data.fullName
             << " | " << temp->data.department << "\n";
        temp = temp->next;
    }
}

void updateLecturer() {
    string id; cout << "Enter Lecturer ID: "; cin >> id;
    LecturerNode* temp = searchLecturer(id);
    if (temp == NULL) { cout << "Lecturer not found.\n"; return; }
    cout << "Enter New Full Name: "; getline(cin >> ws, temp->data.fullName);
    cout << "Enter New Department: "; getline(cin, temp->data.department);
    cout << "Lecturer updated.\n";
}

void removeLecturer() {
    string id; cout << "Enter Lecturer ID: "; cin >> id;
    LecturerNode* temp = lecturerHead;
    LecturerNode* previous = NULL;
    while (temp != NULL && temp->data.lecturerId != id) {
        previous = temp; temp = temp->next;
    }
    if (temp == NULL) { cout << "Lecturer not found.\n"; return; }
    for (int i = 0; i < scheduleCount; i++) {
        if (timetable[i].lecturerId == id) {
            cout << "Cannot remove a lecturer assigned to a scheduled section.\n";
            return;
        }
    }
    for (int i = front; i <= rear; i++) {
        if (requestQueue[i].lecturerId == id) {
            cout << "Cannot remove a lecturer assigned to a pending request.\n";
            return;
        }
    }
    if (previous == NULL) lecturerHead = temp->next;
    else previous->next = temp->next;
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
    cout << "Enter Classroom ID: "; cin >> r.classroomId;
    if (searchClassroom(r.classroomId) != NULL) { cout << "Classroom ID already exists.\n"; return; }
    cout << "Enter Capacity: ";
    if (!(cin >> r.capacity) || r.capacity <= 0) {
        cout << "Capacity must be positive.\n"; cin.clear(); cin.ignore(10000, '\n'); return;
    }
    cout << "Enter Room Type: "; getline(cin >> ws, r.roomType);
    ClassroomNode* node = new ClassroomNode;
    node->data = r; node->next = NULL; node->prev = NULL;
    if (classroomHead == NULL) classroomHead = classroomTail = node;
    else {
        classroomTail->next = node;
        node->prev = classroomTail;
        classroomTail = node;
    }
    cout << "Classroom added.\n";
}

void displayClassroomsForward() {
    if (classroomHead == NULL) { cout << "No classrooms available.\n"; return; }
    ClassroomNode* temp = classroomHead;
    while (temp != NULL) {
        cout << temp->data.classroomId << " | Capacity: " << temp->data.capacity
             << " | Type: " << temp->data.roomType << "\n";
        temp = temp->next;
    }
}

void displayClassroomsBackward() {
    if (classroomTail == NULL) { cout << "No classrooms available.\n"; return; }
    ClassroomNode* temp = classroomTail;
    while (temp != NULL) {
        cout << temp->data.classroomId << " | Capacity: " << temp->data.capacity
             << " | Type: " << temp->data.roomType << "\n";
        temp = temp->prev;
    }
}

void updateClassroom() {
    string id; cout << "Enter Classroom ID: "; cin >> id;
    ClassroomNode* temp = searchClassroom(id);
    if (temp == NULL) { cout << "Classroom not found.\n"; return; }
    int capacity;
    cout << "Enter New Capacity: ";
    if (!(cin >> capacity) || capacity <= 0) {
        cout << "Capacity must be positive.\n"; cin.clear(); cin.ignore(10000, '\n'); return;
    }
    temp->data.capacity = capacity;
    cout << "Enter New Room Type: "; getline(cin >> ws, temp->data.roomType);
    cout << "Classroom updated.\n";
}

void removeClassroom() {
    string id; cout << "Enter Classroom ID: "; cin >> id;
    ClassroomNode* temp = searchClassroom(id);
    if (temp == NULL) { cout << "Classroom not found.\n"; return; }
    for (int i = 0; i < scheduleCount; i++) {
        if (timetable[i].classroomId == id) {
            cout << "Cannot remove a classroom used by a scheduled section.\n";
            return;
        }
    }
    for (int i = front; i <= rear; i++) {
        if (requestQueue[i].classroomId == id) {
            cout << "Cannot remove a classroom reserved by a pending request.\n";
            return;
        }
    }
    if (temp == classroomHead) classroomHead = temp->next;
    if (temp == classroomTail) classroomTail = temp->prev;
    if (temp->prev != NULL) temp->prev->next = temp->next;
    if (temp->next != NULL) temp->next->prev = temp->prev;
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
