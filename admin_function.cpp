#include <iostream>
#include <string>
#include <fstream>
#include "system_data.cpp"
using namespace std;

int currentStudent = -1;
int currentAdmin = -1;

// returns 'A' = admin, 'S' = student, 'N' = login failed
char login()
{
    char type;
    cout << "enter S if you are a student and A if you are admin: ";
    cin >> type;
    // admin login
    if (type == 'A' || type == 'a')
    {
        if (adminCount == 0)
        {
            cout << "no admins found in admins.txt" << endl;
            return 'N';
        }
        while (true)
        {
            string name, password;
            cout << "Enter your name " << endl;
            cin >> name;
            cout << "Enter the password" << endl;
            cin >> password;
            for (int i = 0; i < adminCount; i++)
            {
                if (name == admins[i].Name && password == admins[i].Password)
                {
                    currentAdmin = i;
                    cout << "admin and your ID is: " << admins[i].ID << endl;
                    return 'A';
                }
            }
            cout << "your name or password is wrong" << endl;
        }
    }
    // student sign in / sign up
    if (type == 'S' || type == 's')
    {
        char account;
        cout << "do you have an account? if yes type Y if no N" << endl;
        cin >> account;
        // sign in student
        if (account == 'Y' || account == 'y')
        {
            for (int count = 0; count < 3; count++)
            {
                string name, password;
                cout << "enter your name" << endl;
                cin >> name;
                cout << "enter the password " << endl;
                cin >> password;
                for (int j = 0; j < studentCount; j++)
                {
                    if (name == students[j].Name && password == students[j].Password)
                    {
                        currentStudent = j;
                        cout << "student and student ID: " << students[j].ID << endl;
                        return 'S';
                    }
                }
                cout << "your name or password is wrong" << endl;
            }
            char newacc;
            cout << "you tried 3 times, do you want to make a new account? Y/N" << endl;
            cin >> newacc;
            if (newacc == 'Y' || newacc == 'y')
                account = 'N';          // go to sign up below
            else
                return 'N';
        }
        // sign up
        if (account == 'N' || account == 'n')
        {
            if (studentCount >= 10)
            {
                cout << "no space for new accounts" << endl;
                return 'N';
            }
            string newname, newpassword, password2;
            bool taken;
            cout << "enter your name" << endl;
            cin >> newname;
            do {
                taken = false;
                for (int k = 0; k < studentCount; k++)
                    if (newname == students[k].Name)
                        taken = true;
                if (taken)
                {
                    cout << "this name is taken, enter another name" << endl;
                    cin >> newname;
                }
            } while (taken);

            cout << "enter password" << endl;
            cin >> newpassword;
            cout << "enter the password again" << endl;
            cin >> password2;
            while (newpassword != password2)
            {
                cout << "the password is not the same" << endl;
                cout << "enter your password" << endl;
                cin >> newpassword;
                cout << "enter the password again" << endl;
                cin >> password2;
            }

            students[studentCount].Name = newname;
            students[studentCount].Password = newpassword;
            students[studentCount].MaxCreditHours = 18;
            students[studentCount].ID = "26s" + newname.substr(0, 3) + to_string(studentCount);
            cout << "your ID is: " << students[studentCount].ID << endl;
            currentStudent = studentCount;
            studentCount++;
            return 'S';
        }
    }

    cout << "invalid choice" << endl;
    return 'N';
}

void report()
{
    cout << "ID\tName\t\tCapacity\tEnrolled\tFree\tOccupancy" << endl;
    for (int h = 0; h < courseCount; h++)
    {
        int free = courses[h].Capacity - courses[h].EnrolledCount;
        float Occu = 0;
        if (courses[h].Capacity > 0)
            Occu = ((float)courses[h].EnrolledCount / courses[h].Capacity) * 100;
        cout << courses[h].ID << "\t" << courses[h].Name << "\t\t"
             << courses[h].Capacity << "\t\t"
             << courses[h].EnrolledCount << "\t\t"
             << free << "\t"
             << Occu << '%' << endl;
    }
}

void viewreg()
{
    bool tamp = false;
    string IDn;
    int count = 0;

    cin.ignore(1000, '\n');   // remove the Enter left over from "cin >> choice"
    cout << "enter the course ID: ";
    getline(cin, IDn);
    for (int i = 0; i < registrationCount; i++)
    {
        if (IDn == registrations[i].CourseID)
            tamp = true;
    }
    while (!tamp)
    {
        cout << "the course ID you entered is not found, try again: ";
        getline(cin, IDn);
        for (int j = 0; j < registrationCount; j++)
        {
            if (IDn == registrations[j].CourseID)
                tamp = true;
        }
    }

    cout << "students in " << IDn << ':' << endl;
    for (int k = 0; k < registrationCount; k++)
    {
        if (IDn == registrations[k].CourseID && registrations[k].Status == "Active")
        {
            int index = -1;
            for (int o = 0; o < studentCount; o++)
            {
                if (registrations[k].StudentID == students[o].ID)
                    index = o;
            }
            ++count;
            cout << count << ". ID " << registrations[k].StudentID << " - ";
            if (index != -1)
                cout << students[index].Name << endl;
            else
                cout << "(unknown student)" << endl;
        }
    }
    if (count == 0)
        cout << "There are no students registered in this course" << endl;
}

void studentMenu()
{
    cout << "\n--- Student website ---" << endl;
    cout << "Welcome " << students[currentStudent].Name << endl;
    cout << "Your ID: " << students[currentStudent].ID << endl;
    cout << "Max credit hours: " << students[currentStudent].MaxCreditHours << endl;
}

void adminMenu()
{
    int choice;
    do
    {
    cout << "\n--- Admin website ---" << endl;
    cout << "Welcome admin " << admins[currentAdmin].Name << endl;
    cout << "1- View registration 2- Print Report" << endl;
    cin >> choice;
    if (choice == 1)
        viewreg();
    else if (choice == 2)
        report();
    else if (choice == 3)
    //  logout()
        else
        cout << "invalid choice" << endl;
    }while(choice!=3)
}

int main()
{
    load_Data();
    char role = login();
    if (role == 'S')
        studentMenu();
    else if (role == 'A')
        adminMenu();
    else
        cout << "login failed" << endl;
    save_Data();
    return 0;
}
Course courses[MAX_COURSES];
int courseCount = 0;   // number of courses currently stored

// Reads an int safely; keeps asking until the user types a valid number
int readInt(const string& prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a number: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

// Returns true if a course with this ID already exists
bool courseIdExists(int ID) {
    for (int i = 0; i < courseCount; i++) {
        if (courses[i].ID == ID)
            return true;
    }
    return false;
}

void addCourse() {
    if (courseCount >= MAX_COURSES) {
        cout << "Cannot add more courses: the course list is full.\n";
        return;
    }

    Course c;

    c.ID = readInt("Enter course ID: ");
    if (courseIdExists(c.ID)) {
        cout << "Error: a course with this ID already exists.\n";
        return;
    }

    cout << "Enter course name: ";
    getline(cin, c.Name);
    if (c.Name.empty()) {
        cout << "Error: the name cannot be empty.\n";
        return;
    }

    c.CreditHours = readInt("Enter credit hours: ");
    if (c.CreditHours <= 0) {
        cout << "Error: credit hours must be positive.\n";
        return;
    }

    c.day = readInt("Enter day (1-5): ");
    if (c.day < 1 || c.day > 5) {
        cout << "Error: day must be between 1 and 5.\n";
        return;
    }

    c.StartHour = readInt("Enter start hour (8-18): ");
    c.duration = readInt("Enter duration (hours): ");
    if (c.duration <= 0) {
        cout << "Error: duration must be positive.\n";
        return;
    }
    if (c.StartHour < 8 || c.StartHour + c.duration > 18) {
        cout << "Error: the session must be between 8:00 and 18:00.\n";
        return;
    }

    c.capacity = readInt("Enter capacity: ");
    if (c.capacity <= 0) {
        cout << "Error: capacity must be positive.\n";
        return;
    }

    c.enrolledCount = 0;            // a new course starts with 0 students

    courses[courseCount] = c;       // store in the next available slot
    courseCount++;

    cout << "Course added successfully.\n";
}

int main() {
    addCourse();

    if (courseCount > 0) {
        cout << "\nSaved: " << courses[0].Name
             << " | credits: " << courses[0].creditHours
             << " | day: " << courses[0].Day << endl;
    }
    return 0;
}
void adminLogout() {
    cout << "Logout successful.\n";
}

void adminMenu() {
    int choice;

    while (true) {
        cout << "\n===== Admin Menu =====\n";
        cout << "1. Add a new course\n";
        cout << "2. View enrollment report\n";
        cout << "3. Logout\n";
        cout << "Choose: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Add course here\n";
        }
        else if (choice == 2) {
            cout << "Report here\n";
        }
        else if (choice == 3) {
            adminLogout();
            return;   // leaves the admin menu
        }
        else {
            cout << "Invalid choice.\n";
        }
    }
}

int main() {
    adminMenu();
    cout << "Back to main menu.\n";
    return 0;
}
