#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_DONORS 100
#define GROUPS 8

struct DonorID {
    int cardNumber;
    char otherID[30];
};

struct Donor {
    int id;
    char name[50];
    int age;
    char bloodGroup[5];
    int idType;
    union {
        int cardNumber;
        char otherID[30];
    } identity;
};

struct BloodUnit {
    char bloodGroup[5];
    int units;
};

struct BloodRequest {
    char patientName[50];
    char bloodGroup[5];
    int unitsRequired;
};

struct Donor donors[MAX_DONORS];
struct BloodUnit stock[GROUPS];
int LOW_STOCK_LIMIT = 5;

static const char *GROUP_NAMES[GROUPS] = {
    "A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"
};

static int donorCount = 0;

void trimNewline(char *s)
{
    size_t n = strlen(s);
    if (n > 0 && s[n - 1] == '\n')
        s[n - 1] = '\0';
}

void readLine(const char *prompt, char *buffer, int size)
{
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    trimNewline(buffer);
}

int readInt(const char *prompt)
{
    char line[80];
    int value;
    char extra;

    while (1) {
        readLine(prompt, line, sizeof(line));
        if (sscanf(line, "%d %c", &value, &extra) == 1)
            return value;
        printf("Please enter a valid whole number.\n");
    }
}

void normalizeGroup(char group[])
{
    int i;
    for (i = 0; group[i] != '\0'; i++)
        group[i] = (char)toupper((unsigned char)group[i]);
}

int getGroupIndex(const char group[])
{
    int i;
    for (i = 0; i < GROUPS; i++) {
        if (strcmp(GROUP_NAMES[i], group) == 0)
            return i;
    }
    return -1;
}

void saveStock(void)
{
    FILE *fp;
    int i;

    fp = fopen("stock.txt", "w");
    if (fp == NULL) {
        printf("Warning: could not save stock file.\n");
        return;
    }

    for (i = 0; i < GROUPS; i++)
        fprintf(fp, "%s %d\n", stock[i].bloodGroup, stock[i].units);

    fclose(fp);
}

void loadStock(void)
{
    FILE *fp;
    char group[10];
    int units;
    int index;
    int i;

    for (i = 0; i < GROUPS; i++) {
        strcpy(stock[i].bloodGroup, GROUP_NAMES[i]);
        stock[i].units = 0;
    }

    fp = fopen("stock.txt", "r");
    if (fp == NULL)
        return;

    while (fscanf(fp, "%9s %d", group, &units) == 2) {
        normalizeGroup(group);
        index = getGroupIndex(group);
        if (index >= 0 && units >= 0)
            stock[index].units = units;
    }
    fclose(fp);
}

void loadDonors(void)
{
    FILE *fp;
    int id, age, idType, card;
    char name[50], group[5], otherID[30];

    fp = fopen("donors.txt", "r");
    if (fp == NULL)
        return;

    while (donorCount < MAX_DONORS &&
           fscanf(fp, "%d|%49[^|]|%d|%4[^|]|%d|",
                  &id, name, &age, group, &idType) == 5) {
        if (idType == 1) {
            if (fscanf(fp, "%d\n", &card) != 1)
                break;
        } else {
            if (fscanf(fp, "%29[^\n]\n", otherID) != 1)
                break;
        }

        donors[donorCount].id = id;
        strcpy(donors[donorCount].name, name);
        donors[donorCount].age = age;
        strcpy(donors[donorCount].bloodGroup, group);
        donors[donorCount].idType = idType;
        if (idType == 1)
            donors[donorCount].identity.cardNumber = card;
        else
            strcpy(donors[donorCount].identity.otherID, otherID);
        donorCount++;
    }
    fclose(fp);
}

void registerDonor(void)
{
    FILE *fp;
    struct Donor d;
    char group[10];
    int i;

    if (donorCount >= MAX_DONORS) {
        printf("Donor limit reached.\n");
        return;
    }

    d.id = readInt("Enter donor ID: ");
    for (i = 0; i < donorCount; i++) {
        if (donors[i].id == d.id) {
            printf("That donor ID already exists.\n");
            return;
        }
    }

    readLine("Enter donor name: ", d.name, sizeof(d.name));
    d.age = readInt("Enter donor age: ");
    if (d.age < 18) {
        printf("This demonstration accepts donor records only for adults (18+).\n");
        return;
    }

    readLine("Enter blood group (A+, A-, B+, B-, AB+, AB-, O+, O-): ",
             group, sizeof(group));
    normalizeGroup(group);
    if (getGroupIndex(group) < 0) {
        printf("Invalid blood group.\n");
        return;
    }
    strcpy(d.bloodGroup, group);

    d.idType = readInt("ID type (1 = donor card number, 2 = other ID): ");
    if (d.idType == 1) {
        d.identity.cardNumber = readInt("Enter donor card number: ");
    } else if (d.idType == 2) {
        readLine("Enter other ID: ", d.identity.otherID,
                 sizeof(d.identity.otherID));
    } else {
        printf("Invalid ID type.\n");
        return;
    }

    fp = fopen("donors.txt", "a");
    if (fp == NULL) {
        printf("Could not open donors.txt. Donor was not saved.\n");
        return;
    }

    if (d.idType == 1) {
        fprintf(fp, "%d|%s|%d|%s|1|%d\n",
                d.id, d.name, d.age, d.bloodGroup,
                d.identity.cardNumber);
    } else {
        fprintf(fp, "%d|%s|%d|%s|2|%s\n",
                d.id, d.name, d.age, d.bloodGroup,
                d.identity.otherID);
    }
    fclose(fp);

    donors[donorCount++] = d;
    printf("Donor registered successfully.\n");
}

void displayDonors(void)
{
    int i;
    if (donorCount == 0) {
        printf("No donor records found.\n");
        return;
    }

    printf("\n--- DONOR DETAILS ---\n");
    for (i = 0; i < donorCount; i++) {
        printf("ID: %d | Name: %s | Age: %d | Blood group: %s\n",
               donors[i].id, donors[i].name,
               donors[i].age, donors[i].bloodGroup);
    }
}

void searchDonor(void)
{
    int choice, id, i, found = 0;
    char group[10];

    printf("1. Search by donor ID\n");
    printf("2. Search by blood group\n");
    choice = readInt("Enter choice: ");

    if (choice == 1) {
        id = readInt("Enter donor ID: ");
        for (i = 0; i < donorCount; i++) {
            if (donors[i].id == id) {
                printf("Found: %s | Age: %d | Blood group: %s\n",
                       donors[i].name, donors[i].age,
                       donors[i].bloodGroup);
                found = 1;
            }
        }
    } else if (choice == 2) {
        readLine("Enter blood group: ", group, sizeof(group));
        normalizeGroup(group);
        if (getGroupIndex(group) < 0) {
            printf("Invalid blood group.\n");
            return;
        }
        for (i = 0; i < donorCount; i++) {
            if (strcmp(donors[i].bloodGroup, group) == 0) {
                printf("ID: %d | Name: %s | Age: %d\n",
                       donors[i].id, donors[i].name, donors[i].age);
                found = 1;
            }
        }
    } else {
        printf("Invalid choice.\n");
        return;
    }

    if (!found)
        printf("No matching donor found.\n");
}

void changeStockUnits(struct BloodUnit *item, int change)
{
    item->units += change;
}

void recordDonation(void)
{
    FILE *fp;
    char group[10];
    int units, index;

    readLine("Enter blood group: ", group, sizeof(group));
    normalizeGroup(group);
    index = getGroupIndex(group);

    if (index < 0) {
        printf("Invalid blood group.\n");
        return;
    }

    units = readInt("Enter donated units: ");
    if (units <= 0) {
        printf("Units must be greater than zero.\n");
        return;
    }

    changeStockUnits(&stock[index], units);
    saveStock();

    fp = fopen("donations.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "Blood group: %s | Units: %d\n", group, units);
        fclose(fp);
    }

    printf("Donation record added and stock updated.\n");
}

void updateBloodStock(void)
{
    char group[10];
    int index, choice, units;
    int newUnits;

    readLine("Enter blood group: ", group, sizeof(group));
    normalizeGroup(group);
    index = getGroupIndex(group);

    if (index < 0) {
        printf("Invalid blood group.\n");
        return;
    }

    printf("1. Add units\n2. Remove units\n");
    choice = readInt("Enter choice: ");
    units = readInt("Enter number of units: ");

    if (units <= 0) {
        printf("Units must be greater than zero.\n");
        return;
    }

    newUnits = stock[index].units;
    if (choice == 1)
        newUnits += units;
    else if (choice == 2)
        newUnits -= units;
    else {
        printf("Invalid choice.\n");
        return;
    }

    if (newUnits < 0) {
        printf("Not enough units in stock.\n");
        return;
    }

    stock[index].units = newUnits;
    saveStock();
    printf("Stock updated successfully.\n");
}

void checkAvailability(void)
{
    int i;
    printf("\n--- BLOOD STOCK ---\n");
    printf("Group\tUnits\tStatus\n");
    for (i = 0; i < GROUPS; i++) {
        printf("%s\t%d\t%s\n",
               stock[i].bloodGroup,
               stock[i].units,
               stock[i].units <= LOW_STOCK_LIMIT ? "Low stock" : "Available");
    }
}

void displayDonationHistory(void)
{
    FILE *fp;
    char line[200];

    fp = fopen("donations.txt", "r");
    if (fp == NULL) {
        printf("No donation history found.\n");
        return;
    }

    printf("\n--- DONATION HISTORY ---\n");
    while (fgets(line, sizeof(line), fp) != NULL)
        printf("%s", line);
    fclose(fp);
}

void registerRequest(void)
{
    FILE *fp;
    struct BloodRequest request;
    char group[10];
    int index;
    const char *status;

    readLine("Enter patient name: ", request.patientName,
             sizeof(request.patientName));
    readLine("Enter required blood group: ", group, sizeof(group));
    normalizeGroup(group);
    index = getGroupIndex(group);

    if (index < 0) {
        printf("Invalid blood group.\n");
        return;
    }
    strcpy(request.bloodGroup, group);

    request.unitsRequired = readInt("Enter required units: ");
    if (request.unitsRequired <= 0) {
        printf("Units must be greater than zero.\n");
        return;
    }

    if (stock[index].units >= request.unitsRequired) {
        stock[index].units -= request.unitsRequired;
        saveStock();
        status = "Recorded-demo";
        printf("Request recorded; demonstration stock count updated.\n");
    } else {
        status = "Unavailable";
        printf("Insufficient recorded stock for this demonstration request.\n");
    }

    fp = fopen("requests.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "Patient: %s | Group: %s | Units: %d | Status: %s\n",
                request.patientName, request.bloodGroup,
                request.unitsRequired, status);
        fclose(fp);
    }
}

void displayRequests(void)
{
    FILE *fp;
    char line[220];

    fp = fopen("requests.txt", "r");
    if (fp == NULL) {
        printf("No request records found.\n");
        return;
    }

    printf("\n--- REQUEST HISTORY ---\n");
    while (fgets(line, sizeof(line), fp) != NULL)
        printf("%s", line);
    fclose(fp);
}

int main(void)
{
    int choice;

    loadDonors();
    loadStock();

    printf("============================================\n");
    printf(" BLOOD BANK AND DONOR MANAGEMENT SYSTEM\n");
    printf("============================================\n");

    do {
        printf("\nMAIN MENU\n");
        printf("1. Register donor\n");
        printf("2. Display donors\n");
        printf("3. Search donor\n");
        printf("4. Record blood donation\n");
        printf("5. Check blood availability\n");
        printf("6. Register blood request (demo only)\n");
        printf("7. Display blood requests\n");
        printf("8. Display donation history\n");
        printf("9. Update blood stock\n");
        printf("10. Exit\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: registerDonor(); break;
            case 2: displayDonors(); break;
            case 3: searchDonor(); break;
            case 4: recordDonation(); break;
            case 5: checkAvailability(); break;
            case 6: registerRequest(); break;
            case 7: displayRequests(); break;
            case 8: displayDonationHistory(); break;
            case 9: updateBloodStock(); break;
            case 10: printf("Thank you for using the system.\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 10);

    return 0;
}
