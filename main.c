#include <stdio.h>
#include "account.h"
#include "transaction.h"

int main() {
    int choice;

    do {
        printf("\n====== Banking Management System ======\n");
        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Balance Inquiry\n");
        printf("5. Modify Account\n");
        printf("6. Delete Account\n");
        printf("7. Transaction History\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: depositMoney(); break;
            case 3: withdrawMoney(); break;
            case 4: displayAccount(); break;
            case 5: modifyAccount(); break;
            case 6: deleteAccount(); break;
            case 7: transactionHistory(); break;
            case 0: printf("Exiting...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);

    return 0;
}
