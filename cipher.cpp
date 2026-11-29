#include <iostream>
#include<fstream>
#include<string>
#include<cctype>
#include"common.h"
#include"ui.h"
#include"cipher.h"
using namespace std;
string caesar(string text,int shift)
{
    string result="";
    for(int i=0;i<text.length();i++)
    {
        char c = text[i];
        if(isupper(c))
        {
            result += 'A'+(c-'A'+shift)%26; //caesar formulla for uppercase
        }
        else if(islower(c))
        {
            result += 'a'+(c-'a'+shift)%26; //caesar formulla for lowercase
        }
        else
        {
            result += c;  //for special cracters and numbers will be the same 
        }

    }
    return result;
}
string vigenere(string text,string key,bool encrypt)
{
    string result ="";
    int j = 0;
    for(int i=0;i<text.length();i++)
    {
        char c = text[i]; // character from each index of text  will get stored in c as the loop continues
        if(isalpha(c))
        {
            char base = isupper(c)? 'A':'a'; // if c is uppercase then base will be equal to 'A' otherwise 'a'
            int k = (tolower(key[j % key.length()])-'a') % 26; // here k is behing used as shift but it may repate and it will better randomize letters 
            if(k<0)
            {
                k+=26;
            }
            if(!encrypt) // for decreption ,,,,,if its not encrypt 
            {
                k = 26 -k;
            }
            result += base +(c-base+k)%26; // main result (encrypted or decrypted)
            j++; // increment in counter 
        }
        else
        {
            result += c; // digits and special chracters will store as it is 
        }
    }
    return result;

}
string xorCipher(string text, string key)
{
    string result = text;
    for(int i = 0;i<text.length();i++)
    {
        result[i]=text[i]^key[i%key.length()]; // using xor gate to encrypt and decrypt (as we are working on ascii so each character has its binary and on that binary we apply xor and then another character is made and get stored in result)
    }
    return result;
}
string vaultEncrypt(string text,string key)//encrypting vault
{
    string result="";
    for(int i = 0;i<text.length();i++)
    {
        char c =text[i];
        if(c>=32 && c<=126)//readable xharacters
        {
            int k =(unsigned char)key[i % key.length()]%95;// shift
            c= 32+(c-32+k)%95;//formula for shifting

        }
        result += c;
    }
    return result;
}
string vaultDecrypt(string text, string key)// decreption vault opposite of encreption
{
    string result ="";
    for(int i=0;i<text.length();i++)
    {
        char c =text[i];
        if(c>=32 && c<=126)
        {
            int k = (unsigned char)key[i%key.length()]%95;
            c= 32 +(c-32-k+95)%95;

        }
        result +=c;
    }
    return result;
}
void fileTool()//all file handeling will be heald from here 
{
    cout<<"\n1.Encrypt a file"
        <<"\n2.Decrypt a file\n";
    bool encrypt = (readInt("Choice :",1,2)==1);// in some of function i have used it,if it false its decreption and if its true its encryption
    cout<<"\nCipher :\n1.Caesar\n2.Vigenere\n3.XOR\n"    ;
    int cipher=readInt("Choice:",1,3);//readInt is function ,defined in ui.cpp
    string inName = readNonEmpty("Input File Name:");//function defined in ui.cpp
    string outName =readNonEmpty("Output File Name:");
    ifstream in(inName,ios::binary);//ios::binary means that it will read that bits as they are ,,when we will decrept every word will be in same place because of this
    if(!in)
    {
        cout<<RED<<"Cannot open "<<inName<<RESET<<endl;
        return;
    }
    string content="";
    char c;
    while(in.get(c))//we are extracting contents from file using in.get(),,get is function bby which we will take character by character
    {
        content +=c;
    }
    in.close();
    string result;
    if(cipher ==1)
    {
        int shift = readInt("Shift(1 to 25):",1,25);
        if(!encrypt)
        {
            shift=26-shift;
        }
        result=caesar(content,shift);//this functon is defined abpve
    }
    else if(cipher==2)
    {
        string key;
        bool ok = false;
        while (!ok)
        {
            key = readNonEmpty("Key (letters only):");
            ok=true;
            for(int i=0;i<key.length();i++)
            {
                if(!isalpha(key[i]))//if its not alphabet then ok is false
                {
                    ok=false;
                }
            }
            if(!ok )
            {
                cout<<RED<<"Latters only "<<RESET<<endl;
            }
        }
        result = vigenere(content,key,encrypt);//this function is also defined above
        
    }
    else
    {
        string key=readNonEmpty("key (any text)");//i made this function in ui.cpp ,,this cant be empty
        result = xorCipher(content,key);

    }
    ofstream out(outName,ios::binary);
    if(!out)
    {
        cout<<RED<<"Cannot write"<<outName<<RESET<<endl;
    return;
    }
    for(int i=0;i<result.length();i++)
    {
        out.put(result[i]);
    }
    cout<<GREEN<<(encrypt? "Encrypted":"Decrypted")<<"File saved as"<<outName<<RESET<<endl;//if encrypt = true print encrypted otherwise print decrypted

}




