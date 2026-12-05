/*
 * Vehicle Service Record System
 * Course: C Programming (DCSE0151)
 * Features: structures, functions, file handling, dynamic memory (realloc/free)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "records.txt"

struct Vehicle {
    char reg[20];
    char owner[30];
    char type[20];
    int year;
};

/* Global dynamic array of vehicles */
struct Vehicle *v = NULL;
int count = 0;

void addVehicle(void);
void displayVehicles(void);
void searchVehicle(void);
void saveToFile(void);
void loadFromFile(void);

int main(void) {
    int choice;

    loadFromFile();

    do {
        printf("\n===== Vehicle Service Record System =====\n");
        printf("1. Add Vehicle\n");
        printf("2. Display All Vehicles\n");
        printf("3. Search by Registration Number\n");
        printf("4. Save Records to File\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            /* invalid input: clear the buffer and retry */
            while (getchar() != '\n')
                ;
            printf("Invalid input. Please enter a number.\n");
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1:
                addVehicle();
                break;
            case 2:
                displayVehicles();
                break;
            case 3:
                searchVehicle();
                break;
            case 4:
                saveToFile();
                break;
            case 5:
                printf("\nExiting program...\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 5);

    free(v); /* release dynamically allocated memory */
    v = NULL;
    return 0;
}

void addVehicle(void) {
    /* Use a temporary pointer so the old block is not lost if realloc fails */
    struct Vehicle *tmp = realloc(v, (count + 1) * sizeof(struct Vehicle));
    if (tmp == NULL) {
        printf("\nMemory Allocation Failed!\n");
        return;
    }
    v = tmp;

    printf("\nEnter Registration Number: ");
    scanf("%19s", v[count].reg);
    printf("Enter Owner Name (one word): ");
    scanf("%29s", v[count].owner);
    printf("Enter Vehicle Type: ");
    scanf("%19s", v[count].type);
    printf("Enter Model Year: ");
    scanf("%d", &v[count].year);

    count++;

    printf("\nRecord Added Successfully!\n");
}

void displayVehicles(void) {
    int i;

    if (count == 0) {
        printf("\nNo records to display.\n");
        return;
    }

    printf("\n%-5s %-15s %-15s %-10s %-6s\n",
           "No.", "Registration", "Owner", "Type", "Year");
    printf("-------------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        printf("%-5d %-15s %-15s %-10s %-6d\n",
               i + 1, v[i].reg, v[i].owner, v[i].type, v[i].year);
    }
}

void searchVehicle(void) {
    char key[20];
    int i, found = 0;

    printf("\nEnter Registration Number to search: ");
    scanf("%19s", key);

    for (i = 0; i < count; i++) {
        if (strcmp(v[i].reg, key) == 0) {
            printf("\nRecord Found!\n");
            printf("Registration: %s\n", v[i].reg);
            printf("Owner       : %s\n", v[i].owner);
            printf("Type        : %s\n", v[i].type);
            printf("Model Year  : %d\n", v[i].year);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nRecord Not Found\n");
}

void saveToFile(void) {
    int i;
    FILE *fp = fopen(FILE_NAME, "w");

    if (fp == NULL) {
        printf("\nError: could not open %s for writing.\n", FILE_NAME);
        return;
    }

    for (i = 0; i < count; i++) {
        fprintf(fp, "%s %s %s %d\n",
                v[i].reg, v[i].owner, v[i].type, v[i].year);
    }

    fclose(fp);
    printf("\n%d record(s) saved to %s\n", count, FILE_NAME);
}

void loadFromFile(void) {
    struct Vehicle temp;
    struct Vehicle *tmp;
    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL) {
        return; /* first run: no file yet */
    }

    while (fscanf(fp, "%19s %29s %19s %d",
                  temp.reg, temp.owner, temp.type, &temp.year) == 4) {
        tmp = realloc(v, (count + 1) * sizeof(struct Vehicle));
        if (tmp == NULL) {
            printf("Memory Allocation Failed while loading!\n");
            break;
        }
        v = tmp;
        v[count++] = temp;
    }

    fclose(fp);

    if (count > 0)
        printf("Loaded %d record(s) from %s\n", count, FILE_NAME);
}
