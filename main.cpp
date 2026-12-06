//finally after alot of masss its time to make main.cpp
#include<iostream>
#include<string>
#include<cstdlib>
#include<ctime>
#include"common.h"
#include"ui.h"
#include"cipher.h"
#include"security.h"
#include"vault.h"
using namespace std;
int main()
{
    #ifdef _WIN32
        system("");
    #endif

    // #ifdef _WIN32
    //     system("if not exist data mkdir data");
    // #else
    //     system("mkdir -p data");
    srand(time(0));
    

Entry vault[MAX_ENTERIES];
int count = 0;
string key;
showBanner();
if(!login(key))
{
    cout<<RED<<"Too many Wrong attempts. Program locked."<<RESET<<endl;
    return 0;
}
loadVault(vault,count,key);
int choice;
do
{
    pauseScreen();
    clearScreen();
    showBanner();
    showMenu();
    choice = readInt("Choice :",0,10);
    cout<<endl;
    switch (choice)
    {
    case 1: addEntry(vault,count,key); break;
    case 2: showAll(vault,count); break;
    case 3: searchEntry(vault,count); break;
    case 4: updateEntry(vault,count,key); break;
    case 5: deleteEntry(vault,count,key); break;
    case 6: sortVault(vault,count,key); break;      
    case 7: fileTool(); break;
    case 8: passwordTools(); break;
    case 9: backupVault(); break;
    case 10: restoreVault(vault,count,key); break;
    case 0: cout<<"Good Bye."<<endl; break;  
    }
}while(choice != 0);
return 0;
}