#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NAME_LEN 80
#define DEPT_LEN 40
#define SECTION_LEN 4
#define CONTACT_LEN 20
#define TEXT_LEN 160
#define DATE_LEN 11
#define USER_LEN 30
#define PASSWORD_LEN 40
#define MAX_STUDENTS 1000
#define MAX_RECORDS 5000
#define DATA_DIR "data"

typedef enum {
    ROLE_NONE = 0,
    ROLE_ADMIN,
    ROLE_FACULTY,
    ROLE_STUDENT,
    ROLE_CR
} Role;

typedef struct {
    char username[USER_LEN];
    char password[PASSWORD_LEN];
    Role role;
    char linkedRoll[20];
} User;

typedef struct {
    char name[NAME_LEN];
    char roll[20];
    int age;
    char department[DEPT_LEN];
    int year;
    char section[SECTION_LEN];
    char contact[CONTACT_LEN];
    char status[16]; /* Active, Inactive, Transferred */
} Student;

typedef struct {
    char roll[20];
    char date[DATE_LEN];
    char status[12]; /* Present, Absent, Late, On Duty */
    char correctionReason[TEXT_LEN];
} Attendance;

typedef struct {
    char roll[20];
    char subject[40];
    char exam[30];
    float internal1;
    float internal2;
    float semester;
    float maxMarks;
} Examination;

typedef struct {
    char roll[20];
    char subject[40];
    char description[TEXT_LEN];
    char deadline[DATE_LEN];
    char submissionStatus[12]; /* Submitted, Pending, Late */
    char submittedDate[DATE_LEN];
} Assignment;

typedef struct {
    char roll[20];
    float totalFee;
    float amountPaid;
    float pending;
    char paymentDate[DATE_LEN];
    char receipt[30];
} FeePayment;

typedef struct {
    char section[SECTION_LEN];
    char day[12];
    char time[20];
    char subject[40];
    char faculty[NAME_LEN];
    char room[20];
} Timetable;

typedef struct {
    int id;
    char roll[20];
    char type[30];
    char details[TEXT_LEN];
    char date[DATE_LEN];
    char status[12]; /* Pending, Approved, Rejected */
    char remarks[TEXT_LEN];
} Request;

extern Student g_students[MAX_STUDENTS];
extern int g_studentCount;
extern Attendance g_attendance[MAX_RECORDS];
extern int g_attendanceCount;
extern Examination g_exams[MAX_RECORDS];
extern int g_examCount;
extern Assignment g_assignments[MAX_RECORDS];
extern int g_assignmentCount;
extern FeePayment g_fees[MAX_RECORDS];
extern int g_feeCount;
extern Timetable g_timetable[MAX_RECORDS];
extern int g_timetableCount;
extern Request g_requests[MAX_RECORDS];
extern int g_requestCount;

void trimNewline(char *text);
void readLine(const char *prompt, char *buffer, int size);
int readInt(const char *prompt, int min, int max);
float readFloat(const char *prompt, float min, float max);
void readDate(const char *prompt, char *date);
void clearInput(void);
const char *roleName(Role role);

#endif
