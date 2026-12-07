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

int main(){
    node* head = nullptr;
    int pilihan;

    do {
        cout << "\n=== MENU TIKET ===" << endl;
        cout << "1. Tambah tiket" << endl;
        cout << "2. Tampil tiket pending" << endl;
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

    } while (pilihan != 0);

    return 0;
}