#include <iostream>
#include <string>
using namespace std;

struct node {
    int Duration, Priority; 
    string ticketId, reporterName, probDesc, Category, Status;
    node* next;
};

string queue[100];
int front = -1;
int rear = -1;

string stack[100];
int top = -1;

void tambahAwal(node*& head, string ticketId, string probDesc, string reporterName, string Category, int Duration, int Priority){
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

void tampil(node* head) {
    if (head == nullptr) {
        cout << "Belum ada tiket!" << endl;
        return;
    }

    int i = 0;
    node* current = head;

    cout << "\n========== DAFTAR SELURUH TIKET ==========" << endl;

    while (current != nullptr) {
        cout << "Ticket ID           : " << current->ticketId << endl;
        cout << "Reporter Name       : " << current->reporterName << endl;
        cout << "Problem Description : " << current->probDesc << endl;
        cout << "Category            : " << current->Category << endl;
        cout << "Priority            : " << current->Priority << endl;
        cout << "Estimated Duration  : " << current->Duration << " menit" << endl;
        cout << "Status              : " << current->Status << endl;
        cout << "------------------------------------------" << endl;

        current = current->next;
        i++;
    }

    cout << "Total Ticket : " << i << endl;
    cout << "==========================================" << endl;
}

void tampilPending(node* head) {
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

void deletePending(node*& head, string ticketId) {
    node* current = head;
    node* prev = nullptr;

    if (head == nullptr) {
        cout << "List kosong!" << endl;
        return;
    }

    while (current != nullptr) {
        if (current->ticketId == ticketId) {

            if (current->Status == "PENDING") {

                if (prev == nullptr) {
                    head = current->next;
                } else {
                    prev->next = current->next;
                }
                delete current;
                cout << "Tiket berhasil dihapus!" << endl;
            } 
            else {
                cout << "Tiket tidak bisa dihapus!" << endl;
            }

            return;
        }

        prev = current;
        current = current->next;
    }

    cout << "Tiket tidak ditemukan!" << endl;
}


void ubahPending(node* head, string ticketId) {
    node* current = head;
    string namaBaru, descBaru, categoryBaru;
    int priorityBaru, durationBaru;

    while (current != nullptr) {
        if (current->ticketId == ticketId) {

            if (current->Status == "PENDING") {
                cin.ignore();

                cout << "Reporter Name baru: ";
                getline(cin, namaBaru);

                cout << "Problem Description baru: ";
                getline(cin, descBaru);

                cout << "Category baru: ";
                getline(cin, categoryBaru);

                cout << "Priority baru (1-3): ";
                if (!(cin >> priorityBaru)) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Input harus berupa angka!" << endl;
                    return;
                }
                if (priorityBaru < 1 || priorityBaru > 3) {
                    cout << "Priority tidak valid!" << endl;
                return;
                }

                cout << "Estimated Duration baru: ";
                if (!(cin >> durationBaru)) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Input harus berupa angka!" << endl;
                    return;
                }

                if (durationBaru <= 0) {
                    cout << "Durasi tidak valid!" << endl;
                return;
                }
                
                current->reporterName = namaBaru;
                current->probDesc = descBaru;
                current->Category = categoryBaru;
                current->Priority = priorityBaru;
                current->Duration = durationBaru;

                cout << "Tiket berhasil diubah!" << endl;
            } else {
                cout << "Tiket tidak bisa diubah!" << endl;
            }

            return;
        }

        current = current->next;
    }

    cout << "Tiket tidak ditemukan!" << endl;
}

node* search(node* head, string ticketId) {
    node* current = head;

    while (current != nullptr){
        if (current->ticketId == ticketId) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void tampilSearch(node* head, string ticketId) {
    node* hasil = search(head, ticketId);

    if (hasil == nullptr) {
        cout << "Tiket tidak ditemukan!" << endl;
        return;
    }

    cout << "Ticket ID           : " << hasil->ticketId << endl;
    cout << "Reporter Name       : " << hasil->reporterName << endl;
    cout << "Problem Description : " << hasil->probDesc << endl;
    cout << "Category            : " << hasil->Category << endl;
    cout << "Priority            : " << hasil->Priority << endl;
    cout << "Estimated Duration  : " << hasil->Duration << " menit" << endl;
    cout << "Status              : " << hasil->Status << endl;
}

void enqueue(node* head, string ticketId) {
    node* hasil = search(head, ticketId);

    if (hasil == nullptr) {
        cout << "Tiket tidak ditemukan!" << endl;
        return;
    }

    if (hasil->Status != "PENDING") {
        cout << "Tiket tidak bisa masuk antrean!" << endl;
        return;
    }

    if ((rear + 1) % 100 == front) {
        cout << "Antrean penuh!" << endl;
        return;
    }

    if (front == -1) {
        front = 0;
    }

    rear = (rear + 1) % 100;
    queue[rear] = ticketId;

    hasil->Status = "QUEUED";

    cout << "Tiket berhasil masuk antrean!" << endl;
}

void prosesTiket(node* head) {
    if (front == -1) {
        cout << "Antrean kosong!" << endl;
        return;
    }

    if (top == 99) {
        cout << "Stack penuh!" << endl;
        return;
    }

    string ticketId = queue[front];
    node* hasil = search(head, ticketId);

    if (hasil == nullptr) {
        cout << "Tiket tidak ditemukan!" << endl;
        return;
    }

    if (hasil->Status != "QUEUED") {
        cout << "Tiket tidak bisa diproses!" << endl;
        return;
    }

    top++;
    stack[top] = ticketId;

    if (front == rear) {
        front = -1;
        rear = -1;
    } else {
        front = (front + 1) % 100;
    }

    hasil->Status = "COMPLETED";

    cout << "Tiket " << ticketId 
         << " berhasil diselesaikan!" << endl;
}

void tampilQueue(node* head) {
    if (front == -1) {
        cout << "Antrean kosong!" << endl;
        return;
    }

    int i = front;
    int nomor = 1;

    cout << "\n========== ANTREAN TIKET ==========" << endl;

    while (true) {
        node* hasil = search(head, queue[i]);

        if (hasil != nullptr) {
            cout << "Antrean ke-" << nomor << endl;
            cout << "Ticket ID          : " << hasil->ticketId << endl;
            cout << "Reporter Name      : " << hasil->reporterName << endl;
            cout << "Problem Description: " << hasil->probDesc << endl;
            cout << "Category           : " << hasil->Category << endl;
            cout << "Priority           : " << hasil->Priority << endl;
            cout << "Estimated Duration : " << hasil->Duration << " menit" << endl;
            cout << "Status             : " << hasil->Status << endl;
            cout << "-----------------------------------" << endl;
        }

        if (i == rear) {
            break;
        }

        i = (i + 1) % 100;
        nomor++;
    }
}

void tampilRiwayat(node* head) {
    if (top == -1) {
        cout << "Riwayat penyelesaian kosong!" << endl;
        return;
    }

    cout << "\n===== RIWAYAT PENYELESAIAN (TERBARU -> TERLAMA) =====" << endl;

    int nomor = 1;
    for (int i = top; i >= 0; i--) {
        node* hasil = search(head, stack[i]);

        if (hasil != nullptr) {
            cout << "Riwayat ke-" << nomor << endl;
            cout << "Ticket ID           : " << hasil->ticketId << endl;
            cout << "Reporter Name       : " << hasil->reporterName << endl;
            cout << "Problem Description : " << hasil->probDesc << endl;
            cout << "Category            : " << hasil->Category << endl;
            cout << "Priority            : " << hasil->Priority << endl;
            cout << "Estimated Duration  : " << hasil->Duration << " menit" << endl;
            cout << "Status              : " << hasil->Status << endl;
            cout << "-----------------------------------" << endl;
        }
        nomor++;
    }
}

void undoTiket(node* head) {
    if (top == -1) {
        cout << "Riwayat kosong, tidak ada yang bisa di-undo!" << endl;
        return;
    }

    if ((rear + 1) % 100 == front) {
        cout << "Antrean penuh, undo dibatalkan!" << endl;
        return;
    }

    string ticketId = stack[top];
    node* hasil = search(head, ticketId);

    if (hasil == nullptr) {
        cout << "Tiket tidak ditemukan!" << endl;
        return;
    }

    if (hasil->Status != "COMPLETED") {
        cout << "Tiket tidak bisa di-undo!" << endl;
        return;
    }

    top--;

    if (front == -1) {
        front = 0;
    }

    rear = (rear + 1) % 100;
    queue[rear] = ticketId;

    hasil->Status = "QUEUED";

    cout << "Tiket " << ticketId << " dikembalikan ke antrean!" << endl;
}

int main() {
    node* head = nullptr;

    int pilih = -1;
    int Duration, Priority;
    string ticketId, reporterName, probDesc, Category;

    while (pilih != 0) {
        cout << "\n========================================" << endl;
        cout << "       IT HELPDESK TICKETING SYSTEM" << endl;
        cout << "========================================" << endl;
        cout << "1. Tambahkan tiket baru" << endl;
        cout << "2. Tampilkan seluruh tiket" << endl;
        cout << "3. Ubah tiket PENDING" << endl;
        cout << "4. Hapus tiket PENDING" << endl;
        cout << "5. Cari tiket berdasarkan ID" << endl;
        cout << "6. Masukkan tiket ke antrean" << endl;
        cout << "7. Proses tiket berikutnya" << endl;
        cout << "8. Tampilkan antrean tiket" << endl;
        cout << "9. Tampilkan riwayat penyelesaian" << endl;
        cout << "10. Undo penyelesaian terakhir" << endl;
        cout << "0. Keluar" << endl;
        cout << "========================================" << endl;
        cout << "Pilih menu: ";

        if (!(cin >> pilih)) {
            if (cin.eof()) {
                break;
            }

            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Pilihan tidak valid!" << endl;
            pilih = -1;
            continue;
        }

        switch (pilih) {
            case 1:
                cout << "Ticket ID: ";
                cin >> ticketId;
                cin.ignore(10000, '\n');

                cout << "Reporter Name: ";
                getline(cin, reporterName);

                cout << "Problem Description: ";
                getline(cin, probDesc);

                cout << "Category: ";
                getline(cin, Category);

                cout << "Priority (1-3): ";
                if (!(cin >> Priority)) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Priority harus berupa angka!" << endl;
                    break;
                }

                cout << "Estimated Duration (menit): ";
                if (!(cin >> Duration)) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Durasi harus berupa angka!" << endl;
                    break;
                }

                tambahAwal(head, ticketId, probDesc,
                           reporterName, Category,
                           Duration, Priority);
                break;

            case 2:
                tampil(head);
                break;

            case 3:
                tampilPending(head);

                cout << "Masukkan Ticket ID yang ingin diubah: ";
                cin >> ticketId;

                ubahPending(head, ticketId);
                break;

            case 4:
                tampilPending(head);

                cout << "Masukkan Ticket ID yang ingin dihapus: ";
                cin >> ticketId;

                deletePending(head, ticketId);
                break;

            case 5:
                cout << "Masukkan Ticket ID yang dicari: ";
                cin >> ticketId;

                tampilSearch(head, ticketId);
                break;

            case 6:
                tampilPending(head);

                cout << "Masukkan Ticket ID ke antrean: ";
                cin >> ticketId;

                enqueue(head, ticketId);
                break;

            case 7:
                prosesTiket(head);
                break;

            case 8:
                tampilQueue(head);
                break;

            case 9:
                tampilRiwayat(head);
                break;

            case 0:
                cout << "Program selesai!" << endl;
                break;

            default:
                cout << "Pilihan tidak valid!" << endl;
                break;
        }
    }

    while (head != nullptr) {
        node* temp = head;
        head = head->next;
        delete temp;
    }

    return 0;
}