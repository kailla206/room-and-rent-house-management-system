#ifndef TUBES2_H_INCLUDED
#define TUBES2_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

typedef struct ElmChild *adrChild; 
typedef struct ElmParent *adrParent; 

struct Room {
    string roomID;
    string tenantName;
    string roomType;
    int monthlyRent;
};
struct Payment {
    string period;
    int amountPaid;
    string method;
    string status;
};
struct ElmChild {
    Payment info;
    adrChild next;
};
struct ElmParent {
    Room info;
    adrChild firstChild;
    adrParent next;
};
struct ListParent {
    adrParent first;
};
void createListParent(ListParent &L);
bool isEmptyParent(ListParent L);
bool isEmptyChild(adrParent P);
adrParent createParent(Room info);
void insertParent(ListParent &L, adrParent P);
bool deleteParent(ListParent &L, string roomID);
adrParent findParent(ListParent L, string key);
adrParent findParentByTenant(ListParent L, string name);
void printParent(ListParent L);
adrChild createChild(Payment info);
bool insertChild(ListParent L, string roomID, adrChild C);
bool deleteChild(ListParent L, string roomID, string period);
adrChild findChild(adrParent P, string period);
void printChild(adrParent P);
void printAll(ListParent L);
int countChild(adrParent P);
int totalPaid(adrParent P);
void printRoomsWithArrears(ListParent L);
int monthlyIncome(ListParent L, string period);
adrParent roomWithMostPayments(ListParent L);
void insertDummyData(ListParent &L);

#endif
