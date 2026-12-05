#include <iostream>
#include <string>
using namespace std;


struct course{
    int ID;
    string Name;
    int CreditHours;
    int Day;
    int StartHour;
    int Duration;
    int Capacity;
    int EnrolledCount;
};

struct student{
    int ID;
    string Name;
    string Password;
    int MaxCreditHours;
};

struct registration{
    int ID;
    int StudentID;
    int CourseID;
    string Status;
};

struct admin{
    int ID;
    string Name;
    string Password;
};

course courses[15];
student students[10];
registration registrations[40];
admin admins[5];


int courseCount = 0;
int studentCount = 0;
int registrationCount = 0;
int adminCount = 0;
 

void initializeCourses(course c) {
  
    if (courseCount < 15) {    
        courses[courseCount++] = c;
    }
}

void initializeStudents(student s) {
  
    if (studentCount < 10) {
        students[studentCount++] = s;
    }
}

void initializeAdmins(admin a) {

    if (adminCount < 5) {
        admins[adminCount++] = a;
    }
}

void initializeRegistrations(registration g) {

    if (registrationCount >= 40) {
        return;
    }    
    registrations[registrationCount++] = g; 

    if (g.Status == "Active"){
        for (int i = 0; i < courseCount; i++){
            
            if (g.CourseID == courses[i].ID){
                courses[i].EnrolledCount++;
                break;
            }
            
            }
        }
    
}

int main() {

    student s = {1, "Alice", "password1", 18};
    initializeStudents(s);


    return 0;
}