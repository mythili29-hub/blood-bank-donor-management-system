#include "bloodbank.h"

void registerDonor(void)
{
    struct Donor d;
    FILE *fp;
    int age;

    fp = fopen("donors.txt", "a");
    if (fp == NULL) {
        printf("Unable to open donor file.\n");
        return;
    }

    printf("\n--- DONOR REGISTRATION ---\n");
    printf("Enter donor ID: ");
    d.id = readInt();
    if (d.id <= 0) {
        printf("Invalid donor ID.\n");
        fclose(fp);
        return;
    }

    printf("Enter donor name: ");
    readLine(d.name, sizeof(d.name));

    printf("Enter age: ");
    age = readInt();
    if (age < 18 || age > 65) {
        printf("For this classroom demo, enter an age from 18 to 65.\n");
        fclose(fp);
        return;
    }
    d.age = age;

    printf("Enter blood group (A+, A-, B+, B-, AB+, AB-, O+, O-): ");
    readLine(d.group, sizeof(d.group));

    printf("Enter phone number: ");
    readLine(d.phone, sizeof(d.phone));

    printf("Enter donor card ID: ");
    readLine(d.identity.donorCard, sizeof(d.identity.donorCard));

    fprintf(fp, "%d|%s|%d|%s|%s|%s\n",
            d.id, d.name, d.age, d.group,
            d.phone, d.identity.donorCard);

    fclose(fp);
    printf("\nDonor registered successfully!\n");
}

void displayDonors(void)
{
    FILE *fp;
    int id, age;
    char name[50], group[5], phone[15], card[20];

    fp = fopen("donors.txt", "r");
    if (fp == NULL) {
        printf("No donor records found.\n");
        return;
    }

    printf("\n--- DONOR DETAILS ---\n");
    printf("%-8s %-20s %-6s %-6s %-15s\n",
           "ID", "NAME", "AGE", "GROUP", "PHONE");

    while (fscanf(fp, "%d|%49[^|]|%d|%4[^|]|%14[^|]|%19[^\n]\n",
                  &id, name, &age, group, phone, card) == 6) {
        printf("%-8d %-20s %-6d %-6s %-15s\n",
               id, name, age, group, phone);
    }

    fclose(fp);
}
