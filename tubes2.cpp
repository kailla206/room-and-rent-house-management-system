#include "tubes2.h"

void createListParent(ListParent &L) {
    L.first = nullptr;
}

bool isEmptyParent(ListParent L) {
    return L.first == nullptr;
}

bool isEmptyChild(adrParent P) {
    if (P == nullptr) {
        return true;
    }

    return P->firstChild == nullptr;
}

adrParent createParent(Room info) {
    adrParent P = new ElmParent;

    P->info = info;
    P->firstChild = nullptr;
    P->next = nullptr;

    return P;
}

void insertParent(ListParent &L, adrParent P) {
    if (findParent(L, P->info.roomID) != nullptr) {
        cout << "Room ID sudah digunakan." << endl;
        delete P;
        return;
    }

    if (isEmptyParent(L)) {
        L.first = P;
    } else {
        adrParent Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }

    cout << "Room berhasil ditambahkan." << endl;
}

bool deleteParent(ListParent &L, string roomID) {
    if (isEmptyParent(L)) {
        cout << "Data room masih kosong." << endl;
        return false;
    }

    adrParent P = L.first;
    adrParent prev = nullptr;

    while (P != nullptr && P->info.roomID != roomID) {
        prev = P;
        P = P->next;
    }

    if (P == nullptr) {
        cout << "Room tidak ditemukan." << endl;
        return false;
    }

    if (prev == nullptr) {
        L.first = P->next;
    } else {
        prev->next = P->next;
    }

    adrChild C = P->firstChild;

    while (C != nullptr) {
        adrChild temp = C;
        C = C->next;
        delete temp;
    }
    delete P;

    cout << "Room dan seluruh pembayaran berhasil dihapus." << endl;
    return true;
}

adrParent findParent(ListParent L, string key) {
    adrParent P = L.first;

    while (P != nullptr) {
        if (P->info.roomID == key) {
            return P;
        }

        P = P->next;
    }

    return nullptr;
}

adrParent findParentByTenant(ListParent L, string name) {
    adrParent P = L.first;

    while (P != nullptr) {
        if (P->info.tenantName == name) {
            return P;
        }

        P = P->next;
    }

    return nullptr;
}

void printParent(ListParent L) {
    if (isEmptyParent(L)) {
        cout << "Belum ada data room." << endl;
        return;
    }

    adrParent P = L.first;
    int no = 1;

    cout << "========== DAFTAR ROOM ==========" << endl;

    while (P != nullptr) {
        cout << no << ". Room ID       : " << P->info.roomID << endl;
        cout << "   Tenant       : " << P->info.tenantName << endl;
        cout << "   Tipe         : " << P->info.roomType << endl;
        cout << "   Harga sewa   : Rp" << P->info.monthlyRent << endl;

        P = P->next;
        no++;
    }
}

adrChild createChild(Payment info) {
    adrChild C = new ElmChild;

    C->info = info;
    C->next = nullptr;

    return C;
}

bool insertChild(ListParent L, string roomID, adrChild C) {
    adrParent P = findParent(L, roomID);

    if (P == nullptr) {
        cout << "Room tidak ditemukan. Pembayaran tidak dapat ditambahkan." << endl;
        delete C;
        return false;
    }

    if (findChild(P, C->info.period) != nullptr) {
        cout << "Pembayaran untuk periode tersebut sudah ada." << endl;
        delete C;
        return false;
    }

    if (isEmptyChild(P)) {
        P->firstChild = C;
    } else {
        adrChild Q = P->firstChild;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = C;
    }

    cout << "Pembayaran berhasil ditambahkan." << endl;
    return true;
}

bool deleteChild(ListParent L, string roomID, string period) {
    adrParent P = findParent(L, roomID);

    if (P == nullptr) {
        cout << "Room tidak ditemukan." << endl;
        return false;
    }

    if (isEmptyChild(P)) {
        cout << "Room belum memiliki pembayaran." << endl;
        return false;
    }

    adrChild C = P->firstChild;
    adrChild prev = nullptr;

    while (C != nullptr && C->info.period != period) {
        prev = C;
        C = C->next;
    }

    if (C == nullptr) {
        cout << "Pembayaran tidak ditemukan." << endl;
        return false;
    }

    if (prev == nullptr) {
        P->firstChild = C->next;
    } else {
        prev->next = C->next;
    }
    delete C;

    cout << "Pembayaran berhasil dihapus." << endl;
    return true;
}

adrChild findChild(adrParent P, string period) {
    if (P == nullptr) {
        return nullptr;
    }

    adrChild C = P->firstChild;

    while (C != nullptr) {
        if (C->info.period == period) {
            return C;
        }

        C = C->next;
    }

    return nullptr;
}

void printChild(adrParent P) {
    if (P == nullptr) {
        cout << "Room tidak ditemukan." << endl;
        return;
    }

    if (isEmptyChild(P)) {
        cout << "Belum ada riwayat pembayaran." << endl;
        return;
    }

    adrChild C = P->firstChild;
    int no = 1;

    while (C != nullptr) {
        cout << no << ". Periode       : " << C->info.period << endl;
        cout << "   Jumlah bayar : Rp" << C->info.amountPaid << endl;
        cout << "   Metode       : " << C->info.method << endl;
        cout << "   Status       : " << C->info.status << endl;

        C = C->next;
        no++;
    }
}

void printAll(ListParent L) {
    if (isEmptyParent(L)) {
        cout << "Data masih kosong." << endl;
        return;
    }

    adrParent P = L.first;

    cout << "========== SELURUH DATA KOS ==========" << endl;

    while (P != nullptr) {
        cout << endl;
        cout << "Room ID      : " << P->info.roomID << endl;
        cout << "Tenant       : " << P->info.tenantName << endl;
        cout << "Tipe         : " << P->info.roomType << endl;
        cout << "Harga sewa   : Rp" << P->info.monthlyRent << endl;
        cout << "Riwayat pembayaran:" << endl;

        printChild(P);

        cout << "--------------------------------------" << endl;

        P = P->next;
    }
}

int countChild(adrParent P) {
    if (P == nullptr) {
        return 0;
    }

    int jumlah = 0;
    adrChild C = P->firstChild;

    while (C != nullptr) {
        jumlah++;
        C = C->next;
    }

    return jumlah;
}

int totalPaid(adrParent P) {
    if (P == nullptr) {
        return 0;
    }

    int total = 0;
    adrChild C = P->firstChild;

    while (C != nullptr) {
        if (C->info.status == "Paid") {
            total = total + C->info.amountPaid;
        }

        C = C->next;
    }

    return total;
}

void printRoomsWithArrears(ListParent L) {
    if (isEmptyParent(L)) {
        cout << "Belum ada data room." << endl;
        return;
    }

    adrParent P = L.first;
    bool ada = false;

    cout << "========== ROOM DENGAN TUNGGAKAN ==========" << endl;

    while (P != nullptr) {
        adrChild C = P->firstChild;
        int jumlahLate = 0;

        while (C != nullptr) {
            if (C->info.status == "Late" || C->info.status == "Unpaid") {
                jumlahLate++;
            }

            C = C->next;
        }

        if (jumlahLate > 0) {
            cout << "Room ID : " << P->info.roomID << endl;
            cout << "Tenant  : " << P->info.tenantName << endl;
            cout << "Jumlah pembayaran bermasalah : " << jumlahLate << endl;
            cout << "--------------------------------------" << endl;
            ada = true;
        }

        P = P->next;
    }

    if (!ada) {
        cout << "Tidak ada room dengan tunggakan." << endl;
    }
}

int monthlyIncome(ListParent L, string period) {
    int total = 0;
    adrParent P = L.first;

    while (P != nullptr) {
        adrChild C = findChild(P, period);

        if (C != nullptr && C->info.status == "Paid") {
            total = total + C->info.amountPaid;
        }

        P = P->next;
    }

    return total;
}

adrParent roomWithMostPayments(ListParent L) {
    if (isEmptyParent(L)) {
        return nullptr;
    }

    adrParent P = L.first;
    adrParent roomTerbanyak = L.first;
    int jumlahTerbanyak = countChild(L.first);

    while (P != nullptr) {
        int jumlah = countChild(P);

        if (jumlah > jumlahTerbanyak) {
            jumlahTerbanyak = jumlah;
            roomTerbanyak = P;
        }

        P = P->next;
    }

    return roomTerbanyak;
}
void insertDummyData(ListParent &L) {
    Room r;
    Payment p;

    r.roomID = "R001";
    r.tenantName = "Andi";
    r.roomType = "AC";
    r.monthlyRent = 1500000;
    insertParent(L, createParent(r));

    r.roomID = "R002";
    r.tenantName = "Budi";
    r.roomType = "Non-AC";
    r.monthlyRent = 1200000;
    insertParent(L, createParent(r));

    r.roomID = "R003";
    r.tenantName = "Citra";
    r.roomType = "AC";
    r.monthlyRent = 1800000;
    insertParent(L, createParent(r));

    p.period = "01-2027";
    p.amountPaid = 1500000;
    p.method = "Transfer";
    p.status = "Paid";
    insertChild(L, "R001", createChild(p));

    p.period = "02-2027";
    p.amountPaid = 1500000;
    p.method = "Cash";
    p.status = "Late";
    insertChild(L, "R001", createChild(p));

    p.period = "01-2027";
    p.amountPaid = 1200000;
    p.method = "Cash";
    p.status = "Paid";
    insertChild(L, "R002", createChild(p));

    p.period = "01-2027";
    p.amountPaid = 1800000;
    p.method = "Transfer";
    p.status = "Unpaid";
    insertChild(L, "R003", createChild(p));

    p.period = "02-2027";
    p.amountPaid = 1800000;
    p.method = "Transfer";
    p.status = "Paid";
    insertChild(L, "R003", createChild(p));

    cout << "Data sudah siap!" << endl;
}
