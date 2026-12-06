#include <iostream>
#include <fstream>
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


void saveStudents() {

    ofstream file("students.txt");

    if (!file.is_open()) {
        cout << "Error opening file!";
        return;
    }

    for (int i = 0; i < studentCount; i++) {

        file << students[i].ID << "|"
             << students[i].Name << "|"
             << students[i].Password << "|"
             << students[i].MaxCreditHours << endl;
    }

    file.close();
}

void saveCourses() {

    ofstream file("courses.txt");

    if (!file.is_open()) {
        cout << "Error opening file!";
        return;
    }

    for (int i = 0; i < courseCount; i++) {

        file << courses[i].ID << "|"
             << courses[i].Name << "|"
             << courses[i].CreditHours << "|"
             << courses[i].Day << "|"
             << courses[i].StartHour << "|"
             << courses[i].Duration << "|"
             << courses[i].Capacity << endl;
    }

    file.close();
}

void saveAdmins() {
    ofstream file("admins.txt");

    if (!file.is_open()) return;

    for (int i = 0; i < adminCount; i++) {
        file << admins[i].ID << "|"
             << admins[i].Name << "|"
             << admins[i].Password << endl;
    }

    file.close();
}

void saveRegistrations() {
    ofstream file("registrations.txt");

    if (!file.is_open()) return;

    for (int i = 0; i < registrationCount; i++) {
        file << registrations[i].ID << "|"
             << registrations[i].StudentID << "|"
             << registrations[i].CourseID << "|"
             << registrations[i].Status << endl;
    }

    file.close();
}



void loadStudents() {

    ifstream file("students.txt");

    if (!file.is_open()) return;

    studentCount = 0;
    student s;

    while (studentCount < 10 && file >> s.ID) {

        file.ignore();

        getline(file, s.Name, '|');
        getline(file, s.Password, '|');

        if (!(file >> s.MaxCreditHours)) break;

        students[studentCount++] = s;
    }

    file.close();
}

void loadCourses() {

    ifstream file("courses.txt");

    if (!file.is_open()) return;

    courseCount = 0;
    course c;

    while (courseCount < 15 && file >> c.ID) {

        file.ignore();

        getline(file, c.Name, '|');

        if (!(file >> c.CreditHours)) break;
        file.ignore();

        if (!(file >> c.Day)) break;
        file.ignore();

        if (!(file >> c.StartHour)) break;
        file.ignore();

        if (!(file >> c.Duration)) break;
        file.ignore();

        if (!(file >> c.Capacity)) break;

        c.EnrolledCount = 0;

        courses[courseCount++] = c;

    }

    file.close();
}

void loadAdmins() {
    ifstream file("admins.txt");

    if (!file.is_open()) return;

    adminCount = 0;
    admin a;

    while (adminCount < 5 && file >> a.ID) {
        file.ignore();

        getline(file, a.Name, '|');
        getline(file, a.Password);

        admins[adminCount++] = a;
    }

    file.close();
}

void loadRegistrations() {
    ifstream file("registrations.txt");

    if (!file.is_open()) return;

    registrationCount = 0;
    registration g;

    while (registrationCount < 40 && file >> g.ID) {
        file.ignore();

        if (!(file >> g.StudentID)) break;
        file.ignore();

        if (!(file >> g.CourseID)) break;
        file.ignore();

        getline(file, g.Status);

        registrations[registrationCount++] = g;

        if (g.Status == "Active") {
            for (int i = 0; i < courseCount; i++) {
                if (courses[i].ID == g.CourseID) {
                    courses[i].EnrolledCount++;
                    break;
                }
            }
        }
    }

    file.close();
}

void load_Data() {
    loadCourses();
    loadStudents();
    loadAdmins();
    loadRegistrations();
}

void save_Data() {
    saveCourses();
    saveStudents();
    saveAdmins();
    saveRegistrations();
}

int main() {

    load_Data();

    cout << "Courses: " << courseCount << endl;
    cout << "Students: " << studentCount << endl;
    cout << "Admins: " << adminCount << endl;
    cout << "Registrations: " << registrationCount << endl;

    cout << "Enrolled students in Programming: "
         << courses[0].EnrolledCount << endl;

    return 0;
}