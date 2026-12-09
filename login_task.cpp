#include <iostream>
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
infos students[30];
string admin[10][3];
string name;
string password;
cout <<"enter S if you are a student and A if you are admin"; //checking if the user is student or admin
cin >> type;
if(type=='A' || type=='a') //admin login
  {
  bool tamp=true;
  int indexa,indexs;
  cout << "Enter your name" << endl;
  cin >> name >> endl;
  cout <<"Enter the password" << endl;
  cin >> password;
  while (!tamp);
{
for(int i=0;i<10;i++)
    {
      if(name==admin[i][1])
      {
        indexa=i;
        if(password==admin[i][2])
        {
          cout <<"admin and your ID is: " << admin[i][0] << endl;
          tamp=true;
        }
            }
      else
        cout << "your name or password is wrong";
        break;
    }
}
}
}
int main()
{
return 0;
}
