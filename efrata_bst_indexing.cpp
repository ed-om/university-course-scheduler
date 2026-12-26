
#include <iostream>
#include <string>
using namespace std;

// This structure must match the existing timetable module.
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

// BST node
struct BSTNode {
    ScheduleEntry data;
    BSTNode* left;
    BSTNode* right;
};

// Insert a schedule into the BST
BSTNode* insertSchedule(BSTNode* root, ScheduleEntry entry) {

    if (root == NULL) {
        BSTNode* newNode = new BSTNode;
        newNode->data = entry;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }

    if (entry.scheduleId < root->data.scheduleId) {
        root->left = insertSchedule(root->left, entry);
    }
    else if (entry.scheduleId > root->data.scheduleId) {
        root->right = insertSchedule(root->right, entry);
    }
    else {
        cout << "Duplicate schedule ID: "
             << entry.scheduleId << endl;
    }

    return root;
}

// Search for a schedule by ID
BSTNode* searchSchedule(BSTNode* root, string scheduleId) {

    if (root == NULL ||
        root->data.scheduleId == scheduleId) {
        return root;
    }

    if (scheduleId < root->data.scheduleId) {
        return searchSchedule(root->left, scheduleId);
    }

    return searchSchedule(root->right, scheduleId);
}

// Find the smallest schedule ID
BSTNode* findMinimum(BSTNode* root) {

    if (root == NULL) {
        return NULL;
    }

    while (root->left != NULL) {
        root = root->left;
    }

    return root;
}

// Delete a schedule from the BST
BSTNode* deleteSchedule(BSTNode* root, string scheduleId) {

    if (root == NULL) {
        return NULL;
    }

    if (scheduleId < root->data.scheduleId) {
        root->left = deleteSchedule(root->left, scheduleId);
    }
    else if (scheduleId > root->data.scheduleId) {
        root->right = deleteSchedule(root->right, scheduleId);
    }
    else {

        // Case 1: No children
        if (root->left == NULL && root->right == NULL) {
            delete root;
            return NULL;
        }

        // Case 2: One child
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

        // Case 3: Two children
        BSTNode* successor = findMinimum(root->right);

        root->data = successor->data;

        root->right = deleteSchedule(
            root->right,
            successor->data.scheduleId
        );
    }

    return root;
}

// Display schedules in ascending ID order
void displaySchedulesInOrder(BSTNode* root) {

    if (root == NULL) {
        return;
    }

    displaySchedulesInOrder(root->left);

    cout << root->data.scheduleId << endl;

    displaySchedulesInOrder(root->right);
}

// Free all allocated BST nodes
BSTNode* freeScheduleTree(BSTNode* root) {

    if (root == NULL) {
        return NULL;
    }

    freeScheduleTree(root->left);
    freeScheduleTree(root->right);

    delete root;

    return NULL;
}
