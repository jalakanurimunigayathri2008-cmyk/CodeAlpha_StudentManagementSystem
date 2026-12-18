#include "examination.h"
#include "file_management.h"
#include "student.h"

static char gradeFor(float percentage) {
    if (percentage >= 90.0f) return 'A';
    if (percentage >= 80.0f) return 'B';
    if (percentage >= 70.0f) return 'C';
    if (percentage >= 60.0f) return 'D';
    if (percentage >= 40.0f) return 'E';
    return 'F';
}

static void addMarks(const User *session) {
    Examination e;
    memset(&e, 0, sizeof(e));
    readLine("Student roll: ", e.roll, sizeof(e.roll));
    if (findStudentByRoll(e.roll) < 0) {
        printf("Student not found.\n");
        return;
    }
    readLine("Subject: ", e.subject, sizeof(e.subject));
    readLine("Exam name: ", e.exam, sizeof(e.exam));
    e.maxMarks = readFloat("Maximum marks: ", 1.0f, 1000.0f);
    e.internal1 = readFloat("Internal 1 marks: ", 0.0f, e.maxMarks);
    e.internal2 = readFloat("Internal 2 marks: ", 0.0f, e.maxMarks);
    e.semester = readFloat("Semester marks: ", 0.0f, e.maxMarks);
    g_exams[g_examCount++] = e;
    saveAllData();
    logActivity(session->username, "Recorded examination marks");
    printf("Marks recorded.\n");
}

static void viewMarks(void) {
    int i;
    char roll[20];
    readLine("Student roll: ", roll, sizeof(roll));
    printf("\n%-20s %-12s %-8s %-8s %-8s %-8s %-6s\n",
           "Subject", "Exam", "I1", "I2", "Sem", "Total", "Grade");
    for (i = 0; i < g_examCount; i++) {
        if (strcmp(g_exams[i].roll, roll) == 0) {
            float total = g_exams[i].internal1 + g_exams[i].internal2 +
                          g_exams[i].semester;
            float percentage = total * 100.0f / (g_exams[i].maxMarks * 3.0f);
            printf("%-20s %-12s %-8.1f %-8.1f %-8.1f %-8.1f %-6c\n",
                   g_exams[i].subject, g_exams[i].exam,
                   g_exams[i].internal1, g_exams[i].internal2,
                   g_exams[i].semester, total, gradeFor(percentage));
        }
    }
}

static void subjectPerformance(void) {
    char subject[40];
    int i, count = 0;
    float sum = 0.0f;
    readLine("Subject: ", subject, sizeof(subject));
    for (i = 0; i < g_examCount; i++) {
        if (strcmp(g_exams[i].subject, subject) == 0) {
            float total = g_exams[i].internal1 + g_exams[i].internal2 +
                          g_exams[i].semester;
            float percentage = total * 100.0f / (g_exams[i].maxMarks * 3.0f);
            sum += percentage;
            count++;
            printf("%s %s %.2f%% %s\n", g_exams[i].roll,
                   percentage >= 40.0f ? "PASS" : "FAIL",
                   percentage, percentage >= 40.0f ? "" : "(improve)");
        }
    }
    if (count)
        printf("Subject average: %.2f%%\n", sum / count);
    else
        printf("No records for that subject.\n");
}

static void toppers(void) {
    int i, j;
    typedef struct { char roll[20]; float score; } Score;
    Score scores[MAX_RECORDS];
    int count = 0;
    for (i = 0; i < g_examCount && count < MAX_RECORDS; i++) {
        float total = g_exams[i].internal1 + g_exams[i].internal2 +
                      g_exams[i].semester;
        float percentage = total * 100.0f / (g_exams[i].maxMarks * 3.0f);
        int found = -1;
        for (j = 0; j < count; j++)
            if (strcmp(scores[j].roll, g_exams[i].roll) == 0) {
                found = j;
                break;
            }
        if (found >= 0)
            scores[found].score += percentage;
        else {
            strcpy(scores[count].roll, g_exams[i].roll);
            scores[count].score = percentage;
            count++;
        }
    }
    for (i = 0; i < count - 1; i++)
        for (j = i + 1; j < count; j++)
            if (scores[j].score > scores[i].score) {
                Score temp = scores[i];
                scores[i] = scores[j];
                scores[j] = temp;
            }
    printf("\nTop students:\n");
    for (i = 0; i < count && i < 10; i++)
        printf("%d. %s - %.2f aggregate points\n", i + 1,
               scores[i].roll, scores[i].score);
}

void examinationMenu(const User *session) {
    int choice;
    do {
        printf("\n--- Examination Management ---\n");
        if (hasAdminOrFaculty(session))
            printf("1 Add/record marks\n");
        printf("2 View student marks\n3 Subject performance\n4 Topper list\n0 Back\n");
        choice = readInt("Choice: ", 0, 4);
        if (choice == 1 && hasAdminOrFaculty(session))
            addMarks(session);
        else if (choice == 2)
            viewMarks();
        else if (choice == 3)
            subjectPerformance();
        else if (choice == 4)
            toppers();
        else if (choice == 1)
            printf("Unauthorized.\n");
    } while (choice != 0);
}
