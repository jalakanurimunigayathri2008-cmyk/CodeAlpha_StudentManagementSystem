#include "reports.h"
#include "file_management.h"

void reportsMenu(const User *session) {
    (void)session;
    int choice;
    do {
        printf("\n--- Reports and Analytics ---\n");
        printf("1 Total students\n2 Department-wise count\n");
        printf("3 Section-wise count\n4 Low attendance\n");
        printf("5 Low marks\n6 Pending fees\n7 Topper summary\n0 Back\n");
        choice = readInt("Choice: ", 0, 7);
        if (choice == 1)
            printf("Total active records: %d\n", g_studentCount);
        else if (choice == 2) {
            int i, j, count;
            for (i = 0; i < g_studentCount; i++) {
                int duplicate = 0;
                for (j = 0; j < i; j++)
                    if (strcmp(g_students[i].department,
                               g_students[j].department) == 0)
                        duplicate = 1;
                if (duplicate)
                    continue;
                count = 0;
                for (j = 0; j < g_studentCount; j++)
                    if (strcmp(g_students[i].department,
                               g_students[j].department) == 0)
                        count++;
                printf("%s: %d\n", g_students[i].department, count);
            }
        } else if (choice == 3) {
            int i, j, count;
            for (i = 0; i < g_studentCount; i++) {
                int duplicate = 0;
                for (j = 0; j < i; j++)
                    if (strcmp(g_students[i].section,
                               g_students[j].section) == 0)
                        duplicate = 1;
                if (duplicate)
                    continue;
                count = 0;
                for (j = 0; j < g_studentCount; j++)
                    if (strcmp(g_students[i].section,
                               g_students[j].section) == 0)
                        count++;
                printf("Section %s: %d\n", g_students[i].section, count);
            }
        } else if (choice == 4) {
            int i, j;
            for (i = 0; i < g_studentCount; i++) {
                int total = 0;
                float points = 0.0f;
                for (j = 0; j < g_attendanceCount; j++)
                    if (strcmp(g_students[i].roll, g_attendance[j].roll) == 0) {
                        total++;
                        if (strcmp(g_attendance[j].status, "Present") == 0 ||
                            strcmp(g_attendance[j].status, "On Duty") == 0)
                            points++;
                        else if (strcmp(g_attendance[j].status, "Late") == 0)
                            points += 0.75f;
                    }
                if (total && points * 100.0f / total < 75.0f)
                    printf("%s %s %.2f%%\n", g_students[i].roll,
                           g_students[i].name, points * 100.0f / total);
            }
        } else if (choice == 5) {
            int i;
            for (i = 0; i < g_examCount; i++) {
                float percentage =
                    (g_exams[i].internal1 + g_exams[i].internal2 +
                     g_exams[i].semester) * 100.0f /
                    (g_exams[i].maxMarks * 3.0f);
                if (percentage < 40.0f)
                    printf("%s %s %.2f%% - needs improvement\n",
                           g_exams[i].roll, g_exams[i].subject, percentage);
            }
        } else if (choice == 6) {
            int i;
            for (i = 0; i < g_feeCount; i++)
                if (g_fees[i].pending > 0.001f)
                    printf("%s pending %.2f\n", g_fees[i].roll, g_fees[i].pending);
        } else if (choice == 7) {
            int i;
            float best = -1.0f;
            char bestRoll[20] = "";
            for (i = 0; i < g_examCount; i++) {
                float p = (g_exams[i].internal1 + g_exams[i].internal2 +
                           g_exams[i].semester) * 100.0f /
                          (g_exams[i].maxMarks * 3.0f);
                if (p > best) {
                    best = p;
                    strcpy(bestRoll, g_exams[i].roll);
                }
            }
            if (best >= 0.0f)
                printf("Highest recorded result: %s %.2f%%\n", bestRoll, best);
            else
                printf("No marks records.\n");
        }
    } while (choice != 0);
}
