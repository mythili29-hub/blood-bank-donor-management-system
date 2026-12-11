#include "bloodbank.h"

int main(void)
{
    int choice;

    do {
        printf("\n====================================");
        printf("\n BLOOD BANK AND DONOR MANAGEMENT");
        printf("\n====================================");
        printf("\n1. Register Donor");
        printf("\n2. Display Donors");
        printf("\n3. Search Donor");
        printf("\n4. Record Donation");
        printf("\n5. Update Sample Blood Stock");
        printf("\n6. Check Sample Stock Records");
        printf("\n7. Register Emergency Request");
        printf("\n8. Display Request History");
        printf("\n9. Display Donation History");
        printf("\n0. Exit");
        printf("\n\nEnter your choice: ");

        choice = readInt();

        switch (choice) {
            case 1: registerDonor(); break;
            case 2: displayDonors(); break;
            case 3: searchDonor(); break;
            case 4: recordDonation(); break;
            case 5: updateBloodStock(); break;
            case 6: checkAvailability(); break;
            case 7: registerRequest(); break;
            case 8: displayRequests(); break;
            case 9: displayDonationHistory(); break;
            case 0: printf("\nThank you for using the system!\n"); break;
            default: printf("\nInvalid choice. Try again.\n");
        }
    } while (choice != 0);

    return 0;
}
