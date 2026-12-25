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
Course courses[MAX_COURSES];
int courseCount = 0;

Registration registrations[MAX_REGISTRATIONS];
int registrationCount = 0;

// Returns the array index of the course with this ID, or -1 if not found
int findCourseIndex(int CourseID) {
    for (int i = 0; i < courseCount; i++) {
        if (courses[i].ID == CourseID)
            return i;
    }
    return -1;
}

void viewTimetable(int StudentID) {
    // Step 1: collect the indexes of this student's ACTIVE courses
    int timetable[MAX_COURSES];
    int count = 0;

    for (int i = 0; i < registrationCount; i++) {
        if (registrations[i].StudentID == StudentID &&
            registrations[i].status == "Active") {
            int idx = findCourseIndex(registrations[i].CourseID);
            if (idx != -1 && count < MAX_COURSES) {
                timetable[count] = idx;
                count++;
            }
        }
    }

    if (count == 0) {
        cout << "You have no active courses.\n";
        return;
    }

    // Step 2: bubble sort by day, then by start hour
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            Course a = courses[timetable[j]];
            Course b = courses[timetable[j + 1]];

            bool shouldSwap = (a.Day > b.Day) ||
                              (a.Day == b.Day && a.StartHour > b.StartHour);

            if (shouldSwap) {
                int temp = timetable[j];
                timetable[j] = timetable[j + 1];
                timetable[j + 1] = temp;
            }
        }
    }

    // Step 3: print the timetable and add up the credit hours
    int totalCredits = 0;

    cout << "\n===== My Timetable =====\n";
    cout << left << setw(6) << "Day"
         << setw(14) << "Time"
         << setw(8) << "ID"
         << setw(25) << "Course"
         << "Credits\n";
    cout << "-------------------------------------------------------\n";

    for (int i = 0; i < count; i++) {
        Course c = courses[timetable[i]];
        int endHour = c.StartHour + c.Duration;

        string time = to_string(c.StartHour) + ":00-" + to_string(endHour) + ":00";

        cout << left << setw(6) << c.Day
             << setw(14) << time
             << setw(8) << c.id
             << setw(25) << c.Name
             << c.CreditHours << "\n";

        totalCredits += c.CreditHours;
    }

    cout << "-------------------------------------------------------\n";
    cout << "Total registered credit hours: " << totalCredits << "\n";
}

int main() {
    // Sample data just to test the function
    courses[0] = {101, "Programming", 3, 3, 10, 2, 30, 1};
    courses[1] = {102, "Calculus",    3, 1, 9,  2, 40, 1};
    courses[2] = {103, "Physics",     4, 1, 13, 3, 25, 1};
    courses[3] = {104, "English",     2, 2, 8,  1, 35, 0};
    courseCount = 4;

    registrations[0] = {1, 1, 101, "Active"};
    registrations[1] = {2, 1, 102, "Active"};
    registrations[2] = {3, 1, 103, "Active"};
    registrations[3] = {4, 1, 104, "Dropped"};   // should NOT appear
    registrationCount = 4;

    viewTimetable(1);   // student ID 1
    return 0;
}
void studentLogout() {
    cout << "Logout successful.\n";
}

void studentMenu() {
    int choice;

    while (true) {
        cout << "\n===== Student Menu =====\n";
        cout << "1. View and search courses\n";
        cout << "2. Register for a course\n";
        cout << "3. Drop a course\n";
        cout << "4. View my timetable\n";
        cout << "5. Logout\n";
        cout << "Choose: ";
        cin >> choice;

        if (choice == 1) {
            cout << "View courses here\n";
        }
        else if (choice == 2) {
            cout << "Register here\n";
        }
        else if (choice == 3) {
            cout << "Drop here\n";
        }
        else if (choice == 4) {
            cout << "Timetable here\n";
        }
        else if (choice == 5) {
            studentLogout();
            return;   // leaves the student menu
        }
        else {
            cout << "Invalid choice.\n";
        }
    }
}

int main() {
    studentMenu();
    cout << "Back to main menu.\n";
    return 0;
}
