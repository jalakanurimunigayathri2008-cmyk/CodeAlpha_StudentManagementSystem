#include "timetable.h"
#include "file_management.h"

static int clashExists(const Timetable *t) {
    int i;
    for (i = 0; i < g_timetableCount; i++)
        if (strcmp(g_timetable[i].day, t->day) == 0 &&
            strcmp(g_timetable[i].time, t->time) == 0 &&
            (strcmp(g_timetable[i].section, t->section) == 0 ||
             strcmp(g_timetable[i].room, t->room) == 0 ||
             strcmp(g_timetable[i].faculty, t->faculty) == 0))
            return 1;
    return 0;
}

static void addTimetable(const User *session) {
    Timetable t;
    memset(&t, 0, sizeof(t));
    readLine("Section: ", t.section, sizeof(t.section));
    readLine("Day: ", t.day, sizeof(t.day));
    readLine("Time (HH:MM-HH:MM): ", t.time, sizeof(t.time));
    readLine("Subject: ", t.subject, sizeof(t.subject));
    readLine("Faculty: ", t.faculty, sizeof(t.faculty));
    readLine("Room: ", t.room, sizeof(t.room));
    if (clashExists(&t)) {
        printf("Timetable clash detected. Entry not added.\n");
        return;
    }
    g_timetable[g_timetableCount++] = t;
    saveAllData();
    logActivity(session->username, "Added timetable");
    printf("Timetable entry added.\n");
}

static void sectionTimetable(void) {
    char section[SECTION_LEN];
    int i;
    readLine("Section: ", section, sizeof(section));
    printf("\n%-12s %-18s %-20s %-15s %-12s\n",
           "Day", "Time", "Subject", "Faculty", "Room");
    for (i = 0; i < g_timetableCount; i++)
        if (strcmp(g_timetable[i].section, section) == 0)
            printf("%-12s %-18s %-20s %-15s %-12s\n",
                   g_timetable[i].day, g_timetable[i].time,
                   g_timetable[i].subject, g_timetable[i].faculty,
                   g_timetable[i].room);
}

void timetableMenu(const User *session) {
    int choice;
    do {
        printf("\n--- Timetable Management ---\n");
        if (hasAdminOrFaculty(session))
            printf("1 Add timetable\n");
        printf("2 View section timetable\n0 Back\n");
        choice = readInt("Choice: ", 0, 2);
        if (choice == 1 && hasAdminOrFaculty(session))
            addTimetable(session);
        else if (choice == 1)
            printf("Unauthorized.\n");
        else if (choice == 2)
            sectionTimetable();
    } while (choice != 0);
}
