#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "crypto.h"
#include "User_management.h"
#include "liberary2.h"
#include "liberary4.h"
#include "liberary5.h"

#define MAX_USERS 100
#define MAX_LOGS 500

// Global arrays
User managementUsers[MAX_USERS];
struct User securityUsers[MAX_USERS];
struct Log systemLogs[MAX_LOGS];

// Function prototypes for menus
void mainMenu();
void cryptographyMenu();
void userManagementMenu();
void mathToolsMenu();
void passwordSecurityMenu();
void loggingSystemMenu();
void clearInputBuffer();

int main() {
    srand(time(NULL)); // Initialize random seed
    
    // Initialize systems
    initUsers(managementUsers, MAX_USERS);
    initLogs(systemLogs, MAX_LOGS);
    
    printf("========================================\n");
    printf("   INTEGRATED SECURITY & CRYPTO SYSTEM\n");
    printf("========================================\n\n");
    
    mainMenu();
    
    printf("\nThank you for using the system!\n");
    return 0;
}

void mainMenu() {
    int choice;
    
    do {
        printf("\n╔════════════════════════════════════╗\n");
        printf("║         MAIN MENU                  ║\n");
        printf("╠════════════════════════════════════╣\n");
        printf("║ 1. Cryptography Tools              ║\n");
        printf("║ 2. User Management System          ║\n");
        printf("║ 3. Mathematical Tools              ║\n");
        printf("║ 4. Password Security Analysis      ║\n");
        printf("║ 5. System Logging & Monitoring     ║\n");
        printf("║ 0. Exit                            ║\n");
        printf("╚════════════════════════════════════╝\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Invalid input! Please enter a number.\n");
            continue;
        }
        clearInputBuffer();
        
        switch(choice) {
            case 1:
                cryptographyMenu();
                break;
            case 2:
                userManagementMenu();
                break;
            case 3:
                mathToolsMenu();
                break;
            case 4:
                passwordSecurityMenu();
                break;
            case 5:
                loggingSystemMenu();
                break;
            case 0:
                printf("\nExiting system...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while(choice != 0);
}

void cryptographyMenu() {
    int choice, key;
    Message msg;
    char substitutionKey[27];
    
    do {
        printf("\n╔════════════════════════════════════╗\n");
        printf("║    CRYPTOGRAPHY TOOLS MENU         ║\n");
        printf("╠════════════════════════════════════╣\n");
        printf("║ 1. Input Message                   ║\n");
        printf("║ 2. Display Message                 ║\n");
        printf("║ 3. Caesar Encryption               ║\n");
        printf("║ 4. Caesar Decryption               ║\n");
        printf("║ 5. XOR Encryption/Decryption       ║\n");
        printf("║ 6. Substitution Encryption         ║\n");
        printf("║ 7. Substitution Decryption         ║\n");
        printf("║ 8. Frequency Analysis              ║\n");
        printf("║ 9. Coincidence Index               ║\n");
        printf("║ 10. Message Transformations        ║\n");
        printf("║ 0. Back to Main Menu               ║\n");
        printf("╚════════════════════════════════════╝\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Invalid input!\n");
            continue;
        }
        clearInputBuffer();
        
        switch(choice) {
            case 1:
                inputMessage(&msg);
                break;
            case 2:
                printf("Current message: ");
                displayMessage(msg);
                break;
            case 3:
                printf("Enter Caesar key (shift value): ");
                scanf("%d", &key);
                clearInputBuffer();
                encryptCesar(&msg, key);
                printf("Message encrypted!\n");
                break;
            case 4:
                printf("Enter Caesar key (shift value): ");
                scanf("%d", &key);
                clearInputBuffer();
                decryptCesar(&msg, key);
                printf("Message decrypted!\n");
                break;
            case 5:
                printf("Enter XOR key (integer): ");
                scanf("%d", &key);
                clearInputBuffer();
                encryptXOR(&msg, key);
                printf("XOR operation completed!\n");
                break;
            case 6:
                printf("Enter 26-character substitution key: ");
                fgets(substitutionKey, 27, stdin);
                substitutionKey[strcspn(substitutionKey, "\n")] = '\0';
                if(isValidKey(substitutionKey)) {
                    encryptSubstitution(&msg, substitutionKey);
                    printf("Message encrypted!\n");
                } else {
                    printf("Invalid key! Must contain 26 unique characters.\n");
                }
                break;
            case 7:
                printf("Enter 26-character substitution key: ");
                fgets(substitutionKey, 27, stdin);
                substitutionKey[strcspn(substitutionKey, "\n")] = '\0';
                if(isValidKey(substitutionKey)) {
                    decryptSubstitution(&msg, substitutionKey);
                    printf("Message decrypted!\n");
                } else {
                    printf("Invalid key!\n");
                }
                break;
            case 8:
                printf("\nFrequency Analysis:\n");
                frequencyAnalysis(msg);
                break;
            case 9:
                printf("Coincidence Index: %.4f\n", coincidenceIndex(msg));
                break;
            case 10: {
                int transform;
                printf("\n1. To Uppercase\n2. To Lowercase\n3. Reverse\n4. Remove Spaces\n");
                printf("Choose transformation: ");
                scanf("%d", &transform);
                clearInputBuffer();
                switch(transform) {
                    case 1: toUppercase(&msg); break;
                    case 2: toLowercase(&msg); break;
                    case 3: reverseMessage(&msg); break;
                    case 4: RemoveSpaces(&msg); break;
                    default: printf("Invalid choice!\n");
                }
                printf("Transformation complete!\n");
                break;
            }
            case 0:
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while(choice != 0);
}

void userManagementMenu() {
    int choice, role;
    char name[20];
    
    do {
        printf("\n╔════════════════════════════════════╗\n");
        printf("║   USER MANAGEMENT SYSTEM           ║\n");
        printf("╠════════════════════════════════════╣\n");
        printf("║ 1. Display All Users               ║\n");
        printf("║ 2. Add New User                    ║\n");
        printf("║ 3. Delete User                     ║\n");
        printf("║ 4. Search User                     ║\n");
        printf("║ 5. Change Password                 ║\n");
        printf("║ 6. Block User                      ║\n");
        printf("║ 7. Unblock User                    ║\n");
        printf("║ 8. Change User Role                ║\n");
        printf("║ 9. List Admins                     ║\n");
        printf("║ 10. User Statistics                ║\n");
        printf("║ 11. Save Users to File             ║\n");
        printf("║ 12. Load Users from File           ║\n");
        printf("║ 0. Back to Main Menu               ║\n");
        printf("╚════════════════════════════════════╝\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Invalid input!\n");
            continue;
        }
        clearInputBuffer();
        
        switch(choice) {
            case 1:
                displayUsers(managementUsers, MAX_USERS);
                break;
            case 2:
                addUser(managementUsers, MAX_USERS);
                break;
            case 3:
                printf("Enter username to delete: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';
                deleteUser(managementUsers, MAX_USERS, name);
                break;
            case 4:
                printf("Enter username to search: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';
                int index = searchUser(managementUsers, MAX_USERS, name);
                if(index != -1) {
                    printf("User found at index %d\n", index);
                } else {
                    printf("User not found!\n");
                }
                break;
            case 5:
                printf("Enter username: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';
                changePassword(managementUsers, MAX_USERS, name);
                break;
            case 6:
                printf("Enter username to block: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';
                blockUser(managementUsers, MAX_USERS, name);
                break;
            case 7:
                printf("Enter username to unblock: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';
                unblockUser(managementUsers, MAX_USERS, name);
                break;
            case 8:
                printf("Enter username: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';
                printf("Enter new role (0=User, 1=Admin): ");
                scanf("%d", &role);
                clearInputBuffer();
                changeRole(managementUsers, MAX_USERS, name, role);
                break;
            case 9:
                listAdmins(managementUsers, MAX_USERS);
                break;
            case 10:
                userStatistics(managementUsers, MAX_USERS);
                break;
            case 11:
                saveUsers(managementUsers, MAX_USERS);
                break;
            case 12:
                loadUsers(managementUsers, MAX_USERS);
                break;
            case 0:
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while(choice != 0);
}

void mathToolsMenu() {
    int choice, n, a, b;
    int array[100];
    struct Matrix M1, M2, M3;
    
    do {
        printf("\n╔════════════════════════════════════╗\n");
        printf("║      MATHEMATICAL TOOLS            ║\n");
        printf("╠════════════════════════════════════╣\n");
        printf("║ 1. Check if Prime                  ║\n");
        printf("║ 2. GCD of Two Numbers              ║\n");
        printf("║ 3. LCM of Two Numbers              ║\n");
        printf("║ 4. Factorial                       ║\n");
        printf("║ 5. Check Armstrong Number          ║\n");
        printf("║ 6. Check Perfect Number            ║\n");
        printf("║ 7. Array Operations                ║\n");
        printf("║ 8. Matrix Operations               ║\n");
        printf("║ 9. Random Number Generator         ║\n");
        printf("║ 0. Back to Main Menu               ║\n");
        printf("╚════════════════════════════════════╝\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Invalid input!\n");
            continue;
        }
        clearInputBuffer();
        
        switch(choice) {
            case 1:
                printf("Enter a number: ");
                scanf("%d", &n);
                clearInputBuffer();
                printf("%d is %s prime number.\n", n, isPrime(n) ? "a" : "not a");
                break;
            case 2:
                printf("Enter two numbers: ");
                scanf("%d %d", &a, &b);
                clearInputBuffer();
                printf("GCD(%d, %d) = %d\n", a, b, gcd(a, b));
                break;
            case 3:
                printf("Enter two numbers: ");
                scanf("%d %d", &a, &b);
                clearInputBuffer();
                printf("LCM(%d, %d) = %d\n", a, b, lcm(a, b));
                break;
            case 4:
                printf("Enter a number: ");
                scanf("%d", &n);
                clearInputBuffer();
                printf("%d! = %d\n", n, factorial(n));
                break;
            case 5:
                printf("Enter a number: ");
                scanf("%d", &n);
                clearInputBuffer();
                printf("%d is %s Armstrong number.\n", n, isArmstrong(n) ? "an" : "not an");
                break;
            case 6:
                printf("Enter a number: ");
                scanf("%d", &n);
                clearInputBuffer();
                printf("%d is %s perfect number.\n", n, isPerfectNumber(n) ? "a" : "not a");
                break;
            case 7: {
                printf("Enter array size: ");
                scanf("%d", &n);
                printf("Enter %d elements: ", n);
                for(int i = 0; i < n; i++) {
                    scanf("%d", &array[i]);
                }
                clearInputBuffer();
                printf("Sum: %d\n", sumArray(array, n));
                printf("Average: %.2f\n", averageArray(array, n));
                printf("Max: %d\n", maxArray(array, n));
                printf("Min: %d\n", minArray(array, n));
                break;
            }
            case 8: {
                int subChoice;
                printf("\n1. Add Matrices\n2. Multiply Matrices\n3. Transpose Matrix\n");
                printf("Choose operation: ");
                scanf("%d", &subChoice);
                clearInputBuffer();
                
                if(subChoice == 1 || subChoice == 2) {
                    printf("Enter dimensions for Matrix 1 (rows cols): ");
                    scanf("%d %d", &M1.maxlines, &M1.maxrows);
                    printf("Enter elements:\n");
                    for(int i = 0; i < M1.maxlines; i++)
                        for(int j = 0; j < M1.maxrows; j++)
                            scanf("%d", &M1.data[i][j]);
                    
                    printf("Enter dimensions for Matrix 2 (rows cols): ");
                    scanf("%d %d", &M2.maxlines, &M2.maxrows);
                    printf("Enter elements:\n");
                    for(int i = 0; i < M2.maxlines; i++)
                        for(int j = 0; j < M2.maxrows; j++)
                            scanf("%d", &M2.data[i][j]);
                    
                    if(subChoice == 1) {
                        addMatrices(M1, M2, &M3);
                        printf("Result:\n");
                        displayMatrix(M3);
                    } else {
                        multiplyMatrices(M1, M2, &M3);
                        printf("Result:\n");
                        displayMatrix(M3);
                    }
                } else if(subChoice == 3) {
                    printf("Enter dimensions (rows cols): ");
                    scanf("%d %d", &M1.maxlines, &M1.maxrows);
                    printf("Enter elements:\n");
                    for(int i = 0; i < M1.maxlines; i++)
                        for(int j = 0; j < M1.maxrows; j++)
                            scanf("%d", &M1.data[i][j]);
                    transposeMatrix(M1, &M3);
                    printf("Transposed Matrix:\n");
                    displayMatrix(M3);
                }
                clearInputBuffer();
                break;
            }
            case 9:
                printf("Enter range (min max): ");
                scanf("%d %d", &a, &b);
                clearInputBuffer();
                printf("Random number: %d\n", randomNumber(a, b));
                break;
            case 0:
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while(choice != 0);
}

void passwordSecurityMenu() {
    int choice, n, i, length;
    char password[MaxLength], email[MaxLength], username[MaxLength];
    char key[MaxLength];
    
    do {
        printf("\n╔════════════════════════════════════╗\n");
        printf("║   PASSWORD SECURITY ANALYSIS       ║\n");
        printf("╠════════════════════════════════════╣\n");
        printf("║ 1. Check Password Strength         ║\n");
        printf("║ 2. Generate Random Password        ║\n");
        printf("║ 3. Generate Hex Key                ║\n");
        printf("║ 4. Validate Email Format           ║\n");
        printf("║ 5. Validate Username Format        ║\n");
        printf("║ 6. Add Test User                   ║\n");
        printf("║ 7. Display Security Report         ║\n");
        printf("║ 8. Show Top 3 Passwords            ║\n");
        printf("║ 9. Security Tips                   ║\n");
        printf("║ 10. Text Statistics                ║\n");
        printf("║ 0. Back to Main Menu               ║\n");
        printf("╚════════════════════════════════════╝\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Invalid input!\n");
            continue;
        }
        clearInputBuffer();
        
        switch(choice) {
            case 1:
                printf("Enter password to check: ");
                fgets(password, sizeof(password), stdin);
                password[strcspn(password, "\n")] = '\0';
                printf("Password Score: %d/100\n", passwordScore(password));
                printf("Is Very Strong: %s\n", veryStrongPassword(password) ? "Yes" : "No");
                break;
            case 2:
                printf("Enter desired password length: ");
                scanf("%d", &length);
                clearInputBuffer();
                generateRandomPassword(length, password);
                printf("Generated Password: %s\n", password);
                printf("Score: %d/100\n", passwordScore(password));
                break;
            case 3:
                printf("Enter key length: ");
                scanf("%d", &length);
                clearInputBuffer();
                generateHexKey(length, key);
                break;
            case 4:
                printf("Enter email to validate: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = '\0';
                printf("Email is %s\n", checkEmailFormat(email) ? "VALID" : "INVALID");
                break;
            case 5:
                printf("Enter username to validate: ");
                fgets(username, sizeof(username), stdin);
                username[strcspn(username, "\n")] = '\0';
                printf("Username is %s\n", checkLoginFormat(username) ? "VALID" : "INVALID");
                break;
            case 6:
                printf("How many test users to add? ");
                scanf("%d", &n);
                clearInputBuffer();
                for(i = 0; i < n && i < MaxUsers; i++) {
                    printf("\nUser %d:\n", i + 1);
                    printf("Username: ");
                    fgets(securityUsers[i].user_name, MaxLength, stdin);
                    securityUsers[i].user_name[strcspn(securityUsers[i].user_name, "\n")] = '\0';
                    
                    printf("Email: ");
                    fgets(securityUsers[i].email, MaxLength, stdin);
                    securityUsers[i].email[strcspn(securityUsers[i].email, "\n")] = '\0';
                    
                    printf("Password: ");
                    fgets(securityUsers[i].pass, MaxLength, stdin);
                    securityUsers[i].pass[strcspn(securityUsers[i].pass, "\n")] = '\0';
                    
                    securityUsers[i].Score = passwordScore(securityUsers[i].pass);
                }
                printf("\n%d users added!\n", n);
                break;
            case 7:
                printf("Enter number of users to analyze: ");
                scanf("%d", &n);
                clearInputBuffer();
                displaySecurityReport(securityUsers, n);
                break;
            case 8:
                printf("Enter number of users: ");
                scanf("%d", &n);
                clearInputBuffer();
                top3Passwords(securityUsers, n);
                break;
            case 9:
                showSecurityTips();
                break;
            case 10:
                printf("Enter text to analyze: ");
                fgets(password, sizeof(password), stdin);
                password[strcspn(password, "\n")] = '\0';
                displayTextStats(password);
                break;
            case 0:
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while(choice != 0);
}

void loggingSystemMenu() {
    int choice, n, code;
    char user[20], action[50], date[20];
    
    do {
        printf("\n╔════════════════════════════════════╗\n");
        printf("║   SYSTEM LOGGING & MONITORING      ║\n");
        printf("╠════════════════════════════════════╣\n");
        printf("║ 1. Add Log Entry                   ║\n");
        printf("║ 2. Display All Logs                ║\n");
        printf("║ 3. Search Logs by User             ║\n");
        printf("║ 4. Search Logs by Date             ║\n");
        printf("║ 5. Display Log Statistics          ║\n");
        printf("║ 6. Show Recent Logs                ║\n");
        printf("║ 7. Sort Logs by Date               ║\n");
        printf("║ 8. Sort Logs by User               ║\n");
        printf("║ 9. Detect Suspicious Activity      ║\n");
        printf("║ 10. Export Logs to CSV             ║\n");
        printf("║ 11. Import Logs from CSV           ║\n");
        printf("║ 12. Show Top Errors                ║\n");
        printf("║ 13. Clear All Logs                 ║\n");
        printf("║ 0. Back to Main Menu               ║\n");
        printf("╚════════════════════════════════════╝\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Invalid input!\n");
            continue;
        }
        clearInputBuffer();
        
        switch(choice) {
            case 1:
                printf("Enter username: ");
                fgets(user, sizeof(user), stdin);
                user[strcspn(user, "\n")] = '\0';
                
                printf("Enter action: ");
                fgets(action, sizeof(action), stdin);
                action[strcspn(action, "\n")] = '\0';
                
                printf("Enter code (0=info, 1=warning, 2=error): ");
                scanf("%d", &code);
                clearInputBuffer();
                
                addLog(systemLogs, MAX_LOGS, user, action, code);
                printf("Log added successfully!\n");
                break;
            case 2:
                displayLogs(systemLogs, MAX_LOGS);
                break;
            case 3:
                printf("Enter username to search: ");
                fgets(user, sizeof(user), stdin);
                user[strcspn(user, "\n")] = '\0';
                searchLogsByUser(systemLogs, MAX_LOGS, user);
                break;
            case 4:
                printf("Enter date to search (YYYY-MM-DD): ");
                fgets(date, sizeof(date), stdin);
                date[strcspn(date, "\n")] = '\0';
                searchLogsByDate(systemLogs, MAX_LOGS, date);
                break;
            case 5:
                displayLogStats(systemLogs, MAX_LOGS);
                printf("Error Rate: %.2f%%\n", errorRate(systemLogs, MAX_LOGS));
                break;
            case 6:
                printf("How many recent logs to show? ");
                scanf("%d", &n);
                clearInputBuffer();
                recentLogs(systemLogs, MAX_LOGS, n);
                break;
            case 7:
                sortLogsByDate(systemLogs, MAX_LOGS);
                printf("Logs sorted by date!\n");
                break;
            case 8:
                sortLogsByUser(systemLogs, MAX_LOGS);
                printf("Logs sorted by user!\n");
                break;
            case 9:
                printf("Enter username to check: ");
                fgets(user, sizeof(user), stdin);
                user[strcspn(user, "\n")] = '\0';
                if(detectSuspiciousActivity(systemLogs, MAX_LOGS, user)) {
                    printf("⚠️  WARNING: Suspicious activity detected for user '%s'!\n", user);
                } else {
                    printf("✓ No suspicious activity detected for user '%s'.\n", user);
                }
                break;
            case 10:
                exportLogsCSV(systemLogs, MAX_LOGS);
                printf("Logs exported to logs.csv\n");
                break;
            case 11:
                importLogsCSV(systemLogs, MAX_LOGS);
                printf("Logs imported from logs.csv\n");
                break;
            case 12:
                showTopErrors(systemLogs, MAX_LOGS);
                break;
            case 13:
                clearLogs(systemLogs, MAX_LOGS);
                printf("All logs cleared!\n");
                break;
            case 0:
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while(choice != 0);
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
