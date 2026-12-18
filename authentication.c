#include "authentication.h"
#include "file_management.h"

static User users[100];
static int userCount = 0;
static void saveUsers(void);

static void ensureDefaultUsers(void) {
    if (userCount == 0) {
        strcpy(users[0].username, "admin");
        strcpy(users[0].password, "admin123");
        users[0].role = ROLE_ADMIN;
        users[0].linkedRoll[0] = '\0';
        strcpy(users[1].username, "faculty");
        strcpy(users[1].password, "faculty123");
        users[1].role = ROLE_FACULTY;
        users[1].linkedRoll[0] = '\0';
        strcpy(users[2].username, "student");
        strcpy(users[2].password, "student123");
        users[2].role = ROLE_STUDENT;
        strcpy(users[2].linkedRoll, "CS101");
        strcpy(users[3].username, "cr");
        strcpy(users[3].password, "cr123");
        users[3].role = ROLE_CR;
        strcpy(users[3].linkedRoll, "CS101");
        userCount = 4;
    }
}

void initializeAuthentication(void) {
    FILE *file = fopen("data/users.dat", "rb");
    if (file) {
        fread(&userCount, sizeof(int), 1, file);
        if (userCount > 0 && userCount <= 100)
            fread(users, sizeof(User), (size_t)userCount, file);
        else
            userCount = 0;
        fclose(file);
    }
    ensureDefaultUsers();
    saveUsers();
}

static void saveUsers(void) {
    FILE *file = fopen("data/users.dat", "wb");
    if (file) {
        fwrite(&userCount, sizeof(int), 1, file);
        if (userCount > 0)
            fwrite(users, sizeof(User), (size_t)userCount, file);
        fclose(file);
    }
}

int loginUser(User *session) {
    char username[USER_LEN], password[PASSWORD_LEN];
    int i;
    readLine("Username: ", username, sizeof(username));
    readLine("Password: ", password, sizeof(password));
    for (i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0 &&
            strcmp(users[i].password, password) == 0) {
            *session = users[i];
            logActivity(username, "Login successful");
            printf("Welcome, %s (%s).\n", username, roleName(users[i].role));
            return 1;
        }
    }
    logActivity(username, "Login failed");
    printf("Invalid username or password.\n");
    return 0;
}

void logoutUser(User *session) {
    if (session->username[0] != '\0')
        logActivity(session->username, "Logout");
    memset(session, 0, sizeof(*session));
}

int hasRole(const User *session, Role role) {
    return session->role == role;
}

int hasAdminOrFaculty(const User *session) {
    return session->role == ROLE_ADMIN || session->role == ROLE_FACULTY;
}

void listUsers(void) {
    int i;
    ensureDefaultUsers();
    saveUsers();
    printf("\n%-20s %-20s\n", "Username", "Role");
    for (i = 0; i < userCount; i++)
        printf("%-20s %-20s\n", users[i].username, roleName(users[i].role));
}
