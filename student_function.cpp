#include <cctype>
#include<iostream>
#include <string>
using namespace std;

int findbyid(int courseid) {
    for (int i = 0; i < courseCount; i++) {
        if (courses[i].ID == courseid) {
            return i;
        }
    }
    return -1;
}

int findStudentIndex(int studentid) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].ID == to_string(studentid)) {
            return i;
        }
    }
    return -1;
}

string toLower(string s) {
    for (int i = 0; i < s.length(); i++) {
        s[i] = tolower(s[i]);
    }
    return s;
}

void printCourse(int i) {
    cout << "ID: " << courses[i].ID
         << courses[i].Name
         << " Credits: " << courses[i].CreditHours
         << " Day: " << courses[i].Day
         << courses[i].StartHour << ":00-"
         << courses[i].StartHour + courses[i].Duration << ":00"
         << " Seats left: " << courses[i].Capacity - courses[i].EnrolledCount
         << endl;
}

void searchCourses() {
    int option;
    cout << "Search by: 1) ID  2) Name  3) View all\nChoice: ";
    cin >> option;

    if (option == 1) {
        int id;
        cout << "Enter course ID: ";
        cin >> id;

        int index = findbyid(id);
        if (index == -1) {
            cout << "Course not found." << endl;
        } else {
            printCourse(index);
        }
    }
    else if (option == 2) {
        string name;
        bool found = false;

        cout << "Enter course name: ";
        cin.ignore(1000, '\n');
        getline(cin, name);

        for (int i = 0; i < courseCount; i++) {
            if (toLower(courses[i].Name).find(toLower(name)) != string::npos) {
                printCourse(i);
                found = true;
            }
        }

        if (!found) {
            cout << "Course not found." << endl;
        }
    }
    else if (option == 3) {
        if (courseCount == 0) {
            cout << "No courses available." << endl;
        }
        for (int i = 0; i < courseCount; i++) {
            printCourse(i);
        }
    }
    else {
        cout << "Invalid choice." << endl;
    }
}

int checknot(int studentid, int courseid) {
    for (int i = 0; i < registrationCount; i++) {
        if (registrations[i].StudentID == studentid &&
            registrations[i].CourseID == courseid &&
            registrations[i].Status == "Active") {
            return 1;
        }
    }
    return 0;
}

int creditlimit(int studentid, int courseindex) {
    int studentIndex = findStudentIndex(studentid);
    if (studentIndex == -1) {
        return 0;
    }

    int allowed = students[studentIndex].MaxCreditHours;
    int total = 0;

    for (int i = 0; i < registrationCount; i++) {
        if (registrations[i].StudentID == studentid &&
            registrations[i].Status == "Active") {
            int j = findbyid(registrations[i].CourseID);
            if (j != -1) {
                total += courses[j].CreditHours;
            }
        }
    }

    total += courses[courseindex].CreditHours;

    if (total > allowed) {
        cout << "Credit limit exceeded. Total would be " << total
             << " and the limit is " << allowed << "." << endl;
        return 0;
    }
    return 1;
}

int overlap(int studentid, int courseindex) {
    int newDay = courses[courseindex].Day;
    int newStart = courses[courseindex].StartHour;
    int newEnd = newStart + courses[courseindex].Duration;

    for (int i = 0; i < registrationCount; i++) {
        if (registrations[i].StudentID == studentid &&
            registrations[i].Status == "Active") {
            int j = findbyid(registrations[i].CourseID);
            if (j == -1) {
                continue;
            }

            int oldDay = courses[j].Day;
            int oldStart = courses[j].StartHour;
            int oldEnd = oldStart + courses[j].Duration;

            if (oldDay == newDay && newStart < oldEnd && oldStart < newEnd) {
                cout << "Time conflict with " << courses[j].Name << "." << endl;
                return 1;
            }
        }
    }
    return 0;
}

void registerCourse(int studentid) {
    int courseid;
    cout << "Enter the course ID: ";
    cin >> courseid;

    int courseindex = findbyid(courseid);
    if (courseindex == -1) {
        cout << "Course does not exist." << endl;
        return;
    }

    if (findStudentIndex(studentid) == -1) {
        cout << "Student not found." << endl;
        return;
    }

    if (courses[courseindex].EnrolledCount >= courses[courseindex].Capacity) {
        cout << "Course is full." << endl;
        return;
    }

    if (checknot(studentid, courseid) == 1) {
        cout << "You are already registered in this course." << endl;
        return;
    }

    if (creditlimit(studentid, courseindex) == 0) {
        return;
    }

    if (overlap(studentid, courseindex) == 1) {
        return;
    }

    if (registrationCount >= 40) {
        cout << "Registration list is full." << endl;
        return;
    }

    registrations[registrationCount].ID = registrationCount + 1;
    registrations[registrationCount].StudentID = studentid;
    registrations[registrationCount].CourseID = courseid;
    registrations[registrationCount].Status = "Active";
    registrationCount++;

    courses[courseindex].EnrolledCount++;

    cout << "Registered successfully in " << courses[courseindex].Name << "." << endl;
}

void dropCourse(int studentid) {
    int courseid;
    cout << "Enter the course ID to drop: ";
    cin >> courseid;

    int courseindex = findbyid(courseid);
    if (courseindex == -1) {
        cout << "Course does not exist." << endl;
        return;
    }

    bool dropped = false;

    for (int i = 0; i < registrationCount; i++) {
        if (registrations[i].StudentID == studentid &&
            registrations[i].CourseID == courseid &&
            registrations[i].Status == "Active") {
            registrations[i].Status = "Dropped";
            courses[courseindex].EnrolledCount--;
            dropped = true;
            cout << "Course dropped successfully." << endl;
            break;
        }
    }

    if (!dropped) {
        cout << "You are not registered in this course." << endl;
    }
}


void studentMenu(int studentid) {
    int choice;
    do {
        cout << "\n1. Search courses\n2. Register\n3. Drop\n4. Timetable\n5. Log out\nChoice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        switch (choice) {
            case 1: searchCourses(); break;
            case 2: registerCourse(studentid); break;
            case 3: dropCourse(studentid); break;
            // case 4: viewTimetable(studentid); break; // 
            case 5: cout << "Logged out." << endl; break;
            default: cout << "Invalid option." << endl;
        }
    } while (choice != 5);
}
