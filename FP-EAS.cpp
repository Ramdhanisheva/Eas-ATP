#include <iostream>
#include <string>

using namespace std;

struct node {
    int Duration, Priority; 
    string ticketId, reporterName, probDesc, Category, Status;
    node* next;
};

void tambahTiket(node*& head, string ticketId, string probDesc, string reporterName, string Category, int Duration, int Priority){
    
    node* current = head;

    while (current != nullptr) {
    if (current->ticketId == ticketId) {
        cout << "Ticket ID sudah digunakan!" << endl;
        return;
    }

    current = current->next;
    }

    if (Priority < 1 || Priority > 3) {
    cout << "Priority tidak valid!" << endl;
    return;
    }

    if (Duration <= 0) {
    cout << "Durasi tidak valid!" << endl;
    return;
    }

    node* newNode = new node {Duration, Priority, ticketId, reporterName, probDesc, Category, "PENDING", head};
    head = newNode;

}

void tampilTiket(node* head){
    node* current = head;

    cout << "=== DAFTAR TIKET PENDING ===" << endl;

    while (current != nullptr) {
        if (current->Status == "PENDING") {
            cout << "Ticket ID : " << current->ticketId << endl;
            cout << "Reporter  : " << current->reporterName << endl;
            cout << "Problem   : " << current->probDesc << endl;
            cout << "Category  : " << current->Category << endl;
            cout << "Priority  : " << current->Priority << endl;
            cout << "Duration  : " << current->Duration << " menit" << endl;
            cout << "Status    : " << current->Status << endl;
            cout << "------------------------" << endl;
        }

        current = current->next;
    }
}

void ubahPending(node* head, string ticketId) {
    node* current = head;

    while (current != nullptr && current->ticketId != ticketId) {
        current = current->next;
    }

    if (current == nullptr) {
        cout << "Tiket tidak ditemukan!" << endl;
        return;
    }

    if (current->Status != "PENDING") {
        cout << "Tiket tidak bisa diubah!" << endl;
        return;
    }

    string probDesc, reporterName, Category, sisa;
    int Duration, Priority;

    cout << "Problem baru      : ";
    if (!getline(cin, probDesc)) return;
    cout << "Reporter baru     : ";
    if (!getline(cin, reporterName)) return;
    cout << "Category baru     : ";
    if (!getline(cin, Category)) return;

    cout << "Duration baru     : ";
    if (!(cin >> Duration)) {
        if (!cin.eof()) {
            cin.clear();
            getline(cin, sisa);
        }
        cout << "Durasi tidak valid!" << endl;
        return;
    }
    getline(cin, sisa);
    if (Duration <= 0 || sisa.find_first_not_of(" \t\r") != string::npos) {
        cout << "Durasi tidak valid!" << endl;
        return;
    }

    cout << "Priority baru (1-3): ";
    if (!(cin >> Priority)) {
        if (!cin.eof()) {
            cin.clear();
            getline(cin, sisa);
        }
        cout << "Priority tidak valid!" << endl;
        return;
    }
    getline(cin, sisa);
    if (Priority < 1 || Priority > 3 || sisa.find_first_not_of(" \t\r") != string::npos) {
        cout << "Priority tidak valid!" << endl;
        return;
    }

    current->probDesc = probDesc;
    current->reporterName = reporterName;
    current->Category = Category;
    current->Duration = Duration;
    current->Priority = Priority;

    cout << "Tiket berhasil diubah!" << endl;
}

void deletePending(node*& head, string ticketId) {
    node* current = head;
    node* prev = nullptr;

    while (current != nullptr && current->ticketId != ticketId) {
        prev = current;
        current = current->next;
    }

    if (current == nullptr) {
        cout << "Tiket tidak ditemukan!" << endl;
        return;
    }

    if (current->Status != "PENDING") {
        cout << "Tiket tidak bisa dihapus!" << endl;
        return;
    }

    if (prev == nullptr) {
        head = current->next;
    } else {
        prev->next = current->next;
    }

    delete current;
    cout << "Tiket berhasil dihapus!" << endl;
}

int main(){
    node* head = nullptr;
    int pilihan;

    do {
        cout << "\n=== MENU TIKET ===" << endl;
        cout << "1. Tambah tiket" << endl;
        cout << "2. Tampil tiket pending" << endl;
        cout << "3. Ubah tiket pending" << endl;
        cout << "4. Hapus tiket pending" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;

        if (cin.eof()) {
            break;  
        }

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Input tidak valid!" << endl;
            continue;
        }

        cin.ignore(1000, '\n');

        if (pilihan == 1) {
            string ticketId, probDesc, reporterName, Category;
            int Duration, Priority;

            cout << "Ticket ID    : ";
            getline(cin, ticketId);
            cout << "Problem      : ";
            getline(cin, probDesc);
            cout << "Reporter     : ";
            getline(cin, reporterName);
            cout << "Category     : ";
            getline(cin, Category);
            cout << "Duration     : ";
            cin >> Duration;
            cout << "Priority(1-3): ";
            cin >> Priority;
            cin.ignore(1000, '\n');

            tambahTiket(head, ticketId, probDesc, reporterName, Category, Duration, Priority);
        }
        else if (pilihan == 2) {
            tampilTiket(head);
        }
        else if (pilihan == 3) {
            string ticketId;
            cout << "Ticket ID: ";
            getline(cin, ticketId);
            ubahPending(head, ticketId);
        }
        else if (pilihan == 4) {
            string ticketId;
            cout << "Ticket ID: ";
            getline(cin, ticketId);
            deletePending(head, ticketId);
        }

    } while (pilihan != 0);

    return 0;
}
