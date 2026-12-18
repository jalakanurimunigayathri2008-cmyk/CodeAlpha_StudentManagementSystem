#ifndef AUTHENTICATION_H
#define AUTHENTICATION_H

#include "common.h"

void initializeAuthentication(void);
int loginUser(User *session);
void logoutUser(User *session);
int hasRole(const User *session, Role role);
int hasAdminOrFaculty(const User *session);
void listUsers(void);

#endif
