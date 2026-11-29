#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <cstdlib>
#include "common.h"
#include "ui.h"
#include "security.h"
using namespace std;
unsigned long hashPass(string s)
{
    unsigned long h = 5381;
    for (int i = 0; i < s.length(); i++)
    {
        h = h * 33 + s[i];
    }
    return h;
}
bool login(string &key)
{
    ifstream in(MASTER_FILE);
    if (!in)
    {
        cout << YELLOW << "First run : creat your master password." << RESET << endl;
        string p1, p2;
        while (true)
        {
            p1 = readPassword("Create Master Password (minimum 4 letters):");
            if (p1.length() < 4)
            {
                cout << RED << "Too Short." << RESET << endl;
                continue;
            }
            p2 = readPassword("Confirm Master Passward:");
            if (p1 == p2)
            {
                break;
            }
            cout << RED << "Password Do not match" << RESET << endl;
        
        }
        ofstream out(MASTER_FILE);
        out << hashPass(p1) << endl;
        key = p1;
        cout << GREEN << "Master Password Saved" << RESET << endl;
        return true;
    }
    unsigned long saved = 0;
    in >> saved;
    in.close();
    for (int attempt = 1; attempt <= 3; attempt++)
    {
        string p = readPassword("Master Password:");
        if (hashPass(p) == saved)
        {
            key = p;
            cout << GREEN << "Login sucessfull" << RESET << endl;
            return true;
        }
        cout << RED << "Wrong Password .Attempt left:" << 3 - attempt << RESET << endl;
    }
    return false;
}
string checkStrength(string pw)
{
    bool up = false, low = false, dig = false, sym = false;
    for (int i = 0; i < pw.length(); i++)
    {
        if (isupper(pw[i]))
            up = true;
        else if (islower(pw[i]))
            low = true;
        else if (isdigit(pw[i]))
            dig = true;
        else
        {
            sym = true;
        }
    }
    int score = 0;
    if (pw.length() >= 8)
        score++;
    if (pw.length() >= 12)
        score++;
    if (up)
        score++;
    if (low)
        score++;
    if (dig)
        score++;
    if (sym)
        score++;
    if (score <= 2)
        return "Weak";
    if (score <= 4)
        return "Medium";
    return "Strong";
}
void printStrength(string pw)
{
    string s = checkStrength(pw);
    string colour = (s == "Weak") ? RED : (s == "Medium") ? YELLOW
                                                          : GREEN;
    cout << "Strength:" << colour << s << RESET << endl;
}
string generatePassword(int length)
{
    string pool = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890!@#$%^&*?";
    string pw;
    do
    {
        pw = "";
        for (int i = 0; i < length; i++)
            pw += pool[rand() % pool.length()];

    } while (checkStrength(pw) != "Strong");
    return pw;
}
void passwordTools()
{
    cout << "\n1.Check Passward Strength\n2.Genrate Strong Password\n";
    int c = readInt("Choice:", 1, 2);
    if (c == 1)
    {
        string pw = readNonEmpty("Enter Password To CHeck Strength");
        printStrength(pw);
    }
    else
    {
        int len = readInt("Length (8 to 32)", 8, 32);
        string pw = generatePassword(len);
        cout << "Genrated:" << GREEN << pw << RESET << endl;
    }
}