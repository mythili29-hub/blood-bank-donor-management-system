#include "bloodbank.h"

void registerRequest(void)
{
    struct BloodRequest r;
    FILE *fp;

    printf("\n--- EMERGENCY BLOOD REQUEST ---\n");
    printf("Enter request ID: ");
    r.id = readInt();

    printf("Enter patient name: ");
    readLine(r.patient, sizeof(r.patient));

    printf("Enter required blood group: ");
    readLine(r.group, sizeof(r.group));

    printf("Enter units required: ");
    r.units = readInt();

    if (r.id <= 0 || r.units <= 0) {
        printf("Invalid request details.\n");
        return;
    }

    strcpy(r.status, "Pending Verification");

    fp = fopen("requests.txt", "a");
    if (fp == NULL) {
        printf("Unable to save request.\n");
        return;
    }

    fprintf(fp, "%d|%s|%s|%d|%s\n",
            r.id, r.patient, r.group, r.units, r.status);
    fclose(fp);

    printf("\nRequest recorded successfully.\n");
    printf("Status: %s\n", r.status);
}

void displayRequests(void)
{
    FILE *fp;
    int id, units;
    char patient[50], group[5], status[30];

    fp = fopen("requests.txt", "r");
    if (fp == NULL) {
        printf("No request records found.\n");
        return;
    }

    printf("\n--- REQUEST HISTORY ---\n");
    while (fscanf(fp, "%d|%49[^|]|%4[^|]|%d|%29[^\n]\n",
                  &id, patient, group, &units, status) == 5) {
        printf("\nRequest ID : %d", id);
        printf("\nPatient    : %s", patient);
        printf("\nBlood Group: %s", group);
        printf("\nUnits      : %d", units);
        printf("\nStatus     : %s\n", status);
    }

    fclose(fp);
}
