#include "file_management.h"
#include <sys/stat.h>
#include <sys/types.h>
#include <io.h>

Student g_students[MAX_STUDENTS];
int g_studentCount = 0;
Attendance g_attendance[MAX_RECORDS];
int g_attendanceCount = 0;
Examination g_exams[MAX_RECORDS];
int g_examCount = 0;
Assignment g_assignments[MAX_RECORDS];
int g_assignmentCount = 0;
FeePayment g_fees[MAX_RECORDS];
int g_feeCount = 0;
Timetable g_timetable[MAX_RECORDS];
int g_timetableCount = 0;
Request g_requests[MAX_RECORDS];
int g_requestCount = 0;

static void ensureDirectories(void) {
    mkdir(DATA_DIR);
    mkdir("backups");
}

static void loadBinary(const char *path, void *data, size_t recordSize,
                       int maxRecords, int *count) {
    FILE *file = fopen(path, "rb");
    if (!file)
        return;
    if (fread(count, sizeof(int), 1, file) != 1) {
        fclose(file);
        *count = 0;
        return;
    }
    if (*count < 0 || *count > maxRecords) {
        *count = 0;
        fclose(file);
        return;
    }
    if (*count > 0 && fread(data, recordSize, (size_t)*count, file) != (size_t)*count) {
        *count = 0;
    }
    fclose(file);
}

static void saveBinary(const char *path, const void *data, size_t recordSize,
                       int count) {
    FILE *file = fopen(path, "wb");
    if (!file) {
        printf("Error: could not write %s\n", path);
        return;
    }
    fwrite(&count, sizeof(int), 1, file);
    if (count > 0)
        fwrite(data, recordSize, (size_t)count, file);
    fclose(file);
}

void initializeSystem(void) {
    ensureDirectories();
    loadAllData();
}

void loadAllData(void) {
    loadBinary("data/students.dat", g_students, sizeof(Student),
               MAX_STUDENTS, &g_studentCount);
    loadBinary("data/attendance.dat", g_attendance, sizeof(Attendance),
               MAX_RECORDS, &g_attendanceCount);
    loadBinary("data/examinations.dat", g_exams, sizeof(Examination),
               MAX_RECORDS, &g_examCount);
    loadBinary("data/assignments.dat", g_assignments, sizeof(Assignment),
               MAX_RECORDS, &g_assignmentCount);
    loadBinary("data/fees.dat", g_fees, sizeof(FeePayment),
               MAX_RECORDS, &g_feeCount);
    loadBinary("data/timetable.dat", g_timetable, sizeof(Timetable),
               MAX_RECORDS, &g_timetableCount);
    loadBinary("data/requests.dat", g_requests, sizeof(Request),
               MAX_RECORDS, &g_requestCount);
}

void saveAllData(void) {
    ensureDirectories();
    saveBinary("data/students.dat", g_students, sizeof(Student), g_studentCount);
    saveBinary("data/attendance.dat", g_attendance, sizeof(Attendance), g_attendanceCount);
    saveBinary("data/examinations.dat", g_exams, sizeof(Examination), g_examCount);
    saveBinary("data/assignments.dat", g_assignments, sizeof(Assignment), g_assignmentCount);
    saveBinary("data/fees.dat", g_fees, sizeof(FeePayment), g_feeCount);
    saveBinary("data/timetable.dat", g_timetable, sizeof(Timetable), g_timetableCount);
    saveBinary("data/requests.dat", g_requests, sizeof(Request), g_requestCount);
}

int backupData(const char *reason) {
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    char name[160], destination[220];
    ensureDirectories();
    strftime(name, sizeof(name), "backups/backup_%Y%m%d_%H%M%S", local);
    mkdir(name);
    int i;
    const char *files[] = {
        "data/students.dat", "data/attendance.dat", "data/examinations.dat",
        "data/assignments.dat", "data/fees.dat", "data/timetable.dat",
        "data/requests.dat"
    };
    for (i = 0; i < 7; i++) {
        unsigned char buffer[4096];
        size_t bytes;
        const char *base = strrchr(files[i], '/');
        FILE *source, *out;
        base = base ? base + 1 : files[i];
        snprintf(destination, sizeof(destination), "%s/%s", name, base);
        source = fopen(files[i], "rb");
        if (source) {
            out = fopen(destination, "wb");
            if (!out) {
                fclose(source);
                continue;
            }
            while ((bytes = fread(buffer, 1, sizeof(buffer), source)) > 0)
                fwrite(buffer, 1, bytes, out);
            fclose(source);
            fclose(out);
        }
    }
    logActivity("SYSTEM", reason ? reason : "Created backup");
    printf("Backup created: %s\n", name);
    return 1;
}

int recoverLatestBackup(void) {
    char answer[4];
    char latest[220] = "";
    printf("Recovery replaces current data files with the latest backup.\n");
    readLine("Type YES to continue: ", answer, sizeof(answer));
    if (strcmp(answer, "YES") != 0) {
        printf("Recovery cancelled.\n");
        return 0;
    }
    {
        char pattern[260];
        struct _finddata_t found;
        intptr_t handle;
        snprintf(pattern, sizeof(pattern), "backups\\backup_*");
        handle = _findfirst(pattern, &found);
        if (handle == -1) {
            printf("No backup found.\n");
            return 0;
        }
        do {
            if (found.attrib & _A_SUBDIR &&
                strcmp(found.name, ".") != 0 && strcmp(found.name, "..") != 0)
                strcpy(latest, found.name);
        } while (_findnext(handle, &found) == 0);
        _findclose(handle);
    }
    if (latest[0] == '\0') {
        printf("No backup found.\n");
        return 0;
    }
    {
        const char *files[] = {
            "students.dat", "attendance.dat", "examinations.dat",
            "assignments.dat", "fees.dat", "timetable.dat", "requests.dat"
        };
        int i;
        for (i = 0; i < 7; i++) {
            char source[260], destination[260];
            FILE *in, *out;
            unsigned char buffer[4096];
            size_t bytes;
            snprintf(source, sizeof(source), "backups\\%s\\%s", latest, files[i]);
            snprintf(destination, sizeof(destination), "data\\%s", files[i]);
            in = fopen(source, "rb");
            if (!in)
                continue;
            out = fopen(destination, "wb");
            if (!out) {
                fclose(in);
                continue;
            }
            while ((bytes = fread(buffer, 1, sizeof(buffer), in)) > 0)
                fwrite(buffer, 1, bytes, out);
            fclose(in);
            fclose(out);
        }
    }
    loadAllData();
    logActivity("SYSTEM", "Recovered latest backup");
    printf("Recovery completed from %s.\n", latest);
    return 1;
}

void logActivity(const char *username, const char *operation) {
    FILE *file;
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    char timeText[30];
    ensureDirectories();
    strftime(timeText, sizeof(timeText), "%Y-%m-%d %H:%M:%S", local);
    file = fopen("data/activity.log", "a");
    if (file) {
        fprintf(file, "[%s] User=%s Operation=%s\n",
                timeText, username ? username : "UNKNOWN",
                operation ? operation : "Operation");
        fclose(file);
    }
}

void viewActivityLog(void) {
    FILE *file = fopen("data/activity.log", "r");
    char line[300];
    if (!file) {
        printf("No activity log found.\n");
        return;
    }
    printf("\n--- Activity Log ---\n");
    while (fgets(line, sizeof(line), file))
        printf("%s", line);
    fclose(file);
}
