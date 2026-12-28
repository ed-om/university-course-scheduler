#include <iostream>
#include <string>

using namespace std;

// ============================================================================
// 02 / SHARED CONTRACT (Exact structures from Phase 2 Guide)
// ============================================================================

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

bool timeOverlaps(ScheduleEntry a, ScheduleEntry b) {
    if (a.day != b.day) return false;
    return a.startPeriod < b.startPeriod + b.durationPeriods &&
           b.startPeriod < a.startPeriod + a.durationPeriods;
}

// ============================================================================
// 04 / FIKIRTE - CONFLICT GRAPH AND ANALYSIS
// ============================================================================

const int MAX_SECTIONS = 100;

ScheduleEntry vertices[MAX_SECTIONS];
int graph[MAX_SECTIONS][MAX_SECTIONS];
int sectionCount = 0;

// Reset the adjacency matrix and/or vertex list
void clearConflictGraph(bool clearVertices = false) {
    for (int i = 0; i < MAX_SECTIONS; i++) {
        for (int j = 0; j < MAX_SECTIONS; j++) {
            graph[i][j] = 0;
        }
    }
    if (clearVertices) {
        sectionCount = 0;
    }
}

// Helper to add a proposed section vertex safely (checks full & duplicate IDs)
bool addSectionVertex(ScheduleEntry entry) {
    if (sectionCount >= MAX_SECTIONS) {
        cout << "Error: Maximum section capacity (" << MAX_SECTIONS << ") reached.\n";
        return false;
    }
    if (entry.scheduleId.empty()) {
        cout << "Error: Cannot add section with empty scheduleId.\n";
        return false;
    }
    for (int i = 0; i < sectionCount; i++) {
        if (vertices[i].scheduleId == entry.scheduleId) {
            cout << "Error: Duplicate scheduleId '" << entry.scheduleId << "' rejected.\n";
            return false;
        }
    }
    vertices[sectionCount] = entry;
    sectionCount++;
    return true;
}

// Helper to check if two sections share a limited resource
bool hasResourceConflict(const ScheduleEntry& a, const ScheduleEntry& b) {
    if (!a.lecturerId.empty() && a.lecturerId == b.lecturerId) {
        return true;
    }
    if (!a.groupId.empty() && a.groupId == b.groupId) {
        return true;
    }
    if (!a.classroomId.empty() && !b.classroomId.empty() && a.classroomId == b.classroomId) {
        return true;
    }
    return false;
}

// Required: Add an undirected edge between vertex a and vertex b
void addConflictEdge(int a, int b) {
    if (a < 0 || a >= sectionCount || b < 0 || b >= sectionCount) {
        cout << "Warning: Invalid vertex index (" << a << ", " << b << "). Edge ignored.\n";
        return;
    }
    if (a == b) {
        cout << "Warning: Self-edge at index " << a << " (" << vertices[a].scheduleId << ") ignored.\n";
        return;
    }
    graph[a][b] = 1;
    graph[b][a] = 1;
}

// Required: Build the undirected conflict graph from vertices[0..sectionCount-1]
void buildConflictGraph() {
    clearConflictGraph(false);

    if (sectionCount == 0) {
        cout << "Notice: No course sections available to build the conflict graph.\n";
        return;
    }

    for (int i = 0; i < sectionCount; i++) {
        for (int j = i + 1; j < sectionCount; j++) {
            if (hasResourceConflict(vertices[i], vertices[j])) {
                addConflictEdge(i, j);
            }
        }
    }
}

// Required: Display each vertex (by scheduleId) and its adjacent scheduleIds
void displayConflictGraph() {
    if (sectionCount == 0) {
        cout << "Conflict graph is empty.\n";
        return;
    }

    cout << "\n--- Conflict Graph Adjacency List (from Matrix) ---\n";
    for (int i = 0; i < sectionCount; i++) {
        cout << "[" << i << "] " << vertices[i].scheduleId
             << " (" << vertices[i].courseCode << ") -> ";
        bool hasNeighbor = false;
        for (int j = 0; j < sectionCount; j++) {
            if (graph[i][j] == 1) {
                if (hasNeighbor) {
                    cout << ", ";
                }
                cout << vertices[j].scheduleId;
                hasNeighbor = true;
            }
        }
        if (!hasNeighbor) {
            cout << "None";
        }
        cout << "\n";
    }
}

// Required: Print each conflicting pair once (i < j) and show the shared resource(s)
void displayConflictPairs() {
    if (sectionCount == 0) {
        cout << "Conflict graph is empty. No pairs to display.\n";
        return;
    }

    cout << "\n--- Conflict Pairs (i < j) ---\n";
    bool anyConflict = false;

    for (int i = 0; i < sectionCount; i++) {
        for (int j = i + 1; j < sectionCount; j++) {
            if (graph[i][j] == 1) {
                anyConflict = true;
                cout << vertices[i].scheduleId << " <-> " << vertices[j].scheduleId << " | Shared: ";

                bool printedReason = false;
                if (!vertices[i].lecturerId.empty() && vertices[i].lecturerId == vertices[j].lecturerId) {
                    cout << "Lecturer (" << vertices[i].lecturerId << ")";
                    printedReason = true;
                }
                if (!vertices[i].groupId.empty() && vertices[i].groupId == vertices[j].groupId) {
                    if (printedReason) cout << ", ";
                    cout << "Group (" << vertices[i].groupId << ")";
                    printedReason = true;
                }
                if (!vertices[i].classroomId.empty() && !vertices[j].classroomId.empty() &&
                    vertices[i].classroomId == vertices[j].classroomId) {
                    if (printedReason) cout << ", ";
                    cout << "Classroom (" << vertices[i].classroomId << ")";
                    printedReason = true;
                }
                if (!printedReason) {
                    cout << "Manual edge";
                }
                cout << "\n";
            }
        }
    }

    if (!anyConflict) {
        cout << "No conflict pairs found.\n";
    }
}

// Required: BFS using a manual array-based queue
void breadthFirstSearch(int start) {
    if (sectionCount == 0) {
        cout << "Error: Graph is empty. Cannot run BFS.\n";
        return;
    }
    if (start < 0 || start >= sectionCount) {
        cout << "Error: Invalid start index " << start << " for BFS.\n";
        return;
    }

    bool visited[MAX_SECTIONS];
    for (int i = 0; i < sectionCount; i++) {
        visited[i] = false;
    }

    int queueArr[MAX_SECTIONS];
    int front = 0;
    int rear = 0;

    visited[start] = true;
    queueArr[rear++] = start;

    cout << "BFS from [" << start << "] " << vertices[start].scheduleId << ": ";
    while (front < rear) {
        int current = queueArr[front++];
        cout << vertices[current].scheduleId << " ";

        for (int neighbor = 0; neighbor < sectionCount; neighbor++) {
            if (graph[current][neighbor] == 1 && !visited[neighbor]) {
                visited[neighbor] = true;
                if (rear < MAX_SECTIONS) {
                    queueArr[rear++] = neighbor;
                }
            }
        }
    }
    cout << "\n";
}

// Recursive DFS helper using visited array (class approach)
void dfsHelper(int current, bool visited[]) {
    visited[current] = true;
    cout << vertices[current].scheduleId << " ";

    for (int neighbor = 0; neighbor < sectionCount; neighbor++) {
        if (graph[current][neighbor] == 1 && !visited[neighbor]) {
            dfsHelper(neighbor, visited);
        }
    }
}

// Required: DFS starting from a valid vertex index
void depthFirstSearch(int start) {
    if (sectionCount == 0) {
        cout << "Error: Graph is empty. Cannot run DFS.\n";
        return;
    }
    if (start < 0 || start >= sectionCount) {
        cout << "Error: Invalid start index " << start << " for DFS.\n";
        return;
    }

    bool visited[MAX_SECTIONS];
    for (int i = 0; i < sectionCount; i++) {
        visited[i] = false;
    }

    cout << "DFS from [" << start << "] " << vertices[start].scheduleId << ": ";
    dfsHelper(start, visited);
    cout << "\n";
}

// Helper to verify undirected matrix symmetry and zero diagonal (no self-edges)
bool verifyMatrixProperties() {
    for (int i = 0; i < sectionCount; i++) {
        if (graph[i][i] != 0) {
            cout << "Verification Failed: Self-edge detected at diagonal [" << i << "][" << i << "].\n";
            return false;
        }
        for (int j = i + 1; j < sectionCount; j++) {
            if (graph[i][j] != graph[j][i]) {
                cout << "Verification Failed: Matrix not symmetric at (" << i << ", " << j << ").\n";
                return false;
            }
        }
    }
    cout << "Verification Passed: Matrix is symmetric and contains no self-edges.\n";
    return true;
}

// Helper to traverse all connected components using DFS (for disconnected graphs)
void traverseAllComponents() {
    if (sectionCount == 0) {
        cout << "Graph is empty. No components to traverse.\n";
        return;
    }

    bool visited[MAX_SECTIONS];
    for (int i = 0; i < sectionCount; i++) {
        visited[i] = false;
    }

    int componentNum = 0;
    cout << "\n--- Full-Graph Component Traversal (DFS) ---\n";
    for (int i = 0; i < sectionCount; i++) {
        if (!visited[i]) {
            componentNum++;
            cout << "Component " << componentNum << ": ";
            dfsHelper(i, visited);
            cout << "\n";
        }
    }
}

// ============================================================================
// TEMPORARY TEST MAIN() - Remove during final integration
// ============================================================================

ScheduleEntry makeTestSection(string id, string course, string group, string lecturer, string room) {
    ScheduleEntry s;
    s.scheduleId = id;
    s.courseCode = course;
    s.groupId = group;
    s.lecturerId = lecturer;
    s.classroomId = room;
    s.day = 0;
    s.startPeriod = 0;
    s.durationPeriods = 2;
    return s;
}

void runConnectedGraphTests() {
    cout << "====================================================\n";
    cout << "TEST 1: CONNECTED GRAPH & VALIDATION TESTS\n";
    cout << "====================================================\n";

    clearConflictGraph(true);

    // 0-1 share lecturer LEC-01; 1-2 share group GRP-B; 2-3 share fixed room R-101
    addSectionVertex(makeTestSection("SEC101", "CS201", "GRP-A", "LEC-01", ""));
    addSectionVertex(makeTestSection("SEC102", "CS202", "GRP-B", "LEC-01", ""));
    addSectionVertex(makeTestSection("SEC103", "CS203", "GRP-B", "LEC-02", "R-101"));
    addSectionVertex(makeTestSection("SEC104", "CS204", "GRP-C", "LEC-03", "R-101"));

    // Test duplicate ID rejection
    addSectionVertex(makeTestSection("SEC101", "CS299", "GRP-Z", "LEC-99", ""));

    buildConflictGraph();

    // Test invalid edge calls (self-edge and out-of-bounds)
    addConflictEdge(0, 0);
    addConflictEdge(-1, 2);
    addConflictEdge(1, 10);

    verifyMatrixProperties();
    displayConflictGraph();
    displayConflictPairs();

    cout << "\n--- Traversal Tests (Connected) ---\n";
    breadthFirstSearch(0);
    depthFirstSearch(0);
    breadthFirstSearch(-1);
    depthFirstSearch(4);
}

void runDisconnectedGraphTests() {
    cout << "\n====================================================\n";
    cout << "TEST 2: DISCONNECTED GRAPH & MULTI-COMPONENT TESTS\n";
    cout << "====================================================\n";

    clearConflictGraph(true);

    // Component 1: SEC201 - SEC202 (shared group GRP-1)
    addSectionVertex(makeTestSection("SEC201", "MATH101", "GRP-1", "LEC-10", ""));
    addSectionVertex(makeTestSection("SEC202", "PHYS101", "GRP-1", "LEC-11", ""));

    // Component 2: SEC203 - SEC204 (shared lecturer LEC-12)
    addSectionVertex(makeTestSection("SEC203", "ENG101", "GRP-2", "LEC-12", ""));
    addSectionVertex(makeTestSection("SEC204", "HIST101", "GRP-3", "LEC-12", ""));

    // Component 3: SEC205 (isolated vertex)
    addSectionVertex(makeTestSection("SEC205", "ART101", "GRP-4", "LEC-13", ""));

    buildConflictGraph();
    verifyMatrixProperties();
    displayConflictGraph();
    displayConflictPairs();

    cout << "\n--- Traversal Tests (Disconnected Components) ---\n";
    breadthFirstSearch(0);
    depthFirstSearch(0);
    breadthFirstSearch(2);
    depthFirstSearch(4);

    traverseAllComponents();
}

int main() {
    runConnectedGraphTests();
    runDisconnectedGraphTests();
    return 0;
}