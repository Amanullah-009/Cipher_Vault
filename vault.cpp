#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include "common.h"
#include "cipher.h"
#include "security.h"
#include "vault.h"
#include "ui.h"
using namespace std;
void saveVault(Entry vault[], int count, string key)
{
    ofstream out(VAULT_FILE);
    out << count << "\n";
    for (int i = 0; i < count; i++)
    {
        out << vaultEncrypt(vault[i].site, key) << "\n";
        out << vaultEncrypt(vault[i].user, key) << "\n";
        out << vaultEncrypt(vault[i].pass, key) << "\n";
    }
}
void loadVault(Entry vault[], int &count, string key)
{
    count = 0;
    ifstream in(VAULT_FILE);
    if (!in)
        return;
    string line;
    getline(in, line);
    int n = atoi(line.c_str());
    for (int i = 0; i < n && i < MAX_ENTERIES; i++)
    {
        string s, u, p;
        if (!getline(in, s) || !getline(in, u) || !getline(in, p))
            break;
        vault[count].site = vaultDecrypt(s, key);
        vault[count].user = vaultDecrypt(u, key);
        vault[count].pass = vaultDecrypt(p, key);
        count++;
    }
}
bool copyFile(string from, string to)
{
    ifstream in(from, ios::binary);
    if (!in)
        return false;
    ofstream out(to, ios::binary);
    char c;
    while (in.get(c))
        out.put(c);
    return true;
}
void addEntry(Entry vault[], int &count, string key)
{
    if (count >= MAX_ENTERIES)
    {
        cout << RED << "Vault is Full." << RESET<<endl;
        return ;
    }
    vault[count].site = readNonEmpty("Site name:");
    vault[count].user = readNonEmpty("Username :");
    string p = readLine("Password(Press Enter To Auto Genrate):");
    if(p.length()==0)
    {
        p=generatePassword(12);
        cout<<"Genrated Password:"<<GREEN<<p<<RESET<<endl;

    }
    vault[count].pass = p;
    printStrength(p);
    count ++;
    saveVault(vault,count,key);
    cout<<GREEN<<"Entry Saved."<<RESET<<endl;
}
void showAll(Entry vault[],int count)
{
    if(count == 0)
    {
        cout<<YELLOW<<"No Entries Yet."<<RESET<<endl;
        return;
    }
    for(int i= 0;i<count;i++)
    {
        cout << CYAN << "[" << i + 1 << "] " << RESET << vault[i].site << endl;
        cout << "\t\tUser: " << vault[i].user << endl;
        cout << "\t\tPass: " << vault[i].pass << endl;
    }
}
void searchEntry(Entry vault[],int count)
{
    string q=toLowerAll(readNonEmpty("Search text:"));
    bool found = false;
    for(int i =0 ; i<count;i++)
    {
        if(toLowerAll(vault[i].site).find(q) != string::npos || toLowerAll(vault[i].user).find(q) != string::npos)
        {
            cout << CYAN << "[" << i + 1 << "] " << RESET << vault[i].site << endl;
            cout << "     User: " << vault[i].user << endl;
            cout << "     Pass: " << vault[i].pass << endl;
            found = true;
        }
    }
    if(!found) 
        cout<<YELLOW<<"Not found !"<<RESET<<endl;    
    
}
void updateEntry(Entry vault[],int count,string key)
{
    if(count == 0)
    {
        cout<<YELLOW<<"No Entries Yet."<<RESET<<endl;
        return ;

    }
    showAll(vault,count);
    int n = readInt("Enter entry Number to update :",1,count)-1;
    cout<<"Press Enter to keep old value."<<endl;
    string s = readLine("New site ["+vault[n].site+"]:");
    string u = readLine("New username ["+vault[n].user+"]:");
    string p = readLine("New password ["+vault[n].pass+"]:");
    if(s.length()>0) vault[n].site = s;
    if(u.length()>0) vault[n].user = u;
    if(p.length()>0) vault[n].pass = p;
     
    saveVault(vault,count,key);
    cout<<GREEN<<"Entry updated."<<RESET<<endl;
}
void deleteEntry(Entry vault[],int &count,string key)
{
    if(count == 0)
    {
        cout<<YELLOW<<"No Entries yet."<<RESET<<endl;
        return ;
    }
    showAll(vault,count);
    int n = readInt("Enter Entry Number to Delete:",1,count)-1;
    string sure =readLine("Delete "+vault[n].site+"? (y/n):");
    if(sure != "Y" && sure != "y")
    {
        cout<<"Cancelled."<<endl;
        return ;
    }
    for(int i=n;i<count -1 ; i++)
    {
        vault[i]=vault[i+1];
    }
    count--;
    saveVault(vault,count,key);
    cout<<GREEN<<"Entry deleted."<<RESET<<endl;
}
void sortVault(Entry vault[],int count, string key)
{
    for(int i=0;i<count -1;i++)
    {
        for(int j = 0;j<count - i -1;j++)
        {
            if(toLowerAll(vault[j].site)>toLowerAll(vault[j+1].site))
            {
                Entry temp = vault[j];
                vault[j] = vault[j+1];
                vault[j+1] = temp;
            }
        }
    }
    saveVault(vault,count,key);
    cout<<GREEN<<"Vault sorted (A to Z)."<<RESET<<endl;
}
void backupVault()
{
    if(copyFile(VAULT_FILE,BACKUP_FILE))
    {
        cout<<GREEN<<"Backup saved to "<<BACKUP_FILE<<RESET<<endl;
    }
    else
    cout<<RED<<"No vault file to backup yet."<<RESET<<endl;
}
void restoreVault(Entry vault[],int &count,string key)
{
    if (copyFile(BACKUP_FILE, VAULT_FILE))
    {
        loadVault(vault, count, key);
        cout << GREEN << "Vault restored. Entries: " << count << RESET << endl;
    }
    else
        cout << RED << "No backup file found." << RESET << endl;
}