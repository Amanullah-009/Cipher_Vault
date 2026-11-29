#ifndef SECURITY_H
#define SECURITY_H
#include<string>
using namespace std;
unsigned long hashPass(string s);
bool login(string &key);
string checkStrength(string pw);
void   printStrength(string pw);
string genratePassword(int length);
void passwordTools();
#endif