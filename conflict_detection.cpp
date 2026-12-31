#include <iostream>
#include <string>
using namespace std;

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

const int MAX_SECTIONS = 100;
ScheduleEntry vertices[MAX_SECTIONS];
int graph[MAX_SECTIONS][MAX_SECTIONS];
int sectionCount = 0;

void clearConflictGraph(bool clearVertices) {
    for (int i = 0; i < MAX_SECTIONS; i++)
        for (int j = 0; j < MAX_SECTIONS; j++)
            graph[i][j] = 0;
    if (clearVertices) sectionCount = 0;
}

bool addSectionVertex(ScheduleEntry entry) {
    if (sectionCount >= MAX_SECTIONS || entry.scheduleId.empty()) return false;
    for (int i = 0; i < sectionCount; i++)
        if (vertices[i].scheduleId == entry.scheduleId) return false;
    vertices[sectionCount++] = entry;
    return true;
}

bool hasResourceConflict(const ScheduleEntry& a, const ScheduleEntry& b) {
    if (!a.lecturerId.empty() && a.lecturerId == b.lecturerId) return true;
    if (!a.groupId.empty() && a.groupId == b.groupId) return true;
    if (!a.classroomId.empty() && !b.classroomId.empty() &&
        a.classroomId == b.classroomId) return true;
    return false;
}

void addConflictEdge(int a, int b) {
    if (a < 0 || a >= sectionCount || b < 0 || b >= sectionCount || a == b) return;
    graph[a][b] = 1;
    graph[b][a] = 1;
}

void buildConflictGraph() {
    clearConflictGraph(false);
    for (int i = 0; i < sectionCount; i++)
        for (int j = i + 1; j < sectionCount; j++)
            if (hasResourceConflict(vertices[i], vertices[j])) addConflictEdge(i, j);
}

void displayConflictGraph() {
    if (sectionCount == 0) { cout << "Conflict graph is empty.\n"; return; }
    cout << "\n--- Conflict Graph ---\n";
    for (int i = 0; i < sectionCount; i++) {
        cout << vertices[i].scheduleId << " -> ";
        bool hasNeighbor = false;
        for (int j = 0; j < sectionCount; j++) {
            if (graph[i][j] == 1) {
                if (hasNeighbor) cout << ", ";
                cout << vertices[j].scheduleId;
                hasNeighbor = true;
            }
        }
        if (!hasNeighbor) cout << "None";
        cout << "\n";
    }
}

void displayConflictPairs() {
    bool anyConflict = false;
    cout << "\n--- Conflict Pairs ---\n";
    for (int i = 0; i < sectionCount; i++) {
        for (int j = i + 1; j < sectionCount; j++) {
            if (graph[i][j] == 1) {
                anyConflict = true;
                cout << vertices[i].scheduleId << " <-> "
                     << vertices[j].scheduleId << " | Shared: ";
                bool printed = false;
                if (!vertices[i].lecturerId.empty() && vertices[i].lecturerId == vertices[j].lecturerId) {
                    cout << "Lecturer " << vertices[i].lecturerId;
                    printed = true;
                }
                if (!vertices[i].groupId.empty() && vertices[i].groupId == vertices[j].groupId) {
                    if (printed) cout << ", ";
                    cout << "Group " << vertices[i].groupId;
                    printed = true;
                }
                if (!vertices[i].classroomId.empty() && vertices[i].classroomId == vertices[j].classroomId) {
                    if (printed) cout << ", ";
                    cout << "Classroom " << vertices[i].classroomId;
                }
                cout << "\n";
            }
        }
    }
    if (!anyConflict) cout << "No conflict pairs found.\n";
}

void breadthFirstSearch(int start) {
    if (sectionCount == 0 || start < 0 || start >= sectionCount) {
        cout << "Invalid starting vertex or empty graph.\n"; return;
    }
    bool visited[MAX_SECTIONS] = {false};
    int queueArr[MAX_SECTIONS];
    int front = 0, rear = 0;
    visited[start] = true;
    queueArr[rear++] = start;
    cout << "BFS: ";
    while (front < rear) {
        int current = queueArr[front++];
        cout << vertices[current].scheduleId << " ";
        for (int i = 0; i < sectionCount; i++) {
            if (graph[current][i] == 1 && !visited[i]) {
                visited[i] = true;
                queueArr[rear++] = i;
            }
        }
    }
    cout << "\n";
}

void dfsHelper(int current, bool visited[]) {
    visited[current] = true;
    cout << vertices[current].scheduleId << " ";
    for (int i = 0; i < sectionCount; i++)
        if (graph[current][i] == 1 && !visited[i]) dfsHelper(i, visited);
}

void depthFirstSearch(int start) {
    if (sectionCount == 0 || start < 0 || start >= sectionCount) {
        cout << "Invalid starting vertex or empty graph.\n"; return;
    }
    bool visited[MAX_SECTIONS] = {false};
    cout << "DFS: ";
    dfsHelper(start, visited);
    cout << "\n";
}