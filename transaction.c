#include <stdio.h>
#include <string.h>
#include <time.h>
#include "transaction.h"

void logTransaction(int accNo, char type, float amount) {
    struct Transaction t;

    t.accNo = accNo;
    t.type = type;
    t.amount = amount;

    time_t now = time(NULL);
    strcpy(t.date, ctime(&now));

    FILE *fp = fopen(TRANS_FILE, "ab");
    fwrite(&t, sizeof(t), 1, fp);
    fclose(fp);
}

void transactionHistory() {
    int accNo;

    printf("\nEnter Account Number for History: ");
    scanf("%d", &accNo);

    FILE *fp = fopen(TRANS_FILE, "rb");
    struct Transaction t;
    int found = 0;

    printf("\n--- Transaction History ---\n");

    while (fread(&t, sizeof(t), 1, fp)) {
        if (t.accNo == accNo) {
            printf("%sType: %c  Amount: %.2f\n",
                   t.date, t.type, t.amount);
            found = 1;
        }
    }

    if (!found)
        printf("No transactions found.\n");

    fclose(fp);
}
