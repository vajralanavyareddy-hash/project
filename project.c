#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Farming {
    int farmID;
    char farmerName[50];
    char cropName[50];
    float landSize;
    float income;
};

void addRecord();
void displayRecords();
void insertRecord();
void deleteRecord();
void searchRecord();

int main() {
    int choice;
    while (1) {
        printf("\n========== FARMING DATA MANAGEMENT SYSTEM ==========\n");
        printf("1. Add Farming Records\n");
        printf("2. Display All Records\n");
        printf("3. Insert New Record\n");
        printf("4. Delete a Record\n");
        printf("5. Search a Record\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addRecord(); break;
            case 2: displayRecords(); break;
            case 3: insertRecord(); break;
            case 4: deleteRecord(); break;
            case 5: searchRecord(); break;
            case 6: exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

void addRecord() {
    FILE *fp;
    struct Farming f;
    char ch;
    fp = fopen("farming.txt", "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    do {
        printf("\nEnter Farm ID: ");
        scanf("%d", &f.farmID);
        printf("Enter Farmer Name (no spaces): ");
        scanf("%s", f.farmerName);
        printf("Enter Crop Name (no spaces): ");
        scanf("%s", f.cropName);
        printf("Enter Land Size (in acres): ");
        scanf("%f", &f.landSize);
        printf("Enter Annual Income: ");
        scanf("%f", &f.income);
        fprintf(fp, "%d %s %s %.2f %.2f\n", f.farmID, f.farmerName, f.cropName, f.landSize, f.income);
        printf("Add another record? (y/n): ");
        scanf(" %c", &ch);
    } while (ch == 'y' || ch == 'Y');
    fclose(fp);
    printf("Record(s) added successfully!\n");
}

void displayRecords() {
    FILE *fp;
    struct Farming f;
    fp = fopen("farming.txt", "r");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }
    printf("\n%-10s %-20s %-20s %-15s %-10s\n", "FarmID", "FarmerName", "CropName", "LandSize(ac)", "Income");
    printf("---------------------------------------------------------------------\n");
    while (fscanf(fp, "%d %s %s %f %f", &f.farmID, f.farmerName, f.cropName, &f.landSize, &f.income) == 5) {
        printf("%-10d %-20s %-20s %-15.2f %-10.2f\n", f.farmID, f.farmerName, f.cropName, f.landSize, f.income);
    }
    fclose(fp);
}

void insertRecord() {
    addRecord();
}

void deleteRecord() {
    FILE *fp, *temp;
    struct Farming f;
    int id, found = 0;
    fp = fopen("farming.txt", "r");
    temp = fopen("temp.txt", "w");
    if (fp == NULL || temp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    printf("Enter Farm ID to delete: ");
    scanf("%d", &id);
    while (fscanf(fp, "%d %s %s %f %f", &f.farmID, f.farmerName, f.cropName, &f.landSize, &f.income) == 5) {
        if (f.farmID != id)
            fprintf(temp, "%d %s %s %.2f %.2f\n", f.farmID, f.farmerName, f.cropName, f.landSize, f.income);
        else
            found = 1;
    }
    fclose(fp);
    fclose(temp);
    remove("farming.txt");
    rename("temp.txt", "farming.txt");
    if (found)
        printf("Record deleted successfully.\n");
    else
        printf("Record not found.\n");
}

void searchRecord() {
    FILE *fp;
    struct Farming f;
    int id, found = 0;
    fp = fopen("farming.txt", "r");
    if (fp == NULL) {
        printf("No data found!\n");
        return;
    }
    printf("Enter Farm ID to search: ");
    scanf("%d", &id);
    while (fscanf(fp, "%d %s %s %f %f", &f.farmID, f.farmerName, f.cropName, &f.landSize, &f.income) == 5) {
        if (f.farmID == id) {
            printf("\nRecord Found:\n");
            printf("Farm ID: %d\n", f.farmID);
            printf("Farmer Name: %s\n", f.farmerName);
            printf("Crop Name: %s\n", f.cropName);
            printf("Land Size: %.2f acres\n", f.landSize);
            printf("Annual Income: %.2f\n", f.income);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("Record not found!\n");
    fclose(fp);
}