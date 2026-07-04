#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TOTAL 20

// Structures

struct Upazila {
    char name[50];
    int voteA;
    int voteB;
    int voteC;
    char winner[20];
};

struct Admin {
    char username[30];
    char password[30];
    int upazilaIndex;
};

// Global Array

struct Upazila upazilas[TOTAL];
struct Admin admins[TOTAL];

// Function Decleration
void initializeData();
int login();
void adminPanel(int index);
void updateVote(int index);
void viewOwnResult(int index);
void publicView();

// Initialize data

void initializeData() {
    int i;
    for(i = 0; i < TOTAL; i++) {

        sprintf(upazilas[i].name, "Upazila %d", i + 1);

        upazilas[i].voteA = 0;
        upazilas[i].voteB = 0;
        upazilas[i].voteC = 0;
        strcpy(upazilas[i].winner, "Not Declared");

        sprintf(admins[i].username, "admin%d", i + 1);
        sprintf(admins[i].password, "pass%d", i + 1);
        admins[i].upazilaIndex = i;
    }
}

//Login data

int login() {
    char user[30], pass[30];
    int i, attempt = 0;

    while(attempt < 3) {
        printf("\nUsername: ");
        scanf("%s", user);

        printf("Password: ");
        scanf("%s", pass);

        for(i = 0; i < TOTAL; i++) {
            if(strcmp(user, admins[i].username) == 0 &&
               strcmp(pass, admins[i].password) == 0) {
                return admins[i].upazilaIndex;
            }
        }

        printf("Invalid login! Try again.\n");
        attempt++;
    }

    return -1;
}

// Update data

void updateVote(int index) {

    printf("\nUpdating result for %s\n", upazilas[index].name);

    printf("Enter votes for Party A: ");
    scanf("%d", &upazilas[index].voteA);

    printf("Enter votes for Party B: ");
    scanf("%d", &upazilas[index].voteB);

    printf("Enter votes for Party C: ");
    scanf("%d", &upazilas[index].voteC);

    int a = upazilas[index].voteA;
    int b = upazilas[index].voteB;
    int c = upazilas[index].voteC;

    if(a > b && a > c)
        strcpy(upazilas[index].winner, "Party A");
    else if(b > a && b > c)
        strcpy(upazilas[index].winner, "Party B");
    else if(c > a && c > b)
        strcpy(upazilas[index].winner, "Party C");
    else
        strcpy(upazilas[index].winner, "Tie");

    printf("Result Updated Successfully!\n");
}

//View own Data

void viewOwnResult(int index) {

    printf("\n--- %s Result ---\n", upazilas[index].name);
    printf("Party A Votes: %d\n", upazilas[index].voteA);
    printf("Party B Votes: %d\n", upazilas[index].voteB);
    printf("Party C Votes: %d\n", upazilas[index].voteC);
    printf("Winner: %s\n", upazilas[index].winner);
}

// Admin Panel

void adminPanel(int index) {

    int choice;

    while(1) {
        printf("\n--- Admin Panel (%s) ---\n", upazilas[index].name);
        printf("1. Update Vote\n");
        printf("2. View Own Result\n");
        printf("3. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                updateVote(index);
                break;
            case 2:
                viewOwnResult(index);
                break;
            case 3:
                return;
            default:
                printf("Invalid choice!\n");
        }
    }
}

// Public View

void publicView() {

    int i;
    int countA = 0, countB = 0, countC = 0;

    printf("\n=== All Upazila Results ===\n");

    for(i = 0; i < TOTAL; i++) {

        printf("\n%s\n", upazilas[i].name);
        printf("Party A: %d\n", upazilas[i].voteA);
        printf("Party B: %d\n", upazilas[i].voteB);
        printf("Party C: %d\n", upazilas[i].voteC);
        printf("Winner: %s\n", upazilas[i].winner);

        if(strcmp(upazilas[i].winner, "Party A") == 0)
            countA++;
        else if(strcmp(upazilas[i].winner, "Party B") == 0)
            countB++;
        else if(strcmp(upazilas[i].winner, "Party C") == 0)
            countC++;
    }

    printf("\n--- Summary ---\n");
    printf("Party A won: %d upazila\n", countA);
    printf("Party B won: %d upazila\n", countB);
    printf("Party C won: %d upazila\n", countC);
}

// Main function

int main() {

    int choice;
    initializeData();

    while(1) {

        printf("\n===== Election Result Management System =====\n");
        printf("1. Admin Login\n");
        printf("2. Public View\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1: {
                int index = login();
                if(index != -1)
                    adminPanel(index);
                else
                    printf("Too many failed attempts!\n");
                break;
            }

            case 2:
                publicView();
                break;

            case 3:
                printf("Exiting Program...\n");
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
