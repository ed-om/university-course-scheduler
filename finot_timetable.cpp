#include <iostream>
#include <string>
using namespace std;
 
struct ScheduleEntry{
 string scheduleId;
 string courseCode;
 string groupId;
 string lecturerId;
 string classroomId;
 int day;
 int startPeriod;
 int durationPeriods;

};

const int MAX_SCHEDULE =200;
ScheduleEntry timetable[MAX_SCHEDULE];
int scheduleCount=0;
 
const int MAX_REQUESTS=100;
ScheduleEntry requestQueue[MAX_REQUESTS];
int front=0;
int rear=-1;
const int MAX_HISTORY=100;
const int ADD_ACTION=1;
const int REMOVE_ACTION=2;

struct Action{
  int actionType;
  ScheduleEntry entry;
};

Action history[MAX_HISTORY];
int top=-1;

string getDayName(int day){
 switch (day){
  case 1: return "Monday";
  case 2: return "Tuesday";
  case 3: return "Wednesday";
  case 4: return "Thursday";
  case 5: return "Friday";
  default: return "Invalid Day";
 }
}
void pushHistory(int actionType, ScheduleEntry entry){
  if(top==MAX_HISTORY-1){
    cout<<"Error: undo history stack is full. Action not recorded in history.\n";
    return;
  }
  top++;
  history[top].actionType = actionType;
  history[top].entry=entry;
}

bool timeOverlaps(ScheduleEntry a, ScheduleEntry b){
  if(a.day !=b.day) return false;
  return a.startPeriod < b.startPeriod +b.durationPeriods && b.startPeriod < a.startPeriod + a.durationPeriods;
}

bool checkScheduleConflict(ScheduleEntry proposed){
  bool hasConflict = false;
  for(int i=0 ; i< scheduleCount; i++){
    if(timeOverlaps(timetable[i],proposed)){
      if(timetable[i].lecturerId == proposed.lecturerId){
        cout<<"Lecturer "<< proposed.lecturerId <<" is already scheduled ("<< timetable[i].scheduleId<<") at this time.\n"; 
        hasConflict = true;
      }
      if (timetable[i].classroomId == proposed.classroomId){
        cout<<"classroom "<< proposed.classroomId<<" is already occupied (" << timetable[i].scheduleId << ") at this time.\n";
          hasConflict = true;
      }
      if (timetable[i].groupId == proposed.groupId) {
        cout<<"Student group " << proposed.groupId << " already has a class (" << timetable[i].scheduleId <<") at this time.\n";
        hasConflict = true;
      }
    }
  }
  return hasConflict;
}

bool addScheduleEntry(ScheduleEntry entry, bool recordHistory = true){

  if(scheduleCount >= MAX_SCHEDULE){
    cout << " Timetable is full." << entry.scheduleId << "\n";
    return false;
  }

  if (entry.day <1 || entry.day > 5){
    cout<<" Invalid day (" << entry.day <<"). Must be 1 (Mon) to 5 (Fri).\n";
    return false;
  }
  if (entry.startPeriod <= 0 || entry.durationPeriods <= 0){
    cout<<" Start period and duration must be positive integers.\n";
   return false; 
  }

  for(int i = 0; i<scheduleCount;i++){
    if(timetable[i].scheduleId == entry.scheduleId){
      cout<<"Duplicate scheduleId:" <<entry.scheduleId << "already exists.\n";
      return false;
    }
  }

  if (checkScheduleConflict(entry)){
    cout<<"Could not schedule " << entry.scheduleId << "due to conflicts.\n";
    return false;
  }
timetable[scheduleCount] = entry;
scheduleCount++;
cout<<"Scheduled " << entry.scheduleId << "(" << entry.courseCode << ").\n";

if (recordHistory){
  pushHistory(ADD_ACTION,entry);
}
return true;
}

bool removeScheduleEntry(string scheduleId, bool recordHistory = true ){
  int foundIndex = -1;
  for (int i=0; i< scheduleCount; i++){
    if(timetable[i].scheduleId == scheduleId){
      foundIndex = i;
      break;
    }
  }
  if (foundIndex == -1 ){
    cout<< " Schedule entry " << scheduleId << "not found.\n";
    return false;
  }
  ScheduleEntry removedEntry = timetable[foundIndex];
  
  for(int i = foundIndex; i < scheduleCount -1; i++){
    timetable[i] = timetable[i+1];
  }
  scheduleCount--;
  cout << " Removed schedule entry " << scheduleId <<".\n";
  if(recordHistory){
    pushHistory(REMOVE_ACTION,removedEntry);
  }
  return true;
}

void displayTimetable(){
  cout << "\n--- CURRENT UNIVERSITY TIMETABLE (1=Mon, 2=Tue, 3=Wed, 4=Thu, 5=Fri) ---\n";
  if (scheduleCount == 0){
    cout << "No classes currently scheduled.\n";
    return;
  }
  for(int i=0; i< scheduleCount; i++) {
    ScheduleEntry e = timetable[i];
    int endPeriod = e. startPeriod + e.durationPeriods -1;
    cout<< e.scheduleId << " | Course: " << e.courseCode
        << " | Group: " << e.groupId
        << " | Lecturer: " << e.lecturerId
        << " | Room: " << e.classroomId
        << " | Day: " << e.day << " (" <<getDayName(e.day) << ")"
        << " | Periods: " << e.startPeriod << "-" <<endPeriod
        << " | (Duration: " << e.durationPeriods << ")\n";
  }
  cout<<"---------------------------------------------------\n";

}

void searchScheduleByCourse(string courseCode){
cout<<" \n--- SEARCH RESULTS FOR COURSE: " << courseCode << " --\n";
bool found = false;
for(int i=0 ; i< scheduleCount; i++){
  if (timetable[i].courseCode == courseCode ){
    ScheduleEntry e = timetable[i];
    int endperiod = e.startPeriod + e.durationPeriods -1;
    cout << e.scheduleId << " | Group: " << e.groupId
         << " | Lecturer: " << e.lecturerId
         << " | Room: " <<e.classroomId
         << " | Day " << e.day << " (" << getDayName(e.day) << ")"
         << " | Periods: " << e.startPeriod << "-"<< endperiod << "\n";
         found = true;
  }
}
if (!found){
  cout<< "No timetable entries found for course " << courseCode << ".\n";
}

}

bool enqueueRequest(ScheduleEntry req){
  if( rear == MAX_REQUESTS - 1) {
    cout << " Pending request queue is full. Cannot enqueue " << req.scheduleId << ".\n";
    return false;
  }
  rear++;
  requestQueue[rear] = req;
  cout << " Enqueued request " << req.scheduleId << " (" << req.courseCode << ").\n";
  return true;
}

bool dequeueRequest(ScheduleEntry &outReq){
  if( front > rear){
    cout<<" Pending request queue is empty.\n";
    return false;
  }
  outReq = requestQueue[front];
  front++;
   
  if(front > rear){
    front = 0;
    rear = -1;
  }
  return true;
}

void processNextRequest(){
  ScheduleEntry nextReq;
  if (!dequeueRequest(nextReq)){
    return;
  }
  cout << "Processing request " << nextReq.scheduleId << " --\n";
  addScheduleEntry(nextReq, true);
}

void undoLastAction(){
  if (top == -1){
    cout << " Nothing to undo; history stack is empty.\n";
    return;
  }
Action lastAction = history[top];
top--;

cout << " Reversing last action on " << lastAction.entry.scheduleId <<"...\n";
 if( lastAction.actionType == ADD_ACTION ){
  removeScheduleEntry(lastAction.entry.scheduleId, false);
 } else if (lastAction.actionType == REMOVE_ACTION){
  if (!addScheduleEntry(lastAction.entry,false)){
    cout << " Could not restore " << lastAction.entry.scheduleId
         << " because a conflicting entry was added after it was removed.\n";
  }
 }

}

int main(){
  cout << "=== 1. TESTING VALID & DISPLAY ==\n";
  ScheduleEntry s1 ={ "SCH-01", "CS201", "SE-2A", "LEC-01" ,"R-101", 1,1,2};
  ScheduleEntry s2 ={ "SCH-02", "CS202", "SE-2B", "LEC-02", "R-102",1,3,2};
  ScheduleEntry s3={ "SCH-03", "CS201", "SE-2B", "LEC-03", "R-103",2,1,2};
  addScheduleEntry(s1);
  addScheduleEntry(s2);
  addScheduleEntry(s3);
  displayTimetable();

  cout<<"\n=== 2. TESTING DUPLICATE ID & CONFLICT DETECTION ==\n";
 ScheduleEntry dupId ={ "SCH-01", "CS205", "SE-2C", "LEC-05", "R-105",3,1,1};
 ScheduleEntry lecConflict ={ "SCH-04", "CS204", "SE-2C", "LEC-01", "R-105",1,2,1};
 ScheduleEntry roomConflict = {"SCH-05", "CS204", "SE-2C", "LEC-05", "R-101",1,2,1};
 ScheduleEntry groupConflict = {"SCH-06", "CS204", "SE-2A", "LEC-05", "R-105",1,2,2};
 addScheduleEntry(dupId);
 addScheduleEntry(lecConflict);
 addScheduleEntry(roomConflict);
 addScheduleEntry(groupConflict);
 cout<<"\n=== 3. TESTING LINEAR SEARCH BY COURSE ==\n";
 searchScheduleByCourse("CS201");
 searchScheduleByCourse("MATH999");

 cout<< "\n=== 4. TESTING FIFO QUEUE ==\n";
 ScheduleEntry q1 = {"SCH-07", "CS205", "SE-2C", "LEC-04","R-104",3,1,2};
 ScheduleEntry q2 = {"SCH-08", "CS206", "SE-2A", "LEC-05", "R-105",1,1,1};
enqueueRequest(q1);
enqueueRequest(q2);
processNextRequest();
processNextRequest();
processNextRequest();
displayTimetable();
cout<<"\n=== 5. TESTING LIFO UNDO STACK ==\n";
undoLastAction();
displayTimetable();

removeScheduleEntry("SCH-01");
displayTimetable();

undoLastAction();
displayTimetable();

undoLastAction();
undoLastAction();
undoLastAction();
undoLastAction();
return 0;
}

