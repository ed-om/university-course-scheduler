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

const int MAX_COURSES = 100;
const int MAX_REQUESTS = 100;
const int MAX_SECTIONS = 100;
const int MAX_SCHEDULE = 200;
const int MAX_PERIODS_PER_DAY = 8;

extern Course courses[MAX_COURSES];
extern int courseCount;
extern LecturerNode* lecturerHead;
extern ClassroomNode* classroomHead;
extern ScheduleEntry timetable[MAX_SCHEDULE];
extern int scheduleCount;
extern ScheduleEntry requestQueue[MAX_REQUESTS];
extern int front;
extern int rear;

extern ScheduleEntry vertices[MAX_SECTIONS];
extern int graph[MAX_SECTIONS][MAX_SECTIONS];
extern int sectionCount;

void clearConflictGraph(bool clearVertices);
bool addSectionVertex(ScheduleEntry entry);
void buildConflictGraph();
bool enqueueRequest(ScheduleEntry req);
bool addScheduleEntry(ScheduleEntry entry, bool recordHistory);
bool timeOverlaps(ScheduleEntry a, ScheduleEntry b);
bool scheduleIdExists(string id);

int findCourseIndexForScheduler(string code) {
    for (int i = 0; i < courseCount; i++)
        if (courses[i].courseCode == code) return i;
    return -1;
}

int vertexDegrees[MAX_SECTIONS];

void calculateVertexDegrees() {
    for (int i = 0; i < sectionCount; i++) {
        vertexDegrees[i] = 0;
        for (int j = 0; j < sectionCount; j++)
            if (graph[i][j] == 1) vertexDegrees[i]++;
    }
}

bool canPlaceSection(ScheduleEntry candidate) {
    if (candidate.scheduleId.empty() || candidate.courseCode.empty() ||
        candidate.groupId.empty() || candidate.lecturerId.empty() ||
        candidate.classroomId.empty()) return false;

    if (candidate.day < 1 || candidate.day > 5 ||
        candidate.startPeriod < 1 || candidate.durationPeriods < 1 ||
        candidate.startPeriod + candidate.durationPeriods - 1 > MAX_PERIODS_PER_DAY)
        return false;

    if (scheduleIdExists(candidate.scheduleId)) return false;

    int courseIndex = findCourseIndexForScheduler(candidate.courseCode);
    if (courseIndex == -1) return false;

    bool lecturerExists = false;
    LecturerNode* lecturer = lecturerHead;
    while (lecturer != NULL) {
        if (lecturer->data.lecturerId == candidate.lecturerId) lecturerExists = true;
        lecturer = lecturer->next;
    }
    if (!lecturerExists) return false;

    ClassroomNode* room = classroomHead;
    while (room != NULL && room->data.classroomId != candidate.classroomId)
        room = room->next;
    if (room == NULL || room->data.capacity < courses[courseIndex].expectedStudents)
        return false;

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

ClassroomNode* findAvailableClassroom(ScheduleEntry section, int day, int period) {
    int courseIndex = findCourseIndexForScheduler(section.courseCode);
    if (courseIndex == -1) return NULL;

    // A specified room is fixed; otherwise search the classroom list.
    ClassroomNode* room = classroomHead;
    if (!section.classroomId.empty()) {
        while (room != NULL && room->data.classroomId != section.classroomId)
            room = room->next;
        if (room == NULL || room->data.capacity < courses[courseIndex].expectedStudents)
            return NULL;
        ScheduleEntry candidate = section;
        candidate.day = day;
        candidate.startPeriod = period;
        return canPlaceSection(candidate) ? room : NULL;
    }

    while (room != NULL) {
        if (room->data.capacity >= courses[courseIndex].expectedStudents) {
            ScheduleEntry candidate = section;
            candidate.classroomId = room->data.classroomId;
            candidate.day = day;
            candidate.startPeriod = period;
            if (canPlaceSection(candidate)) return room;
        }
        room = room->next;
    }
    return NULL;
}

ScheduleEntry unscheduledEntries[MAX_REQUESTS];
int unscheduledCount = 0;

void generateTimetable() {
    if (front > rear) { cout << "There are no pending requests.\n"; return; }

    // Copy queue entries, then build the graph from the pending sections.
    ScheduleEntry pending[MAX_SECTIONS];
    int pendingCount = 0;
    for (int i = front; i <= rear && pendingCount < MAX_SECTIONS; i++)
        pending[pendingCount++] = requestQueue[i];

    front = 0;
    rear = -1;

    clearConflictGraph(true);
    for (int i = 0; i < pendingCount; i++) addSectionVertex(pending[i]);
    buildConflictGraph();
    calculateVertexDegrees();

    // Sort vertex indices by descending degree using bubble sort.
    int order[MAX_SECTIONS];
    for (int i = 0; i < sectionCount; i++) order[i] = i;
    for (int i = 0; i < sectionCount - 1; i++) {
        for (int j = 0; j < sectionCount - i - 1; j++) {
            if (vertexDegrees[order[j]] < vertexDegrees[order[j + 1]]) {
                int temp = order[j];
                order[j] = order[j + 1];
                order[j + 1] = temp;
            }
        }
    }

    unscheduledCount = 0;
    int scheduledCount = 0;

    for (int position = 0; position < sectionCount; position++) {
        ScheduleEntry section = vertices[order[position]];
        bool scheduled = false;

        int courseIndex = findCourseIndexForScheduler(section.courseCode);
        if (courseIndex != -1 && section.durationPeriods >= 1 &&
            section.durationPeriods <= MAX_PERIODS_PER_DAY &&
            !scheduleIdExists(section.scheduleId)) {

            int lastStart = MAX_PERIODS_PER_DAY - section.durationPeriods + 1;
            for (int day = 1; day <= 5 && !scheduled; day++) {
                for (int period = 1; period <= lastStart && !scheduled; period++) {
                    ClassroomNode* room = findAvailableClassroom(section, day, period);
                    if (room != NULL) {
                        ScheduleEntry candidate = section;
                        candidate.classroomId = room->data.classroomId;
                        candidate.day = day;
                        candidate.startPeriod = period;
                        if (canPlaceSection(candidate) && addScheduleEntry(candidate, true)) {
                            scheduled = true;
                            scheduledCount++;
                        }
                    }
                }
            }
        }

        if (!scheduled && unscheduledCount < MAX_REQUESTS) {
            unscheduledEntries[unscheduledCount++] = section;
            enqueueRequest(section);
        }
    }

    cout << "\nAutomatic scheduling complete.\n"
         << "Successfully scheduled: " << scheduledCount << "\n"
         << "Unscheduled: " << unscheduledCount << "\n";
}

void displayUnscheduledSections() {
    if (unscheduledCount == 0) {
        cout << "No unscheduled sections from the last scheduling run.\n";
        return;
    }
    cout << "\n--- UNSCHEDULED SECTIONS ---\n";
    for (int i = 0; i < unscheduledCount; i++)
        cout << unscheduledEntries[i].scheduleId << " | Course: "
             << unscheduledEntries[i].courseCode << " | Group: "
             << unscheduledEntries[i].groupId << "\n";
}

void searchScheduleById(string id) {
    // The final main program uses the BST directly for ID lookup.
    cout << "Use the BST searchSchedule() function to search ID " << id << ".\n";
}
