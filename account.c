#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "account.h"
#include "transaction.h"

int generateAccountNumber() {
    FILE *fp = fopen(ACCOUNT_FILE, "rb");
    struct Account acc;
    int maxNo = 1000;

    if (fp) {
        while (fread(&acc, sizeof(acc), 1, fp))
            if (acc.accNo > maxNo)
                maxNo = acc.accNo;
        fclose(fp);
    }
    return maxNo + 1;
}

void createAccount() {
    struct Account acc;
    acc.accNo = generateAccountNumber();

    printf("\nEnter Name: ");
    scanf(" %[^\n]", acc.name);
    printf("Enter Phone: ");
    scanf(" %[^\n]", acc.phone);

    acc.balance = MIN_BALANCE;

    FILE *fp = fopen(ACCOUNT_FILE, "ab");
    fwrite(&acc, sizeof(acc), 1, fp);
    fclose(fp);

    printf("Account Created Successfully! Account No: %d\n", acc.accNo);
    logTransaction(acc.accNo, 'D', acc.balance);
}

void depositMoney() {
    int accNo;
    float amt;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);
    printf("Enter Amount to Deposit: ");
    scanf("%f", &amt);

    FILE *fp = fopen(ACCOUNT_FILE, "rb+");
    struct Account acc;
    int found = 0;

    while (fread(&acc, sizeof(acc), 1, fp) && !found) {
        if (acc.accNo == accNo) {
            acc.balance += amt;
            fseek(fp, -sizeof(acc), SEEK_CUR);
            fwrite(&acc, sizeof(acc), 1, fp);
            printf("Deposit Successful.\n");
            logTransaction(accNo, 'D', amt);
            found = 1;
        }
    }

    if (!found)
        printf("Account not found.\n");

    fclose(fp);
}

void withdrawMoney() {
    int accNo;
    float amt;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);
    printf("Enter Amount to Withdraw: ");
    scanf("%f", &amt);

    FILE *fp = fopen(ACCOUNT_FILE, "rb+");
    struct Account acc;
    int found = 0;

    while (fread(&acc, sizeof(acc), 1, fp) && !found) {
        if (acc.accNo == accNo) {
            if (acc.balance - amt < MIN_BALANCE) {
                printf("Insufficient Balance.\n");
            } else {
                acc.balance -= amt;
                fseek(fp, -sizeof(acc), SEEK_CUR);
                fwrite(&acc, sizeof(acc), 1, fp);
                printf("Withdrawal Successful.\n");
                logTransaction(accNo, 'W', amt);
            }
            found = 1;
        }
    }

    if (!found)
        printf("Account not found.\n");

    fclose(fp);
}

void displayAccount() {
    int accNo;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    FILE *fp = fopen(ACCOUNT_FILE, "rb");
    struct Account acc;
    int found = 0;

    while (fread(&acc, sizeof(acc), 1, fp) && !found) {
        if (acc.accNo == accNo) {
            printf("Account No: %d\nName: %s\nPhone: %s\nBalance: %.2f\n",
                   acc.accNo, acc.name, acc.phone, acc.balance);
            found = 1;
        }
    }

    if (!found)
        printf("Account not found.\n");

    fclose(fp);
}

void modifyAccount() {
    int accNo;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    FILE *fp = fopen(ACCOUNT_FILE, "rb+");
    struct Account acc;
    int found = 0;

    while (fread(&acc, sizeof(acc), 1, fp) && !found) {
        if (acc.accNo == accNo) {
            printf("Enter New Name: ");
            scanf(" %[^\n]", acc.name);
            printf("Enter New Phone: ");
            scanf(" %[^\n]", acc.phone);

            fseek(fp, -sizeof(acc), SEEK_CUR);
            fwrite(&acc, sizeof(acc), 1, fp);

            printf("Account Updated.\n");
            found = 1;
        }
    }

    if (!found)
        printf("Account not found.\n");

    fclose(fp);
}

void deleteAccount() {
    int accNo;

    printf("\nEnter Account Number to Delete: ");
    scanf("%d", &accNo);

    FILE *fp = fopen(ACCOUNT_FILE, "rb");
    FILE *temp = fopen("temp.dat", "wb");

    struct Account acc;
    int found = 0;

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.accNo == accNo)
            found = 1;
        else
            fwrite(&acc, sizeof(acc), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove(ACCOUNT_FILE);
    rename("temp.dat", ACCOUNT_FILE);

    if (found)
        printf("Account Deleted Successfully.\n");
    else
        printf("Account not found.\n");
}
