#include "section.h"
#include "file_management.h"
#include "student.h"

void sectionMenu(const User *session) {
    int choice;
    do {
        printf("\n--- Section Management ---\n");
        printf("1 Create/manage section display\n");
        printf("2 Assign student to section\n");
        printf("3 Transfer student between sections\n");
        printf("4 Section-wise lists and counts\n");
        printf("0 Back\n");
        choice = readInt("Choice: ", 0, 4);
        if (choice == 1) {
            char section[SECTION_LEN];
            readLine("Section letter (A-Z): ", section, sizeof(section));
            if (strlen(section) == 1 && section[0] >= 'A' && section[0] <= 'Z')
                printf("Section %s is available for assignment.\n", section);
            else
                printf("Invalid section.\n");
        } else if (choice >= 2 && choice <= 3) {
            if (!hasAdminOrFaculty(session)) {
                printf("Unauthorized.\n");
                continue;
            }
            char roll[20], section[SECTION_LEN];
            readLine("Student roll: ", roll, sizeof(roll));
            int index = findStudentByRoll(roll);
            if (index < 0) {
                printf("Student not found.\n");
                continue;
            }
            readLine("Destination section: ", section, sizeof(section));
            if (strlen(section) != 1 || section[0] < 'A' || section[0] > 'Z') {
                printf("Invalid section.\n");
                continue;
            }
            strcpy(g_students[index].section, section);
            saveAllData();
            logActivity(session->username,
                        choice == 2 ? "Assigned section" : "Transferred section");
            printf("Section updated.\n");
        } else if (choice == 4) {
            char section[SECTION_LEN];
            int i, count = 0;
            readLine("Section: ", section, sizeof(section));
            printf("\nStudents in section %s:\n", section);
            for (i = 0; i < g_studentCount; i++)
                if (strcmp(g_students[i].section, section) == 0) {
                    count++;
                    viewStudent(&g_students[i]);
                }
            printf("Count: %d\n", count);
        }
    } while (choice != 0);
}
