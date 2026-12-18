#include "fees.h"
#include "file_management.h"
#include "student.h"

static void recordFee(const User *session) {
    char roll[20];
    float total, payment;
    int i, found = -1;
    readLine("Student roll: ", roll, sizeof(roll));
    if (findStudentByRoll(roll) < 0) {
        printf("Student not found.\n");
        return;
    }
    for (i = 0; i < g_feeCount; i++)
        if (strcmp(g_fees[i].roll, roll) == 0) {
            found = i;
            break;
        }
    if (found < 0) {
        total = readFloat("Total fee: ", 0.0f, 10000000.0f);
        g_fees[g_feeCount].roll[0] = '\0';
        strcpy(g_fees[g_feeCount].roll, roll);
        g_fees[g_feeCount].totalFee = total;
        g_fees[g_feeCount].amountPaid = 0.0f;
        g_fees[g_feeCount].pending = total;
        found = g_feeCount++;
    }
    payment = readFloat("Partial payment amount: ", 0.01f, g_fees[found].pending);
    g_fees[found].amountPaid += payment;
    g_fees[found].pending = g_fees[found].totalFee - g_fees[found].amountPaid;
    readDate("Payment date (YYYY-MM-DD): ", g_fees[found].paymentDate);
    readLine("Receipt number: ", g_fees[found].receipt, sizeof(g_fees[found].receipt));
    saveAllData();
    logActivity(session->username, "Recorded fee payment");
    printf("Payment recorded. Pending: %.2f\n", g_fees[found].pending);
}

static void history(void) {
    char roll[20];
    int i;
    readLine("Student roll: ", roll, sizeof(roll));
    for (i = 0; i < g_feeCount; i++)
        if (strcmp(g_fees[i].roll, roll) == 0)
            printf("Total:%.2f Paid:%.2f Pending:%.2f Date:%s Receipt:%s\n",
                   g_fees[i].totalFee, g_fees[i].amountPaid,
                   g_fees[i].pending, g_fees[i].paymentDate, g_fees[i].receipt);
}

static void pendingReport(void) {
    int i;
    printf("\n%-12s %-12s %-12s %-12s\n",
           "Roll", "Total", "Paid", "Pending");
    for (i = 0; i < g_feeCount; i++)
        if (g_fees[i].pending > 0.001f)
            printf("%-12s %-12.2f %-12.2f %-12.2f\n",
                   g_fees[i].roll, g_fees[i].totalFee,
                   g_fees[i].amountPaid, g_fees[i].pending);
}

void feeMenu(const User *session) {
    int choice;
    do {
        printf("\n--- Fee Management ---\n");
        if (hasRole(session, ROLE_ADMIN))
            printf("1 Record partial payment\n");
        printf("2 Payment history\n3 Pending fee report\n0 Back\n");
        choice = readInt("Choice: ", 0, 3);
        if (choice == 1 && hasRole(session, ROLE_ADMIN))
            recordFee(session);
        else if (choice == 1)
            printf("Unauthorized.\n");
        else if (choice == 2)
            history();
        else if (choice == 3)
            pendingReport();
    } while (choice != 0);
}
