#include<stdio.h>
#include<string.h>
#include<math.h>
#include<stdlib.h>
#include "liberary5.h"

// Initialize all slots to -1 so we know they are empty
void initLogs(struct Log logs[], int n) {
    for (int i = 0; i < n; i++) {
        logs[i].code = -1; 
    }
}

// Check if full, then find the first empty slot to add data
void addLog(struct Log logs[], int n, char user[], char action[], int code) {
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (logs[i].code == -1) { // Found empty spot
            strcpy(logs[i].user, user);
            strcpy(logs[i].action, action);
            logs[i].code = code;
            strcpy(logs[i].date, "2024-01-20"); // Default date
            strcpy(logs[i].time, "10:30");      // Default time
            found = 1;
            break; 
        }
    }
    if (!found) {
        printf("Error: Log list is full!\n");
    }
}

// Display only active logs (code != -1)
void displayLogs(struct Log logs[], int n) {
    printf("\n%-10s %-20s %-12s %-5s\n", "USER", "ACTION", "DATE", "CODE");
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        if (logs[i].code != -1) {
            printf(" %-10s %-20s %-12s %-5d\n", 
                   logs[i].user, logs[i].action, logs[i].date, logs[i].code);
        }
    }
}

void searchLogsByUser(struct Log logs[], int n, char user[]) {
    printf("\nSearching for user: %s\n", user);
    for (int i = 0; i < n; i++) {
        if (logs[i].code != -1 && strcmp(logs[i].user, user) == 0) {
            printf("-> Found: %s did %s on %s\n", logs[i].user, logs[i].action, logs[i].date);
        }
    }
}

void searchLogsByDate(struct Log logs[], int n, char date[]) {
    printf("\nSearching for date: %s\n", date);
    for (int i = 0; i < n; i++) {
        if (logs[i].code != -1 && strcmp(logs[i].date, date) == 0) {
            printf("-> Found: %s at %s\n", logs[i].user, logs[i].time);
        }
    }
}

int countErrorLogs(struct Log logs[], int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (logs[i].code == 2) count++;
    }
    return count;
}

int countLoginLogs(struct Log logs[], int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (logs[i].code != -1 && strcmp(logs[i].action, "Login") == 0) count++;
    }
    return count;
}

int countBlockedLogs(struct Log logs[], int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (logs[i].code != -1 && strcmp(logs[i].action, "Blocked") == 0) count++;
    }
    return count;
}

void displayLogStats(struct Log logs[], int n) {
    printf("\n--- LOG STATISTICS ---\n");
    printf("Errors:  %d\n", countErrorLogs(logs, n));
    printf("Logins:  %d\n", countLoginLogs(logs, n));
    printf("Blocked: %d\n", countBlockedLogs(logs, n));
}

// Bubble sort using a temp struct to swap
void sortLogsByDate(struct Log logs[], int n) {
    struct Log temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            // Only swap if both slots are active and out of order
            if (logs[j].code != -1 && logs[j+1].code != -1) {
                if (strcmp(logs[j].date, logs[j+1].date) > 0) {
                    temp = logs[j];
                    logs[j] = logs[j+1];
                    logs[j+1] = temp;
                } 
                
            }
        }
    }
}

void sortLogsByUser(struct Log logs[], int n){
	int i , j;
	struct Log temp ;  
	for( i = 0 ; i < n-1 ; i++ ){
		for( j=0 ; j < n-1-i ; j++){
	
		if( logs[j].user[0] == '\0' || logs[j+1].user[0] == '\0' ) continue; 
		// skip the empty entries ; 
		if( strcmp(logs[j].user , logs[j+1].user)> 0 ) {
		
		temp = logs[j]; 
		logs[j] = logs[j+1]; 
		logs[j+1] = temp ; 
			}
		}
	}
}




int detectSuspiciousActivity(struct Log logs[], int n, char user[]) {
    int i, j;

    //Rule A: same user, same day, at least 3 BLOCKED events 
    for (i = 0; i < n; i++) {
        int dayCount = 0;

        if (strcmp(logs[i].user, user) == 0 && strcmp(logs[i].action, "BLOCKED") == 0) {

            char currentDate[20];
            strncpy(currentDate, logs[i].date, sizeof(currentDate) - 1);
            currentDate[sizeof(currentDate) - 1] = '\0';

            for (j = 0; j < n; j++) {
                if (strcmp(logs[j].user, user) == 0 &&
				 strcmp(logs[j].action, "BLOCKED") == 0 && 
				 strcmp(logs[j].date, currentDate) == 0) {
                    dayCount++;
                }
            }

            if (dayCount >= 3) {
                return 1;
            }
        }
    }

    // Rule B: same user, 5 or more BLOCKED in a raw
    {
        int c = 0;

        for (i = 0; i < n; i++) {
            if (strcmp(logs[i].user, user) == 0 &&
                strcmp(logs[i].action, "BLOCKED") == 0) {

                c++;
                if (c >= 5) {
                    return 1;
                }
            } else {
                c = 0;
            }
        }
    }

    return 0;
}


int dailyConnections(struct Log logs[], int n, char date[]) {
    int i, dayCount = 0;

    for (i = 0; i < n; i++) {
        if (strcmp(logs[i].date, date) == 0) {
            dayCount++;
        }
    }

    return dayCount;
}



float errorRate(struct Log logs[], int n) {
    int i;
    int total = 0;
    int errors = 0;

    for (i = 0; i < n; i++) {
        total++;

        if (logs[i].code == 2) {
            errors++;
        }
    }

    if (total == 0) 
        return 0.0f;
    

    return (float)errors * 100.0f / (float)total;
}






void exportLogsCSV(struct Log logs[], int n) {
    FILE *f;
    int i;

    f = fopen("logs.csv", "w");// w (write) creat a new file if doesn't exist or delete everything inside and bigin a new content if already exists 
    if (f == NULL) {
        printf("Cannot open file.\n");
        return;
    }

    // header line 
    fprintf(f, "user,action,date,time,code\n");

    for (i = 0; i < n; i++) {
        if (logs[i].user[0] == '\0') {
            // empty log, skip 
            continue;
        }

        fprintf(f, "%s,%s,%s,%s,%d\n",
                logs[i].user,
                logs[i].action,
                logs[i].date,
                logs[i].time,
                logs[i].code);
    }

    fclose(f);
}






void importLogsCSV(struct Log logs[], int n) {
    FILE *f;
    char line[256];//the buffer to store each line of the file
    int i = 0;

    f = fopen("logs.csv", "r");
    if (f == NULL) {
        printf("Cannot open file.\n");
        return;
    }

    // read and skip header line : the function fgets reads each time a new line of our file 
    if (fgets(line, sizeof(line), f) == NULL) {
        fclose(f);
        return;
    }

    // read each line 
    while (i < n && fgets(line, sizeof(line), f) != NULL) {
        char *token;

        /* user */
        token = strtok(line, ",");
        if (token == NULL) break;
        strncpy(logs[i].user, token, sizeof(logs[i].user) - 1);
        logs[i].user[sizeof(logs[i].user) - 1] = '\0';

        /* action */
        token = strtok(NULL, ",");
        if (token == NULL) break;
        strncpy(logs[i].action, token, sizeof(logs[i].action) - 1);
        logs[i].action[sizeof(logs[i].action) - 1] = '\0';

        /* date */
        token = strtok(NULL, ",");
        if (token == NULL) break;
        strncpy(logs[i].date, token, sizeof(logs[i].date) - 1);
        logs[i].date[sizeof(logs[i].date) - 1] = '\0';

        /* time */
        token = strtok(NULL, ",");
        if (token == NULL) break;
        strncpy(logs[i].time, token, sizeof(logs[i].time) - 1);
        logs[i].time[sizeof(logs[i].time) - 1] = '\0';

        /* code (last field, may contain newline) */
        token = strtok(NULL, ",\n\r");
        if (token == NULL) break;
        logs[i].code = atoi(token);

        i++;
    }

    fclose(f);
}




void clearLogs(struct Log logs[], int n) {
    for (int i = 0; i < n; i++) {
        logs[i].user[0] = '\0';
        logs[i].action[0] = '\0';
        logs[i].date[0] = '\0';
        logs[i].time[0] = '\0';
        logs[i].code = 0;
    }
}

void recentLogs(struct Log logs[], int n, int nb){
int i ;
if( n>=nb) {

for ( i = n-nb ; i<n ; i++){
printf("log[%d]: ",i+1);
printf("%s , %s , %s , %s , %d \n",logs[i].user,logs[i].action,logs[i].date,logs[i].time,logs[i].code);
}
}
else{
for(i=0;i<n;i++){
printf("log[%d]: ",i+1);
printf("%s , %s , %s , %s , %d \n",logs[i].user,logs[i].action,logs[i].date,logs[i].time,logs[i].code);
}
}
}




void archiveLogs(struct Log logs[], int n) {
    FILE *f = fopen("archive.csv", "a");
    int i;
    if (f == NULL) {
        return;
    }
    for (i = 0; i < n; i++) {
        fprintf(f, "%s,%s,%s,%s,%d\n", logs[i].user, logs[i].action, logs[i].date, logs[i].time,logs[i].code);
    }
    fclose(f);
}




void showTopErrors(struct Log logs[], int n) {
    int counts[10];
    int codes[10];
    int i, j, code;

    for (i = 0; i < 10; i++) {
        counts[i] = 0;
        codes[i] = i;
    }

    for (i = 0; i < n; i++) {
        code = logs[i].code;
        if (code >= 0 && code < 10) {
            counts[code]++;
        }
    }

    for (i = 0; i < 10 - 1; i++) {
        for (j = 0; j < 10 - 1 - i; j++) {
            if (counts[j] < counts[j + 1]) {
                int tmpCount = counts[j];
                counts[j] = counts[j + 1];
                counts[j + 1] = tmpCount;

                int tmpCode = codes[j];
                codes[j] = codes[j + 1];
                codes[j + 1] = tmpCode;
            }
        }
    }

    printf("Top frequent errors:\n");
    for (i = 0; i < 10; i++) {
        if (counts[i] > 0) {
            printf("Error code %d: %d times\n", codes[i], counts[i]);
        }
    }
}




