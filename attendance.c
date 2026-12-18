#include "attendance.h"
#include "file_management.h"
#include "student.h"

static int duplicateAttendance(const char *roll, const char *date) {
    int i;
    for (i = 0; i < g_attendanceCount; i++)
        if (strcmp(g_attendance[i].roll, roll) == 0 &&
            strcmp(g_attendance[i].date, date) == 0)
            return i;
    return -1;
}

static void markAttendance(const User *session) {
    char roll[20], date[DATE_LEN], status[12];
    Attendance record;
    readLine("Student roll: ", roll, sizeof(roll));
    if (findStudentByRoll(roll) < 0) {
        printf("Student not found.\n");
        return;
    }
    readDate("Date (YYYY-MM-DD): ", date);
    if (duplicateAttendance(roll, date) >= 0) {
        printf("Attendance already exists for this student and date.\n");
        return;
    }
    readLine("Status (Present/Absent/Late/On Duty): ", status, sizeof(status));
    if (strcmp(status, "Present") && strcmp(status, "Absent") &&
        strcmp(status, "Late") && strcmp(status, "On Duty")) {
        printf("Invalid attendance status.\n");
        return;
    }
    strcpy(record.roll, roll);
    strcpy(record.date, date);
    strcpy(record.status, status);
    record.correctionReason[0] = '\0';
    g_attendance[g_attendanceCount++] = record;
    saveAllData();
    logActivity(session->username, "Marked attendance");
    printf("Attendance recorded.\n");
}

static void dailyReport(void) {
    char date[DATE_LEN];
    int i, present = 0, absent = 0, late = 0, duty = 0;
    readDate("Date (YYYY-MM-DD): ", date);
    for (i = 0; i < g_attendanceCount; i++) {
        if (strcmp(g_attendance[i].date, date) == 0) {
            printf("%-12s %-10s\n", g_attendance[i].roll, g_attendance[i].status);
            if (strcmp(g_attendance[i].status, "Present") == 0) present++;
            else if (strcmp(g_attendance[i].status, "Absent") == 0) absent++;
            else if (strcmp(g_attendance[i].status, "Late") == 0) late++;
            else duty++;
        }
    }
    printf("Present:%d Absent:%d Late:%d OnDuty:%d\n", present, absent, late, duty);
}

static void monthlyReport(void) {
    char month[8];
    int i;
    readLine("Month (YYYY-MM): ", month, sizeof(month));
    if (strlen(month) != 7) {
        printf("Invalid month.\n");
        return;
    }
    for (i = 0; i < g_attendanceCount; i++)
        if (strncmp(g_attendance[i].date, month, 7) == 0)
            printf("%-12s %-12s %-10s\n", g_attendance[i].roll,
                   g_attendance[i].date, g_attendance[i].status);
}

static void studentPercentage(const char *roll) {
    int i, total = 0;
    float points = 0.0f;
    for (i = 0; i < g_attendanceCount; i++) {
        if (strcmp(g_attendance[i].roll, roll) == 0) {
            total++;
            if (strcmp(g_attendance[i].status, "Present") == 0) points += 1.0f;
            else if (strcmp(g_attendance[i].status, "Late") == 0) points += 0.75f;
            else if (strcmp(g_attendance[i].status, "On Duty") == 0) points += 1.0f;
        }
    }
    if (total == 0)
        printf("No attendance records for %s.\n", roll);
    else
        printf("%s: %.2f%% (%d records)\n", roll, points * 100.0f / total, total);
}

static void percentageReport(void) {
    char roll[20];
    readLine("Student roll: ", roll, sizeof(roll));
    studentPercentage(roll);
}

static void lowAttendance(void) {
    int i, j;
    for (i = 0; i < g_studentCount; i++) {
        int total = 0;
        float points = 0.0f;
        for (j = 0; j < g_attendanceCount; j++) {
            if (strcmp(g_attendance[j].roll, g_students[i].roll) == 0) {
                total++;
                if (strcmp(g_attendance[j].status, "Present") == 0 ||
                    strcmp(g_attendance[j].status, "On Duty") == 0)
                    points += 1.0f;
                else if (strcmp(g_attendance[j].status, "Late") == 0)
                    points += 0.75f;
            }
        }
        if (total > 0 && points * 100.0f / total < 75.0f)
            printf("%s %s: %.2f%%\n", g_students[i].roll,
                   g_students[i].name, points * 100.0f / total);
    }
}

static void correctAttendance(const User *session) {
    char roll[20], date[DATE_LEN], status[12], reason[TEXT_LEN];
    int index;
    readLine("Student roll: ", roll, sizeof(roll));
    readDate("Date (YYYY-MM-DD): ", date);
    index = duplicateAttendance(roll, date);
    if (index < 0) {
        printf("Record not found.\n");
        return;
    }
    readLine("Correct status: ", status, sizeof(status));
    if (strcmp(status, "Present") && strcmp(status, "Absent") &&
        strcmp(status, "Late") && strcmp(status, "On Duty")) {
        printf("Invalid status.\n");
        return;
    }
    readLine("Reason for correction: ", reason, sizeof(reason));
    strcpy(g_attendance[index].status, status);
    strcpy(g_attendance[index].correctionReason, reason);
    saveAllData();
    logActivity(session->username, "Corrected attendance");
    printf("Attendance corrected.\n");
}

void attendanceMenu(const User *session) {
    int choice;
    do {
        printf("\n--- Attendance ---\n");
        printf("1 Mark attendance\n2 Daily report\n3 Monthly report\n");
        printf("4 Student percentage\n5 Below 75%%\n");
        if (hasRole(session, ROLE_ADMIN) || hasRole(session, ROLE_FACULTY))
            printf("6 Correct record\n");
        printf("0 Back\n");
        choice = readInt("Choice: ", 0, 6);
        if (choice == 1 && (hasAdminOrFaculty(session) || hasRole(session, ROLE_CR)))
            markAttendance(session);
        else if (choice == 1)
            printf("Unauthorized.\n");
        else if (choice == 2) dailyReport();
        else if (choice == 3) monthlyReport();
        else if (choice == 4) percentageReport();
        else if (choice == 5) lowAttendance();
        else if (choice == 6 && hasAdminOrFaculty(session))
            correctAttendance(session);
    } while (choice != 0);
}
