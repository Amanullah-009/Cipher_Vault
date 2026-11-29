#ifndef CIPHER_H
#define CIPHER_H
#include<string>
using namespace std;
string caesar(string text,int shift);
string vigenere(string text,string key,bool encrypt);
string xorCipher(string text ,string key);
string vaultEncrypt(string text,string key);
string vaultDecrypt(string text,string key);
void fileTool();


#endif