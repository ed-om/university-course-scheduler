#include <iostream>
#include <string>
using namespace std;

struct Course { string courseCode; string courseName; int creditHours; int expectedStudents; };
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
struct BSTNode { ScheduleEntry data; BSTNode* left; BSTNode* right; };

const int MAX_COURSES = 100;
const int MAX_SCHEDULE = 200;
const int MAX_REQUESTS = 100;
const int MAX_HISTORY = 100;
const int MAX_PERIODS_PER_DAY = 8;
const int ADD_ACTION = 1;
const int REMOVE_ACTION = 2;

extern Course courses[MAX_COURSES];
extern int courseCount;
extern LecturerNode* lecturerHead;
extern ClassroomNode* classroomHead;
extern BSTNode* scheduleRoot;
BSTNode* insertSchedule(BSTNode* root, ScheduleEntry entry);
BSTNode* deleteSchedule(BSTNode* root, string scheduleId);

ScheduleEntry timetable[MAX_SCHEDULE];
int scheduleCount = 0;
ScheduleEntry requestQueue[MAX_REQUESTS];
int front = 0;
int rear = -1;

struct Action { int actionType; ScheduleEntry entry; };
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
    if (a.day != b.day) return false;
    return a.startPeriod < b.startPeriod + b.durationPeriods &&
           b.startPeriod < a.startPeriod + a.durationPeriods;
}

bool scheduleIdExists(string id) {
    for (int i = 0; i < scheduleCount; i++)
        if (timetable[i].scheduleId == id) return true;
    return false;
}

bool checkScheduleConflict(ScheduleEntry proposed) {
    bool conflict = false;
    for (int i = 0; i < scheduleCount; i++) {
        if (timeOverlaps(timetable[i], proposed)) {
            if (timetable[i].lecturerId == proposed.lecturerId) {
                cout << "Lecturer " << proposed.lecturerId << " is already scheduled at this time.\n";
                conflict = true;
            }
            if (timetable[i].classroomId == proposed.classroomId) {
                cout << "Classroom " << proposed.classroomId << " is occupied at this time.\n";
                conflict = true;
            }
            if (timetable[i].groupId == proposed.groupId) {
                cout << "Student group " << proposed.groupId << " already has a class at this time.\n";
                conflict = true;
            }
        }
    }
    return conflict;
}

bool validScheduleResources(ScheduleEntry entry) {
    int courseIndex = -1;
    for (int i = 0; i < courseCount; i++)
        if (courses[i].courseCode == entry.courseCode) { courseIndex = i; break; }
    if (courseIndex == -1) { cout << "Course does not exist.\n"; return false; }

    bool lecturerFound = false;
    LecturerNode* l = lecturerHead;
    while (l != NULL) {
        if (l->data.lecturerId == entry.lecturerId) lecturerFound = true;
        l = l->next;
    }
    if (!lecturerFound) { cout << "Lecturer does not exist.\n"; return false; }

    ClassroomNode* room = classroomHead;
    while (room != NULL && room->data.classroomId != entry.classroomId) room = room->next;
    if (room == NULL) { cout << "Classroom does not exist.\n"; return false; }
    if (room->data.capacity < courses[courseIndex].expectedStudents) {
        cout << "Classroom capacity is insufficient.\n"; return false;
    }
    return true;
}

void pushHistory(int actionType, ScheduleEntry entry) {
    if (top == MAX_HISTORY - 1) {
        cout << "Undo history is full.\n"; return;
    }
    history[++top].actionType = actionType;
    history[top].entry = entry;
}

bool addScheduleEntry(ScheduleEntry entry, bool recordHistory = true) {
    if (scheduleCount >= MAX_SCHEDULE) { cout << "Timetable is full.\n"; return false; }
    if (entry.scheduleId.empty() || scheduleIdExists(entry.scheduleId)) {
        cout << "Empty or duplicate schedule ID.\n"; return false;
    }
    if (entry.day < 1 || entry.day > 5 || entry.startPeriod < 1 ||
        entry.durationPeriods < 1 ||
        entry.startPeriod + entry.durationPeriods - 1 > MAX_PERIODS_PER_DAY) {
        cout << "Invalid day or period range.\n"; return false;
    }
    if (entry.groupId.empty() || entry.courseCode.empty() ||
        entry.lecturerId.empty() || entry.classroomId.empty()) {
        cout << "Schedule entry is missing required information.\n"; return false;
    }
    if (!validScheduleResources(entry)) return false;
    if (checkScheduleConflict(entry)) { cout << "Schedule rejected due to conflict.\n"; return false; }

    timetable[scheduleCount++] = entry;
    scheduleRoot = insertSchedule(scheduleRoot, entry);
    if (recordHistory) pushHistory(ADD_ACTION, entry);
    cout << "Scheduled " << entry.scheduleId << ".\n";
    return true;
}

bool removeScheduleEntry(string id, bool recordHistory = true) {
    int foundIndex = -1;
    for (int i = 0; i < scheduleCount; i++)
        if (timetable[i].scheduleId == id) { foundIndex = i; break; }
    if (foundIndex == -1) { cout << "Schedule entry not found.\n"; return false; }

    ScheduleEntry removed = timetable[foundIndex];
    for (int i = foundIndex; i < scheduleCount - 1; i++) timetable[i] = timetable[i + 1];
    scheduleCount--;
    scheduleRoot = deleteSchedule(scheduleRoot, id);
    if (recordHistory) pushHistory(REMOVE_ACTION, removed);
    cout << "Removed schedule entry " << id << ".\n";
    return true;
}

void displayTimetable() {
    cout << "\n--- CURRENT UNIVERSITY TIMETABLE ---\n";
    if (scheduleCount == 0) { cout << "No classes currently scheduled.\n"; return; }
    for (int i = 0; i < scheduleCount; i++) {
        ScheduleEntry e = timetable[i];
        cout << e.scheduleId << " | Course: " << e.courseCode
             << " | Group: " << e.groupId << " | Lecturer: " << e.lecturerId
             << " | Room: " << e.classroomId << " | Day: " << getDayName(e.day)
             << " | Periods: " << e.startPeriod << "-"
             << e.startPeriod + e.durationPeriods - 1 << "\n";
    }
}

bool enqueueRequest(ScheduleEntry req) {
    if (rear == MAX_REQUESTS - 1) { cout << "Pending request queue is full.\n"; return false; }
    if (req.scheduleId.empty() || scheduleIdExists(req.scheduleId)) {
        cout << "Empty or already scheduled ID.\n"; return false;
    }
    for (int i = front; i <= rear; i++)
        if (requestQueue[i].scheduleId == req.scheduleId) { cout << "Duplicate pending ID.\n"; return false; }
    requestQueue[++rear] = req;
    cout << "Request added to queue.\n";
    return true;
}

bool dequeueRequest(ScheduleEntry& outRequest) {
    if (front > rear) return false;
    outRequest = requestQueue[front++];
    if (front > rear) { front = 0; rear = -1; }
    return true;
}

void addPendingRequest() {
    ScheduleEntry s;
    cout << "Schedule ID: "; cin >> s.scheduleId;
    cout << "Course code: "; cin >> s.courseCode;
    cout << "Group ID: "; cin >> s.groupId;
    cout << "Lecturer ID: "; cin >> s.lecturerId;
    cout << "Fixed classroom ID (enter - for any available room): "; cin >> s.classroomId;
    if (s.classroomId == "-") s.classroomId = "";
    cout << "Duration in periods: ";
    if (!(cin >> s.durationPeriods)) { cout << "Invalid duration.\n"; cin.clear(); cin.ignore(10000, '\n'); return; }
    s.day = 0; s.startPeriod = 0;
    if (s.durationPeriods < 1 || s.durationPeriods > MAX_PERIODS_PER_DAY) {
        cout << "Duration is outside the allowed range.\n"; return;
    }
    enqueueRequest(s);
}

void addManualTimetableEntry() {
    ScheduleEntry s;
    cout << "Schedule ID: "; cin >> s.scheduleId;
    cout << "Course code: "; cin >> s.courseCode;
    cout << "Group ID: "; cin >> s.groupId;
    cout << "Lecturer ID: "; cin >> s.lecturerId;
    cout << "Classroom ID: "; cin >> s.classroomId;
    cout << "Day (1=Mon ... 5=Fri): "; cin >> s.day;
    cout << "Starting period: "; cin >> s.startPeriod;
    cout << "Duration: "; cin >> s.durationPeriods;
    addScheduleEntry(s, true);
}

void undoLastAction() {
    if (top == -1) { cout << "Nothing to undo.\n"; return; }
    Action last = history[top--];
    if (last.actionType == ADD_ACTION) removeScheduleEntry(last.entry.scheduleId, false);
    else if (last.actionType == REMOVE_ACTION) addScheduleEntry(last.entry, false);
}

void removeScheduleFromMenu() {
    string id;
    cout << "Enter schedule ID to remove: ";
    cin >> id;
    removeScheduleEntry(id, true);
}
