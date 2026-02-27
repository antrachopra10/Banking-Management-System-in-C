#ifndef TRANSACTION_H
#define TRANSACTION_H

#define TRANS_FILE "transactions.dat"

struct Transaction {
    int accNo;
    char type;
    float amount;
    char date[30];
};

void logTransaction(int accNo, char type, float amount);
void transactionHistory();

#endif
