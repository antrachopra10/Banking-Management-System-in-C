#ifndef ACCOUNT_H
#define ACCOUNT_H

#define ACCOUNT_FILE "accounts.dat"
#define MIN_BALANCE 500.0

struct Account {
    int accNo;
    char name[50];
    char phone[15];
    float balance;
};

void createAccount();
void depositMoney();
void withdrawMoney();
void displayAccount();
void modifyAccount();
void deleteAccount();
int generateAccountNumber();

#endif
