#ifndef BLOODBANK_H
#define BLOODBANK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define LOW_STOCK_LIMIT 5

union DonorIdentity {
    char donorCard[20];
    char otherID[20];
};

struct Donor {
    int id;
    char name[50];
    int age;
    char group[5];
    char phone[15];
    union DonorIdentity identity;
};

struct BloodUnit {
    char group[5];
    int units;
};

struct BloodRequest {
    int id;
    char patient[50];
    char group[5];
    int units;
    char status[30];
};

void readLine(char text[], int size);
int readInt(void);

void registerDonor(void);
void displayDonors(void);
void searchDonor(void);

void recordDonation(void);
void updateBloodStock(void);
void checkAvailability(void);
void displayDonationHistory(void);

void registerRequest(void);
void displayRequests(void);

#endif
