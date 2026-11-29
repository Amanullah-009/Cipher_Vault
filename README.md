# CipherVault

A console-based C++ encryption tool and password manager, built as a
Programming Fundamentals semester project.

## Features
- Master password login (stored as a hash), locks after 3 wrong attempts
- Encrypt/decrypt text files with Caesar, Vigenere and XOR ciphers
- Password vault: add, view, search, update, delete, sort (stored encrypted)
- Password strength checker and random password generator
- Backup and restore

## Build and run
g++ main.cpp ui.cpp cipher.cpp security.cpp vault.cpp -o ciphervault
./ciphervault        (Windows: ciphervault.exe)

## Note
The ciphers are classic learning-level ciphers, not real-world security.
