#include "assignment.h"
#include "file_management.h"
#include "student.h"

static void addAssignment(const User *session) {
    Assignment a;
    memset(&a, 0, sizeof(a));
    readLine("Student roll: ", a.roll, sizeof(a.roll));
    if (findStudentByRoll(a.roll) < 0) {
        printf("Student not found.\n");
        return;
    }
    readLine("Subject: ", a.subject, sizeof(a.subject));
    readLine("Description: ", a.description, sizeof(a.description));
    readDate("Deadline (YYYY-MM-DD): ", a.deadline);
    strcpy(a.submissionStatus, "Pending");
    g_assignments[g_assignmentCount++] = a;
    saveAllData();
    logActivity(session->username, "Added assignment");
    printf("Assignment added.\n");
}

static void updateSubmission(const User *session) {
    char roll[20], subject[40], status[12], submitted[DATE_LEN];
    int i, found = 0;
    readLine("Student roll: ", roll, sizeof(roll));
    readLine("Subject: ", subject, sizeof(subject));
    readLine("Status (Submitted/Pending/Late): ", status, sizeof(status));
    if (strcmp(status, "Submitted") && strcmp(status, "Pending") &&
        strcmp(status, "Late")) {
        printf("Invalid status.\n");
        return;
    }
    if (strcmp(status, "Submitted") == 0)
        readDate("Submission date (YYYY-MM-DD): ", submitted);
    else
        submitted[0] = '\0';
    for (i = 0; i < g_assignmentCount; i++) {
        if (strcmp(g_assignments[i].roll, roll) == 0 &&
            strcmp(g_assignments[i].subject, subject) == 0) {
            strcpy(g_assignments[i].submissionStatus, status);
            strcpy(g_assignments[i].submittedDate, submitted);
            found = 1;
        }
    }
    if (!found) {
        printf("Assignment not found.\n");
        return;
    }
    saveAllData();
    logActivity(session->username, "Updated assignment submission");
    printf("Submission updated.\n");
}

static void reports(void) {
    char roll[20];
    int i, mode;
    printf("1 Student report  2 Overdue list\n");
    mode = readInt("Choice: ", 1, 2);
    if (mode == 1) {
        readLine("Student roll: ", roll, sizeof(roll));
        for (i = 0; i < g_assignmentCount; i++)
            if (strcmp(g_assignments[i].roll, roll) == 0)
                printf("%-15s %-15s Deadline:%s Status:%s\n",
                       g_assignments[i].subject, g_assignments[i].description,
                       g_assignments[i].deadline, g_assignments[i].submissionStatus);
    } else {
        char today[DATE_LEN];
        readDate("Today's date (YYYY-MM-DD): ", today);
        for (i = 0; i < g_assignmentCount; i++)
            if (strcmp(g_assignments[i].submissionStatus, "Submitted") != 0 &&
                strcmp(g_assignments[i].deadline, today) < 0)
                printf("OVERDUE %-12s %-15s Deadline:%s Status:%s\n",
                       g_assignments[i].roll, g_assignments[i].subject,
                       g_assignments[i].deadline, g_assignments[i].submissionStatus);
    }
}

void assignmentMenu(const User *session) {
    int choice;
    do {
        printf("\n--- Assignment Management ---\n");
        if (hasAdminOrFaculty(session))
            printf("1 Add assignment\n2 Update submission\n");
        printf("3 Assignment reports\n0 Back\n");
        choice = readInt("Choice: ", 0, 3);
        if (choice == 1 && hasAdminOrFaculty(session))
            addAssignment(session);
        else if (choice == 2 && hasAdminOrFaculty(session))
            updateSubmission(session);
        else if (choice == 3)
            reports();
        else if (choice == 1 || choice == 2)
            printf("Unauthorized.\n");
    } while (choice != 0);
}
