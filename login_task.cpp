#include <iostream>
#include "system_data.h"
#include <string>
#include <fstream>
using namespace std;
struct infos
{
string ID;
string name;
string password;
int Maxcredithours;
};
void login()
{
char type;
int numstudent=0;
infos students[30]{
    {"s1","kareem","essam",18},
    {"s2","zayed","essam",18}
};
ifstream in("students.txt");
if(in.is_open())
{
    int n=0;
    while(n<30 && in >> students[n].ID >> students[n].name >> students[n].password >> students[n].Maxcredithours)
        n++;
    in.close();
}
while (numstudent<30 && students[numstudent].name!="")
    {
        numstudent++;
    }
string admin[10][3]={
    {"a1","kareem","1234"}
};
bool logina=false,logins=false;
int indexa,indexs;
cout <<"enter S if you are a student and A if you are admin: "; //checking if the user is student or admin
cin >> type;
while ((type=='A' || type=='a') && (!logina)) //admin login
  {
  string name,password;
  cout << "Enter your name " << endl;
  cin >> name;
  cout <<"Enter the password" << endl;
  cin >> password;
  for(int i=0;i<10;i++)
    {
      if(name==admin[i][1] && password==admin[i][2])
      {
        indexa=i;
        cout <<"admin and your ID is: " << admin[i][0] << endl;
        logina=true;
        break;
      }
    }
  if(!logina)
    cout << "your name or password is wrong" << endl;
  }
while((type=='S' || type=='s') && (!logins))
{
char account;
cout <<"do you have an account? if yes type Y if no N" << endl; // checking if the student has an account or no
cin >> account;
    if(account=='Y' || account=='y')
    {
        int count=0;
        string name,password;
        while((!logins) && (count<3))
        {
            cout <<"enter your name" << endl;
            cin >> name;
            cout <<"enter the password " << endl;
            cin >> password;
            for(int j=0;j<30;j++)
            {
                if(name==students[j].name && password==students[j].password)
                {
                    logins=true;
                    indexs=j;
                    cout <<"student and student ID: " << students[j].ID << endl;
                    break;
                }
            }
            if(!logins)
            {
                cout <<"your name or password is wrong" << endl;
                count+=1;
            }
        }
        if(!logins) // only after 3 wrong tries
        {
            char newacc;
            cout <<"you tried 3 times, do you want to make a new account? Y/N" << endl;
            cin >> newacc;
            if(newacc=='Y' || newacc=='y')
                account='N'; // send him to the sign up part below
        }
    }
    if(account=='N' || account=='n')
    {
        if(numstudent>=30) // no space left, shown before asking for anything
        {
            cout << "no space for new accounts" << endl;
            break;
        }
        bool signup=false;
        while (numstudent<30 && (!signup))
        {
            string newname,newpassword;
            bool same=false;
            cout <<"enter your name" << endl;
            cin >> newname;
            for(int k=0;k<numstudent;k++)
            {
                if(newname==students[k].name)
                same=true;
            }
            while (same)
            {
                same=false;
                cout <<"this name is taken" << endl;
                cin >> newname;
                for(int l=0;l<numstudent;l++)
                if(newname==students[l].name)
                same=true;
            }
            cout <<"enter password" << endl;
            cin >> newpassword;
            students[numstudent].name=newname;
            students[numstudent].password=newpassword;
            students[numstudent].Maxcredithours=18;
            students[numstudent].ID="26"+newname.substr(0,3)+to_string(numstudent);
            cout << "your ID is: " << students[numstudent].ID << endl;
            indexs=numstudent;
            numstudent++;
            ofstream out("students.txt");
            for(int i=0;i<numstudent;i++)
            {
                out << students[i].ID << " " << students[i].name << " " << students[i].password << " " << students[i].Maxcredithours << endl;
            }
            out.close();
            signup=true;
            logins=true; // ends the outer loop after sign up
            return; // closes login() right after saving, so only the ID is shown
        }
    }
}
}
int main()
{
    login();
return 0;
}
