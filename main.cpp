            }

            if (P == nullptr) {
                cout << "Room tidak ditemukan." << endl;
            } else {
                cout << "Room ID      : " << P->info.roomID << endl;
                cout << "Tenant       : " << P->info.tenantName << endl;
                cout << "Tipe         : " << P->info.roomType << endl;
                cout << "Harga sewa   : Rp" << P->info.monthlyRent << endl;
            }

        } else if (choice == 4) {
            cout << "Room ID yang dihapus: ";
            cin >> id;
            deleteParent(L, id);

        } else if (choice == 5) {
            cout << "Room ID                       : ";
            cin >> id;
            cout << "Periode (MM-YYYY)             : ";
            cin >> p.period;
            cout << "Nominal bayar                 : ";
            cin >> p.amountPaid;
            cout << "Metode (Cash / Transfer)      : ";
            cin >> p.method;
            cout << "Status (Paid / Late / Unpaid) : ";
            cin >> p.status;

            insertChild(L, id, createChild(p));

        } else if (choice == 6) {
            cout << "Room ID: ";
            cin >> id;

            P = findParent(L, id);

            if (P == nullptr) {
                cout << "Room tidak ditemukan." << endl;
            } else {
                printChild(P);
            }

        } else if (choice == 7) {
            cout << "Room ID: ";
            cin >> id;
            P = findParent(L, id);

            if (P == nullptr) {
                cout << "Room tidak ditemukan." << endl;
            } else {
                cout << "Periode (MM-YYYY): ";
                cin >> period;

                C = findChild(P, period);

                if (C == nullptr) {
                    cout << "Pembayaran tidak ditemukan." << endl;
                } else {
                    cout << "Periode : " << C->info.period << endl;
                    cout << "Jumlah  : Rp." << C->info.amountPaid << endl;
                    cout << "Metode  : " << C->info.method << endl;
                    cout << "Status  : " << C->info.status << endl;
                }
            }

        } else if (choice == 8) {
            cout << "Room ID: ";
            cin >> id;
            cout << "Periode (MM-YYYY): ";
            cin >> period;

            deleteChild(L, id, period);

        } else if (choice == 9) {
            printAll(L);

        } else if (choice == 10) {
            cout << "Room ID: ";
            cin >> id;

            P = findParent(L, id);

            if (P == nullptr) {
                cout << "Room tidak ditemukan." << endl;
            } else {
                cout << "Jumlah pembayaran : " << countChild(P) << endl;
                cout << "Total pembayaran berstatus Paid : Rp" << totalPaid(P) << endl;
            }

        } else if (choice == 11) {
            printRoomsWithArrears(L);

        } else if (choice == 12) {
            cout << "Periode (MM-YYYY): ";
            cin >> period;

            cout << "Total pendapatan periode " << period << " : Rp"
                 << monthlyIncome(L, period) << endl;

        } else if (choice == 13) {
            P = roomWithMostPayments(L);

            if (P == nullptr) {
                cout << "Belum ada data room." << endl;
            } else if (countChild(P) == 0) {
                cout << "Belum ada room yang memiliki pembayaran." << endl;
            } else {
                cout << "Room dengan pembayaran terbanyak:" << endl;
                cout << "Room ID : " << P->info.roomID << endl;
                cout << "Tenant  : " << P->info.tenantName << endl;
                cout << "Jumlah pembayaran : " << countChild(P) << endl;
            }

        } else if (choice != 0) {
            cout << "Menu tidak valid." << endl;
        }
    }

    cout << "Program selesai." << endl;

    return 0;
}
