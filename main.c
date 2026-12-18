#include "common.h"
#include "authentication.h"
#include "file_management.h"
#include "student.h"
#include "section.h"
#include "attendance.h"
#include "examination.h"
#include "assignment.h"
#include "fees.h"
#include "timetable.h"
#include "requests.h"
#include "notifications.h"
#include "reports.h"

static void printMenu(const User *session) {
    printf("\n===== Smart Student Management System =====\n");
    if (!session->username[0])
        printf("1 Login\n14 Exit\n");
    else {
        printf("Logged in: %s (%s)\n", session->username, roleName(session->role));
        printf("2 Student Management\n");
        printf("3 Section Management\n");
        printf("4 Attendance Management\n");
        printf("5 Examination Management\n");
        printf("6 Assignment Management\n");
        printf("7 Fee Management\n");
        printf("8 Timetable Management\n");
        printf("9 Requests and Complaints\n");
        printf("10 Notifications\n");
        printf("11 Reports and Analytics\n");
        if (hasRole(session, ROLE_ADMIN))
            printf("12 Backup and Recovery\n");
        printf("13 Logout\n14 Exit\n");
    }
}

static void backupMenu(const User *session) {
    (void)session;
    int choice;
    do {
        printf("\n--- Backup and Recovery ---\n");
        printf("1 Create backup\n2 Recover latest backup\n0 Back\n");
        choice = readInt("Choice: ", 0, 2);
        if (choice == 1)
            backupData("Manual backup");
        else if (choice == 2)
            recoverLatestBackup();
    } while (choice != 0);
}

int main(void) {
    User session;
    int choice;
    memset(&session, 0, sizeof(session));
    initializeSystem();
    initializeAuthentication();
    printf("Smart Student Management System\n");

    do {
        printMenu(&session);
        if (!session.username[0])
            choice = readInt("Choice: ", 1, 14);
        else
            choice = readInt("Choice: ", 2, 14);

        if (!session.username[0]) {
            if (choice == 1)
                loginUser(&session);
            else if (choice == 14)
                choice = 14;
            else
                printf("Please login first.\n");
            continue;
        }

        if (choice == 2) studentMenu(&session);
        else if (choice == 3) sectionMenu(&session);
        else if (choice == 4) attendanceMenu(&session);
        else if (choice == 5) examinationMenu(&session);
        else if (choice == 6) assignmentMenu(&session);
        else if (choice == 7) feeMenu(&session);
        else if (choice == 8) timetableMenu(&session);
        else if (choice == 9) requestMenu(&session);
        else if (choice == 10) notificationsMenu(&session);
        else if (choice == 11) reportsMenu(&session);
        else if (choice == 12 && hasRole(&session, ROLE_ADMIN))
            backupMenu(&session);
        else if (choice == 13)
            logoutUser(&session);
        else if (choice == 14)
            printf("Saving data and exiting...\n");
    } while (choice != 14);

    saveAllData();
    return 0;
}
