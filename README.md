
# University Course Scheduling & Conflict Detection System

A C++ Data Structures and Algorithms (DSA) project designed to manage university academic resources, detect timetable conflicts, and automatically generate valid course schedules.

## Overview

The University Course Scheduling & Conflict Detection System aims to simplify the process of organizing university courses, students, lecturers, classrooms, and class schedules.

The system uses fundamental data structures and algorithms to manage academic records, identify scheduling conflicts, search and sort information, and generate valid timetables while considering resource availability and scheduling constraints.

The project is being developed as part of our Data Structures and Algorithms course.

## Main Objectives

- Manage university courses, students, lecturers, and classrooms.
- Organize and manage available time slots.
- Detect conflicts involving courses, lecturers, classrooms, and student groups.
- Automatically generate valid university timetables.
- Find alternative schedules when scheduling conflicts occur.
- Search, sort, save, and retrieve academic and timetable information.

## Planned Features

### 1. Academic Records Management
- Register, update, search, and remove courses.
- Register and manage student records.
- Manage course enrollment and student groups.
- Search and sort academic records using different attributes.

### 2. Resource Management
- Register and manage lecturers.
- Register and manage classrooms.
- Store classroom capacities and room information.
- Manage lecturer availability.

### 3. Timetable Management
- Add, update, and remove scheduled classes.
- Display complete university timetables.
- View schedules by course, lecturer, classroom, or student group.
- Manage pending scheduling requests.
- Undo previous scheduling operations.

### 4. Conflict Detection
- Detect overlapping courses assigned to the same student group.
- Detect lecturers assigned to multiple classes at the same time.
- Detect classrooms assigned to multiple classes simultaneously.
- Identify classroom capacity violations.
- Generate reports describing detected conflicts.

### 5. Automatic Timetable Generation
- Generate valid timetables automatically.
- Use graph representation to model scheduling conflicts.
- Apply graph coloring and backtracking algorithms.
- Search for alternative schedules when conflicts occur.

### 6. Searching, Sorting, and Data Persistence
- Search academic records using linear and binary search.
- Sort records using different sorting algorithms.
- Organize records using appropriate data structures.
- Save and load timetable information using C++ file handling.

## Data Structures and Algorithms

The project incorporates the following concepts studied in our DSA course:

| Data Structure / Algorithm | Intended Application |
|---|---|
| Arrays | Academic records and timetable storage |
| Linear Search | Searching unsorted records |
| Binary Search | Searching sorted records |
| Bubble Sort | Sorting academic records |
| Insertion Sort | Sorting academic records |
| Selection Sort | Sorting academic records |
| Singly Linked Lists | Lecturer management |
| Doubly Linked Lists | Classroom management |
| Circular Linked Lists | Additional scheduling operations |
| Stacks | Undo functionality and action history |
| Queues | Pending scheduling requests |
| Binary Search Trees | Efficient record organization and searching |
| Graphs | Representing scheduling conflicts |
| Adjacency Lists | Graph representation |
| Depth-First Search (DFS) | Exploring alternative schedules |
| Graph Coloring | Assigning non-conflicting time slots |
| Backtracking | Generating valid timetables |
| Priority Queues | Processing scheduling requests based on priority |
| Recursion | Exploring scheduling possibilities |
| File Handling | Saving and loading system data |

## Technologies

- **Programming Language:** C++
- **Version Control:** Git
- **Collaboration:** GitHub
- **Development Approach:** Modular programming

## Project Structure

The project is being developed in separate modules to support collaboration and simplify integration.

```text
university-course-scheduler/
│
├── main.cpp
│
├── academic_records.cpp
├── resource_management.cpp
├── timetable_manager.cpp
│
├── conflict_detection.cpp
├── scheduling_engine.cpp
│
├── file_manager.cpp
│
├── README.md
└── .gitignore
```

Additional source files may be introduced as development progresses.

## Development Workflow

The project uses a feature-branch workflow.

The `main` branch contains the stable version of the project. Each module is developed independently in its corresponding feature branch.

Current module branches:

- `feature/academic-records`
- `feature/resource-management`
- `feature/timetable-management`

Completed modules will be reviewed and integrated into the main project through pull requests.

## Project Status

<details>
<summary>Development progress</summary>

- [ ] Academic records management
- [ ] Lecturer and classroom management
- [ ] Basic timetable management
- [ ] Conflict detection
- [ ] Binary Search Tree implementation
- [ ] Graph representation and adjacency lists
- [ ] DFS and alternative schedule search
- [ ] Automatic timetable generation
- [ ] Graph coloring and backtracking
- [ ] Priority queue implementation
- [ ] File handling
- [ ] System integration and testing

</details>

## Academic Context

This project is developed as a group assignment for the Data Structures and Algorithms course.

**Project:** University Course Scheduling & Conflict Detection System  
**Language:** C++  
**Course:** Data Structures and Algorithms

---
