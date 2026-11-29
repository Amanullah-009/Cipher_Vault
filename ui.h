#ifndef UI_H
#define UI_H
#include <string>
using namespace std;

void clearScreen();
void pauseScreen();
string readLine(string prompt);
string readNonEmpty(string prompt);
int readInt(string prompt,int lo, int hi);  
string readPassword(string prompt);
string toLowerAll(string s);
void showBanner();
void showMenu();
#endif