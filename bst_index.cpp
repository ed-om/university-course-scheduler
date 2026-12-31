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
    else
        cout << "Duplicate schedule ID: " << entry.scheduleId << "\n";
    return root;
}

BSTNode* searchSchedule(BSTNode* root, string scheduleId) {
    if (root == NULL || root->data.scheduleId == scheduleId) return root;
    if (scheduleId < root->data.scheduleId)
        return searchSchedule(root->left, scheduleId);
    return searchSchedule(root->right, scheduleId);
}

BSTNode* findMinimum(BSTNode* root) {
    if (root == NULL) return NULL;
    while (root->left != NULL) root = root->left;
    return root;
}

BSTNode* deleteSchedule(BSTNode* root, string scheduleId) {
    if (root == NULL) return NULL;
    if (scheduleId < root->data.scheduleId)
        root->left = deleteSchedule(root->left, scheduleId);
    else if (scheduleId > root->data.scheduleId)
        root->right = deleteSchedule(root->right, scheduleId);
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
        root->right = deleteSchedule(root->right, successor->data.scheduleId);
    }
    return root;
}

void displaySchedulesInOrder(BSTNode* root) {
    if (root == NULL) return;
    displaySchedulesInOrder(root->left);
    cout << root->data.scheduleId << "\n";
    displaySchedulesInOrder(root->right);
}

BSTNode* freeScheduleTree(BSTNode* root) {
    if (root == NULL) return NULL;
    freeScheduleTree(root->left);
    freeScheduleTree(root->right);
    delete root;
    return NULL;
}
