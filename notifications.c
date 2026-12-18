#include "notifications.h"
#include "file_management.h"

void notificationsMenu(const User *session) {
    int i;
    printf("\n--- Notifications ---\n");
    for (i = 0; i < g_feeCount; i++)
        if (g_fees[i].pending > 0.001f &&
            (!hasRole(session, ROLE_STUDENT) ||
             strcmp(g_fees[i].roll, session->linkedRoll) == 0))
            printf("Fee: %s has %.2f pending.\n",
                   g_fees[i].roll, g_fees[i].pending);
    for (i = 0; i < g_assignmentCount; i++)
        if (strcmp(g_assignments[i].submissionStatus, "Submitted") != 0 &&
            (!hasRole(session, ROLE_STUDENT) ||
             strcmp(g_assignments[i].roll, session->linkedRoll) == 0))
            printf("Assignment deadline: %s %s due %s.\n",
                   g_assignments[i].roll, g_assignments[i].subject,
                   g_assignments[i].deadline);
    for (i = 0; i < g_studentCount; i++) {
        int j, total = 0;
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
        if (total && points * 100.0f / total < 75.0f &&
            (!hasRole(session, ROLE_STUDENT) ||
             strcmp(g_students[i].roll, session->linkedRoll) == 0))
            printf("Attendance alert: %s is below 75%% (%.2f%%).\n",
                   g_students[i].roll, points * 100.0f / total);
    }
    for (i = 0; i < g_requestCount; i++)
        if (strcmp(g_requests[i].status, "Approved") == 0 &&
            (!hasRole(session, ROLE_STUDENT) ||
             strcmp(g_requests[i].roll, session->linkedRoll) == 0))
            printf("Announcement: Request ID %d was approved.\n",
                   g_requests[i].id);
}
