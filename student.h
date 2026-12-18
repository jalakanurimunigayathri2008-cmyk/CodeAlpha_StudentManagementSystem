#ifndef STUDENT_H
#define STUDENT_H

#include "common.h"
#include "authentication.h"

void studentMenu(const User *session);
int findStudentByRoll(const char *roll);
void viewStudent(const Student *student);

#endif
