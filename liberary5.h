#ifndef LIBERARY5_H
#define LIBERARY5_H

// Log structure for system activity tracking
struct Log {
    char user[20];
    char action[50];
    char date[20];
    char time[10];
    int code; // 0: info, 1: warning, 2: error, -1: empty
};

// Basic log operations
void initLogs(struct Log logs[], int n);
void addLog(struct Log logs[], int n, char user[], char action[], int code);
void displayLogs(struct Log logs[], int n);
void clearLogs(struct Log logs[], int n);

// Search and filter functions
void searchLogsByUser(struct Log logs[], int n, char user[]);
void searchLogsByDate(struct Log logs[], int n, char date[]);
void recentLogs(struct Log logs[], int n, int nb);

// Statistics and analysis
int countErrorLogs(struct Log logs[], int n);
int countLoginLogs(struct Log logs[], int n);
int countBlockedLogs(struct Log logs[], int n);
void displayLogStats(struct Log logs[], int n);
float errorRate(struct Log logs[], int n);
void showTopErrors(struct Log logs[], int n);

// Sorting functions
void sortLogsByDate(struct Log logs[], int n);
void sortLogsByUser(struct Log logs[], int n);

// Security analysis
int detectSuspiciousActivity(struct Log logs[], int n, char user[]);
int dailyConnections(struct Log logs[], int n, char date[]);

// File operations
void exportLogsCSV(struct Log logs[], int n);
void importLogsCSV(struct Log logs[], int n);
void archiveLogs(struct Log logs[], int n);

#endif
