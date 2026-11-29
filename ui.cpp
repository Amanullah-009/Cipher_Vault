#include<iostream>
#include<string>
#include<cctype>
#include<cstdlib>
#ifdef _WIN32
#include<conio.h>
#endif
#include "common.h"
#include "ui.h"
using namespace std;

void clearScreen()
{
    #ifdef _WIN32
        system("cls");
    #else
        cout << "\033[2J\033[H";        
    #endif
}
void pauseScreen()
{
    cout <<"\n Press Enter to continue...";
    string dummy;

    getline(cin,dummy);

}
string readLine(string prompt){
    string s;
    cout << prompt;
    if(!getline(cin,s))
     exit(0);
return s;
}
string readNonEmpty(string prompt)
{
    string s = readLine(prompt);
    while (s.length()==0)
    {cout<<RED<< "Cannot be empty." <<RESET<< endl;
    s = readLine(prompt);
    }
    return s;
}

int readInt(string prompt,int lo,int hi){
    int x;
    while(true){
    cout<<prompt;
    if(cin>>x && x>=lo && x<=hi ){
        cin.ignore(1000,'\n');
        return x;
    }
    if(cin.eof())
    exit(0);
    cin.clear();
    cin.ignore(1000,'\n');
    cout<<RED<<"Invalid . Enter a number from "<<lo<<" to "<<hi
<<" ."<<RESET<<endl;
    }
}

string readPassword(string prompt){
    cout<<prompt;
#ifdef _WIN32
    string pw ="";
    char c;
while ((c = _getch()) != '\r')
{
    if(c=='\b')
    {
        if(pw.length()>0)
        {
            pw.erase(pw.length()-1);
            cout<<"\b \b";
        }
    }
    else
    {
        pw +=c;
        cout<<"*";
    }
}
cout<<endl;
return pw;
#else
    string pw;
    if(!getline(cin,pw))
    exit(0);
    return pw;
#endif
}
string toLowerAll(string s)
{
string result ="";
for(int i=0; i < s.length();i++){
    result += tolower(s[i]);
}
return result;
}

void showBanner()
{
    cout<<CYAN<<BOLD;
    cout<<"+------------------------------------+"<<endl;
    cout<<"|    CHIPERVAULT Passward Manager    |"<<endl;
    cout<<"+------------------------------------+"<<RESET<<endl;

}

void showMenu(){
    cout<<"\n+-----------------------------------+"<<endl;
    cout<<"|1.Add Entry        6.sort A-Z       |"<<endl;
    cout<<"|2.View all         7.Encrypt File   |"<<endl;
    cout<<"|3.Search           8.Passward tools |"<<endl;
    cout<<"|4.Update Entry     9.Backup vault   |"<<endl;
    cout<<"|5.Delete Entry     10.Restore Backup|"<<endl;
    cout<<"|0.Exit program                      |"<<endl;
    cout<<"+------------------------------------+"<<endl;
    
}