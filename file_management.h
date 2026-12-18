#ifndef FILE_MANAGEMENT_H
#define FILE_MANAGEMENT_H

#include "common.h"

void initializeSystem(void);
void loadAllData(void);
void saveAllData(void);
int backupData(const char *reason);
int recoverLatestBackup(void);
void logActivity(const char *username, const char *operation);
void viewActivityLog(void);

#endif
