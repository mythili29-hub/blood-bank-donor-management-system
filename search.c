#include "bloodbank.h"

void searchDonor(void)
{
    FILE *fp;
    int id, age, searchID, found = 0;
    char name[50], group[5], phone[15], card[20];

    printf("\n--- SEARCH DONOR ---\n");
    printf("Enter donor ID: ");
    searchID = readInt();

    fp = fopen("donors.txt", "r");
    if (fp == NULL) {
        printf("No donor records found.\n");
        return;
    }

    while (fscanf(fp, "%d|%49[^|]|%d|%4[^|]|%14[^|]|%19[^\n]\n",
                  &id, name, &age, group, phone, card) == 6) {
        if (id == searchID) {
            printf("\nDonor Found!\n");
            printf("Donor ID    : %d\n", id);
            printf("Name        : %s\n", name);
            printf("Age         : %d\n", age);
            printf("Blood Group : %s\n", group);
            printf("Phone       : %s\n", phone);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Donor not found.\n");

    fclose(fp);
}
