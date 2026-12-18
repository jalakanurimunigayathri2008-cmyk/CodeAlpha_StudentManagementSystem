#include "common.h"

void trimNewline(char *text) {
    size_t length;
    if (!text)
        return;
    length = strlen(text);
    while (length > 0 && (text[length - 1] == '\n' || text[length - 1] == '\r'))
        text[--length] = '\0';
}

void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
}

void readLine(const char *prompt, char *buffer, int size) {
    for (;;) {
        printf("%s", prompt);
        if (fgets(buffer, size, stdin)) {
            trimNewline(buffer);
            if (buffer[0] != '\0')
                return;
        }
        printf("Input cannot be empty. Please try again.\n");
    }
}

int readInt(const char *prompt, int min, int max) {
    char line[40];
    char *end;
    long value;
    for (;;) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin)) {
            trimNewline(line);
            value = strtol(line, &end, 10);
            if (end != line && *end == '\0' && value >= min && value <= max)
                return (int)value;
        }
        printf("Enter a whole number from %d to %d.\n", min, max);
    }
}

float readFloat(const char *prompt, float min, float max) {
    char line[40];
    char *end;
    float value;
    for (;;) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin)) {
            trimNewline(line);
            value = strtof(line, &end);
            if (end != line && *end == '\0' && value >= min && value <= max)
                return value;
        }
        printf("Enter a number from %.2f to %.2f.\n", min, max);
    }
}

void readDate(const char *prompt, char *date) {
    int year, month, day;
    char line[20];
    for (;;) {
        readLine(prompt, line, sizeof(line));
        if (sscanf(line, "%d-%d-%d", &year, &month, &day) == 3 &&
            year >= 2020 && year <= 2100 &&
            month >= 1 && month <= 12 &&
            day >= 1 && day <= 31) {
            snprintf(date, DATE_LEN, "%04d-%02d-%02d", year, month, day);
            return;
        }
        printf("Invalid date. Use YYYY-MM-DD.\n");
    }
}

const char *roleName(Role role) {
    switch (role) {
        case ROLE_ADMIN: return "Admin";
        case ROLE_FACULTY: return "Faculty";
        case ROLE_STUDENT: return "Student";
        case ROLE_CR: return "Class Representative";
        default: return "None";
    }
}
