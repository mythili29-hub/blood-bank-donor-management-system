#include "bloodbank.h"

void recordDonation(void)
{
    FILE *fp;
    char name[50], group[5];
    int donorID, units;

    printf("\n--- RECORD DONATION ---\n");
    printf("Enter donor ID: ");
    donorID = readInt();

    printf("Enter donor name: ");
    readLine(name, sizeof(name));

    printf("Enter blood group: ");
    readLine(group, sizeof(group));

    printf("Enter units for demo record: ");
    units = readInt();

    if (donorID <= 0 || units <= 0) {
        printf("Invalid details.\n");
        return;
    }

    fp = fopen("donations.txt", "a");
    if (fp == NULL) {
        printf("Unable to save donation record.\n");
        return;
    }

    fprintf(fp, "%d|%s|%s|%d\n", donorID, name, group, units);
    fclose(fp);

    printf("Donation record saved.\n");
    printf("Update sample stock separately using option 5.\n");
}

void updateBloodStock(void)
{
    FILE *fp;
    char group[5];
    int units;

    printf("\n--- UPDATE SAMPLE BLOOD STOCK ---\n");
    printf("Enter blood group: ");
    readLine(group, sizeof(group));

    printf("Enter new recorded total units: ");
    units = readInt();

    if (units < 0) {
        printf("Invalid stock value.\n");
        return;
    }

    fp = fopen("bloodstock.txt", "a");
    if (fp == NULL) {
        printf("Unable to open stock file.\n");
        return;
    }

    fprintf(fp, "%s|%d\n", group, units);
    fclose(fp);

    printf("Stock entry saved.\n");
    printf("This demo appends entries; it does not maintain a live total.\n");
}

void checkAvailability(void)
{
    FILE *fp;
    char requestedGroup[5], savedGroup[5];
    int units, found = 0;

    printf("\n--- CHECK SAMPLE STOCK ---\n");
    printf("Enter blood group to search: ");
    readLine(requestedGroup, sizeof(requestedGroup));

    fp = fopen("bloodstock.txt", "r");
    if (fp == NULL) {
        printf("No stock records found.\n");
        return;
    }

    while (fscanf(fp, "%4[^|]|%d\n", savedGroup, &units) == 2) {
        if (strcmp(requestedGroup, savedGroup) == 0) {
            printf("Blood Group: %s\n", savedGroup);
            printf("Recorded Units: %d\n", units);
            if (units <= LOW_STOCK_LIMIT)
                printf("Low stock alert!\n");
            found = 1;
        }
    }

    if (!found)
        printf("No matching stock record found.\n");

    fclose(fp);
}

void displayDonationHistory(void)
{
    FILE *fp;
    int id, units;
    char name[50], group[5];

    fp = fopen("donations.txt", "r");
    if (fp == NULL) {
        printf("No donation history found.\n");
        return;
    }

    printf("\n--- DONATION HISTORY ---\n");
    while (fscanf(fp, "%d|%49[^|]|%4[^|]|%d\n",
                  &id, name, group, &units) == 4) {
        printf("Donor ID: %d | Name: %s | Group: %s | Units: %d\n",
               id, name, group, units);
    }

    fclose(fp);
}
