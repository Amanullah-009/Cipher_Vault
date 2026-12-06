#ifndef VAULT_H
#define VAULT_H
#include<string>
#include"common.h"
using namespace std;
void saveVault(Entry vault[], int count,string key);
void loadVault(Entry vault[],int &count,string key);
bool copyFile(string from ,string to);
void addEntry(Entry vault[],int &count , string key);
void showAll(Entry vault[],int count);
void searchEntry(Entry vault[],int count);
void updateEntry(Entry vault[],int count,string key);
void deleteEntry(Entry vault[],int &count,string key);
void sortVault(Entry vault[],int count,string key);
void backupVault();
void restoreVault(Entry vault[],int &count,string key);
#endif