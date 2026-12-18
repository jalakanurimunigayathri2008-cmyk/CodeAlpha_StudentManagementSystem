#include "student.h"
#include "file_management.h"

int findStudentByRoll(const char *roll) {
    int i;
    for (i = 0; i < g_studentCount; i++)
        if (strcmp(g_students[i].roll, roll) == 0)
            return i;
    return -1;
}

void viewStudent(const Student *student) {
    printf("%-12s %-20s %-4d %-15s %-4d %-8s %-15s %-12s\n",
           student->roll, student->name, student->age,
           student->department, student->year, student->section,
           student->contact, student->status);
}

static void addStudent(const User *session) {
    Student s;
    char status[16];
    if (g_studentCount >= MAX_STUDENTS) {
        printf("Student capacity reached.\n");
        return;
    }
    memset(&s, 0, sizeof(s));
    readLine("Roll number: ", s.roll, sizeof(s.roll));
    if (findStudentByRoll(s.roll) >= 0) {
        printf("Duplicate roll number is not allowed.\n");
        return;
    }
    readLine("Name: ", s.name, sizeof(s.name));
    s.age = readInt("Age (12-100): ", 12, 100);
    readLine("Department: ", s.department, sizeof(s.department));
    s.year = readInt("Year (1-5): ", 1, 5);
    readLine("Section (A-Z): ", s.section, sizeof(s.section));
    if (strlen(s.section) != 1 || s.section[0] < 'A' || s.section[0] > 'Z') {
        printf("Invalid section. Use one letter A-Z.\n");
        return;
    }
    readLine("Contact number: ", s.contact, sizeof(s.contact));
    readLine("Status (Active/Inactive/Transferred): ", status, sizeof(status));
    if (strcmp(status, "Active") != 0 &&
        strcmp(status, "Inactive") != 0 &&
        strcmp(status, "Transferred") != 0) {
        printf("Invalid status.\n");
        return;
    }
    strcpy(s.status, status);
    g_students[g_studentCount++] = s;
    saveAllData();
    logActivity(session->username, "Added student");
    printf("Student added successfully.\n");
}

static void viewAllStudents(void) {
    int i;
    printf("\n%-12s %-20s %-4s %-15s %-4s %-8s %-15s %-12s\n",
           "Roll", "Name", "Age", "Department", "Year", "Section", "Contact", "Status");
    for (i = 0; i < g_studentCount; i++)
        viewStudent(&g_students[i]);
}

static void searchStudent(void) {
    char roll[20];
    int index;
    readLine("Enter roll number: ", roll, sizeof(roll));
    index = findStudentByRoll(roll);
    if (index < 0)
        printf("Student not found.\n");
    else
        viewStudent(&g_students[index]);
}

static void updateStudent(const User *session) {
    char roll[20];
    int index, choice;
    readLine("Enter roll number to update: ", roll, sizeof(roll));
    index = findStudentByRoll(roll);
    if (index < 0) {
        printf("Student not found.\n");
        return;
    }
    printf("1 Name  2 Age  3 Department  4 Year  5 Section  6 Contact  7 Status\n");
    choice = readInt("Choice: ", 1, 7);
    if (choice == 1)
        readLine("Name: ", g_students[index].name, sizeof(g_students[index].name));
    else if (choice == 2)
        g_students[index].age = readInt("Age: ", 12, 100);
    else if (choice == 3)
        readLine("Department: ", g_students[index].department, sizeof(g_students[index].department));
    else if (choice == 4)
        g_students[index].year = readInt("Year: ", 1, 5);
    else if (choice == 5) {
        readLine("Section: ", g_students[index].section, sizeof(g_students[index].section));
        if (strlen(g_students[index].section) != 1)
            printf("Invalid section; no change saved.\n");
    } else if (choice == 6)
        readLine("Contact: ", g_students[index].contact, sizeof(g_students[index].contact));
    else {
        readLine("Status: ", g_students[index].status, sizeof(g_students[index].status));
    }
    saveAllData();
    logActivity(session->username, "Updated student");
    printf("Student updated.\n");
}

static void deleteStudent(const User *session) {
    char roll[20], confirm[4];
    int index, i;
    readLine("Enter roll number to delete: ", roll, sizeof(roll));
    index = findStudentByRoll(roll);
    if (index < 0) {
        printf("Student not found.\n");
        return;
    }
    readLine("Type YES to confirm deletion: ", confirm, sizeof(confirm));
    if (strcmp(confirm, "YES") != 0) {
        printf("Deletion cancelled.\n");
        return;
    }
    for (i = index; i < g_studentCount - 1; i++)
        g_students[i] = g_students[i + 1];
    g_studentCount--;
    saveAllData();
    logActivity(session->username, "Deleted student");
    printf("Student deleted.\n");
}

void studentMenu(const User *session) {
    int choice;
    if (!hasRole(session, ROLE_ADMIN) && !hasRole(session, ROLE_FACULTY) &&
        !hasRole(session, ROLE_STUDENT) && !hasRole(session, ROLE_CR)) {
        printf("Please login first.\n");
        return;
    }
    do {
        printf("\n--- Student Management ---\n");
        if (hasRole(session, ROLE_STUDENT) || hasRole(session, ROLE_CR)) {
            printf("1 View all students\n");
            if (hasRole(session, ROLE_CR))
                printf("2 View section\n");
            printf("0 Back\n");
        } else {
            printf("1 Add\n2 View all\n3 Search\n4 Update\n5 Delete\n0 Back\n");
        }
        choice = readInt("Choice: ", 0, 5);
        if (hasRole(session, ROLE_ADMIN) || hasRole(session, ROLE_FACULTY)) {
            if (choice == 1) addStudent(session);
            else if (choice == 2) viewAllStudents();
            else if (choice == 3) searchStudent();
            else if (choice == 4) updateStudent(session);
            else if (choice == 5) deleteStudent(session);
        } else if (choice == 1) {
            if (hasRole(session, ROLE_STUDENT)) {
                int index = findStudentByRoll(session->linkedRoll);
                if (index >= 0) viewStudent(&g_students[index]);
            } else
                viewAllStudents();
        } else if (choice == 2 && hasRole(session, ROLE_CR))
            viewAllStudents();
    } while (choice != 0);
}
