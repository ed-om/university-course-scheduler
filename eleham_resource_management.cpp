
#include <iostream>
#include <string>
using namespace std;

struct Lecturer {
    string lecturerId;
    string fullName;
    string department;
};

struct LecturerNode {
    Lecturer data;
    LecturerNode* next;
};

LecturerNode* lecturerHead = NULL;

LecturerNode* searchLecturer(string id) {
    LecturerNode* temp = lecturerHead;

    while (temp != NULL) {
        if (temp->data.lecturerId == id)
            return temp;

        temp = temp->next;
    }

    return NULL;
}

void addLecturer() {
    Lecturer newLecturer;

    cout << "Enter Lecturer ID: ";
    cin >> newLecturer.lecturerId;

    if (searchLecturer(newLecturer.lecturerId) != NULL) {
        cout << "Lecturer ID already exists.\n";
        return;
    }

    cout << "Enter Full Name: ";
    getline(cin >> ws, newLecturer.fullName);

    cout << "Enter Department: ";
    getline(cin, newLecturer.department);

    LecturerNode* newNode = new LecturerNode;
    newNode->data = newLecturer;
    newNode->next = NULL;

    if (lecturerHead == NULL) {
        lecturerHead = newNode;
    } else {
        LecturerNode* temp = lecturerHead;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    cout << "Lecturer added successfully.\n";
}

void displayLecturers() {
    if (lecturerHead == NULL) {
        cout << "No lecturers available.\n";
        return;
    }

    LecturerNode* temp = lecturerHead;

    while (temp != NULL) {
        cout << "\nLecturer ID: " << temp->data.lecturerId;
        cout << "\nFull Name: " << temp->data.fullName;
        cout << "\nDepartment: " << temp->data.department << "\n";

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

    cout << "Lecturer updated successfully.\n";
}

void removeLecturer() {
    string id;

    cout << "Enter Lecturer ID: ";
    cin >> id;

    if (lecturerHead == NULL) {
        cout << "No lecturers available.\n";
        return;
    }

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

    if (prev == NULL) {
        lecturerHead = lecturerHead->next;
    } else {
        prev->next = temp->next;
    }

    delete temp;

    cout << "Lecturer removed successfully.\n";
}

void freeLecturers() {
    LecturerNode* temp;

    while (lecturerHead != NULL) {
        temp = lecturerHead;
        lecturerHead = lecturerHead->next;
        delete temp;
    }
}

struct Classroom {
    string classroomId;
    int capacity;
    string roomType;
};

struct ClassroomNode {
    Classroom data;
    ClassroomNode* next;
    ClassroomNode* prev;
};

ClassroomNode* classroomHead = NULL;
ClassroomNode* classroomTail = NULL;

ClassroomNode* searchClassroom(string id) {
    ClassroomNode* temp = classroomHead;

    while (temp != NULL) {
        if (temp->data.classroomId == id)
            return temp;

        temp = temp->next;
    }

    return NULL;
}

void addClassroom() {
    Classroom newClassroom;

    cout << "Enter Classroom ID: ";
    cin >> newClassroom.classroomId;

    if (searchClassroom(newClassroom.classroomId) != NULL) {
        cout << "Classroom ID already exists.\n";
        return;
    }

    cout << "Enter Capacity: ";
    cin >> newClassroom.capacity;

    if (newClassroom.capacity <= 0) {
        cout << "Capacity must be positive.\n";
        return;
    }

    cout << "Enter Room Type: ";
    getline(cin >> ws, newClassroom.roomType);

    ClassroomNode* newNode = new ClassroomNode;
    newNode->data = newClassroom;
    newNode->next = NULL;
    newNode->prev = NULL;

    if (classroomHead == NULL) {
        classroomHead = newNode;
        classroomTail = newNode;
    } else {
        classroomTail->next = newNode;
        newNode->prev = classroomTail;
        classroomTail = newNode;
    }

    cout << "Classroom added successfully.\n";
}

void displayClassroomsForward() {
    if (classroomHead == NULL) {
        cout << "No classrooms available.\n";
        return;
    }

    ClassroomNode* temp = classroomHead;

    while (temp != NULL) {
        cout << "\nClassroom ID: " << temp->data.classroomId;
        cout << "\nCapacity: " << temp->data.capacity;
        cout << "\nRoom Type: " << temp->data.roomType << "\n";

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
        cout << "\nClassroom ID: " << temp->data.classroomId;
        cout << "\nCapacity: " << temp->data.capacity;
        cout << "\nRoom Type: " << temp->data.roomType << "\n";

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

    cout << "Enter New Capacity: ";
    cin >> temp->data.capacity;

    if (temp->data.capacity <= 0) {
        cout << "Capacity must be positive.\n";
        return;
    }

    cout << "Enter New Room Type: ";
    getline(cin >> ws, temp->data.roomType);

    cout << "Classroom updated successfully.\n";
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

    if (temp == classroomHead) {
        classroomHead = temp->next;
    }

    if (temp == classroomTail) {
        classroomTail = temp->prev;
    }

    if (temp->prev != NULL) {
        temp->prev->next = temp->next;
    }

    if (temp->next != NULL) {
        temp->next->prev = temp->prev;
    }

    delete temp;

    cout << "Classroom removed successfully.\n";
}

void freeClassrooms() {
    ClassroomNode* temp;

    while (classroomHead != NULL) {
        temp = classroomHead;
        classroomHead = classroomHead->next;
        delete temp;
    }

    classroomTail = NULL;
}

// Main Menu

int main() {
    int choice;

    do {
        cout << "\n===== UNIVERSITY RESOURCE MANAGEMENT =====\n";
        cout << "1. Lecturer Management\n";
        cout << "2. Classroom Management\n";
        cout << "3. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        if (choice == 1) {
            int option;

            do {
                cout << "\n===== LECTURER MANAGEMENT =====\n";
                cout << "1. Add Lecturer\n";
                cout << "2. Search Lecturer\n";
                cout << "3. Update Lecturer\n";
                cout << "4. Remove Lecturer\n";
                cout << "5. Display Lecturers\n";
                cout << "6. Back\n";
                cout << "Enter Choice: ";
                cin >> option;

                switch (option) {
                    case 1:
                        addLecturer();
                        break;
                    case 2: {
                        string id;
                        cout << "Enter Lecturer ID: ";
                        cin >> id;

                        LecturerNode* result = searchLecturer(id);

                        if (result != NULL) {
                            cout << "Name: " << result->data.fullName << "\n";
                            cout << "Department: " << result->data.department << "\n";
                        } else {
                            cout << "Lecturer not found.\n";
                        }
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
                        break;
                    default:
                        cout << "Invalid choice.\n";
                }

            } while (option != 6);
        }

        else if (choice == 2) {
            int option;

            do {
                cout << "\n===== CLASSROOM MANAGEMENT =====\n";
                cout << "1. Add Classroom\n";
                cout << "2. Search Classroom\n";
                cout << "3. Update Classroom\n";
                cout << "4. Remove Classroom\n";
                cout << "5. Display Forward\n";
                cout << "6. Display Backward\n";
                cout << "7. Back\n";
                cout << "Enter Choice: ";
                cin >> option;

                switch (option) {
                    case 1:
                        addClassroom();
                        break;
                    case 2: {
                        string id;
                        cout << "Enter Classroom ID: ";
                        cin >> id;

                        ClassroomNode* result = searchClassroom(id);

                        if (result != NULL) {
                            cout << "Capacity: " << result->data.capacity << "\n";
                            cout << "Room Type: " << result->data.roomType << "\n";
                        } else {
                            cout << "Classroom not found.\n";
                        }
                        break;
                    }
                    case 3:
                        updateClassroom();
                        break;
                    case 4:
                        removeClassroom();
                        break;
                    case 5:
                        displayClassroomsForward();
                        break;
                    case 6:
                        displayClassroomsBackward();
                        break;
                    case 7:
                        break;
                    default:
                        cout << "Invalid choice.\n";
                }

            } while (option != 7);
        }

        else if (choice == 3) {
            freeLecturers();
            freeClassrooms();
            cout << "Program terminated.\n";
        }

        else {
            cout << "Invalid choice.\n";
        }

    } while (choice != 3);

    return 0;
}
