#include "requests.h"
#include "file_management.h"
#include "student.h"

static void submitRequest(const User *session) {
    Request r;
    int nextId = 1, i;
    memset(&r, 0, sizeof(r));
    for (i = 0; i < g_requestCount; i++)
        if (g_requests[i].id >= nextId)
            nextId = g_requests[i].id + 1;
    r.id = nextId;
    if (session->linkedRoll[0] != '\0')
        strcpy(r.roll, session->linkedRoll);
    else
        readLine("Student roll: ", r.roll, sizeof(r.roll));
    if (findStudentByRoll(r.roll) < 0) {
        printf("Student not found.\n");
        return;
    }
    readLine("Type (Leave/Bonafide/ID Card/Complaint): ", r.type, sizeof(r.type));
    if (strcmp(r.type, "Leave") && strcmp(r.type, "Bonafide") &&
        strcmp(r.type, "ID Card") && strcmp(r.type, "Complaint")) {
        printf("Invalid request type.\n");
        return;
    }
    readLine("Details: ", r.details, sizeof(r.details));
    readDate("Date (YYYY-MM-DD): ", r.date);
    strcpy(r.status, "Pending");
    g_requests[g_requestCount++] = r;
    saveAllData();
    logActivity(session->username, "Submitted request");
    printf("Request submitted with ID %d.\n", r.id);
}

static void manageRequest(const User *session) {
    int id, i;
    char status[12], remarks[TEXT_LEN];
    id = readInt("Request ID: ", 1, 1000000);
    for (i = 0; i < g_requestCount; i++)
        if (g_requests[i].id == id) {
            readLine("Status (Pending/Approved/Rejected): ",
                     status, sizeof(status));
            if (strcmp(status, "Pending") && strcmp(status, "Approved") &&
                strcmp(status, "Rejected")) {
                printf("Invalid status.\n");
                return;
            }
            readLine("Remarks: ", remarks, sizeof(remarks));
            strcpy(g_requests[i].status, status);
            strcpy(g_requests[i].remarks, remarks);
            saveAllData();
            logActivity(session->username, "Updated request status");
            printf("Request updated.\n");
            return;
        }
    printf("Request not found.\n");
}

static void viewRequests(const User *session) {
    int i;
    for (i = 0; i < g_requestCount; i++) {
        if (hasRole(session, ROLE_STUDENT) &&
            strcmp(g_requests[i].roll, session->linkedRoll) != 0)
            continue;
        printf("ID:%d Roll:%s Type:%s Status:%s Date:%s Details:%s Remarks:%s\n",
               g_requests[i].id, g_requests[i].roll, g_requests[i].type,
               g_requests[i].status, g_requests[i].date,
               g_requests[i].details, g_requests[i].remarks);
    }
}

void requestMenu(const User *session) {
    int choice;
    do {
        printf("\n--- Requests and Complaints ---\n");
        if (!hasRole(session, ROLE_FACULTY))
            printf("1 Submit request\n");
        printf("2 View requests\n");
        if (hasAdminOrFaculty(session))
            printf("3 Approve/reject/update request\n");
        printf("0 Back\n");
        choice = readInt("Choice: ", 0, 3);
        if (choice == 1 && !hasRole(session, ROLE_FACULTY))
            submitRequest(session);
        else if (choice == 2)
            viewRequests(session);
        else if (choice == 3 && hasAdminOrFaculty(session))
            manageRequest(session);
        else if (choice == 1 || choice == 3)
            printf("Unauthorized.\n");
    } while (choice != 0);
}
