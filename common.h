#ifndef COMMON_H
#define COMMON_H
#include <string>
using namespace std;
const int MAX_ENTERIES = 100;
const string VAULT_FILE = "vautl.dat";
const string MASTER_FILE = "master.dat";
const string BACKUP_FILE = "backup.dat";
const string RED = "\033[31m", GREEN = "\033[32m", YELLOW = "\033[33m";
const string CYAN = "\033[36m", BOLD = "\033[1m", RESET = "\033[0m";
struct Entry{
    string site;
    string user;
    string pass;

};
#endif
