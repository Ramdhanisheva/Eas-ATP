#include <iostream>
#include <string>

using namespace std;

struct node {
    int Duration, Priority;
    string ticketId, reporterName, probDesc, Category, Status;
    node* next;
};

// MENU 6, 7, 8: Queue array kapasitas 100, isinya ID//
const int CAP = 100;

string queueArr[CAP];
int qFront = 0, qRear = 0, qCount = 0;

string stackArr[CAP];
int top = -1;

// Menu 1: Menambahkan tiket baru
void tambahTiket(node*& head, string ticketId, string probDesc, string reporterName, string Category, int Duration, int Priority){

    if (ticketId.empty()) {
        cout << "Ticket ID tidak boleh kosong!" << endl;
        return;
    }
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
    cout << "Tiket berhasil ditambahkan!" << endl;

}

// Menu 2: Menampilkan seluruh tiket
void tampilTiket(node* head){
    node* current = head;

    if (head == nullptr) {
        cout << "Belum ada tiket!" << endl;
    return;
    }

    int i = 0;

    cout << "=== DAFTAR TIKET ===" << endl;

    while (current != nullptr) {
         
            cout << "Ticket ID : " << current->ticketId << endl;
            cout << "Reporter  : " << current->reporterName << endl;
            cout << "Problem   : " << current->probDesc << endl;
            cout << "Category  : " << current->Category << endl;
            cout << "Priority  : " << current->Priority << endl;
            cout << "Duration  : " << current->Duration << " menit" << endl;
            cout << "Status    : " << current->Status << endl;
            cout << "------------------------" << endl;

        current = current->next;
        i++;
    }
    cout << "Jumlah Tiket : " << i << endl;
}

// Menu 3: Mengubah tiket berstatus PENDING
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

    string probDesc, reporterName, Category;
    int Duration, Priority;

    cout << "Problem baru      : ";
    if (!getline(cin, probDesc)) return;

    cout << "Reporter baru     : ";
    if (!getline(cin, reporterName)) return;

    cout << "Category baru     : ";
    if (!getline(cin, Category)) return;

    cout << "Duration baru     : ";
    cin >> Duration;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Input tidak valid!" << endl;
        return;
    }

    cin.ignore(1000, '\n');

    if (Duration <= 0) {
        cout << "Durasi tidak valid!" << endl;
        return;
    }

    cout << "Priority baru (1-3): ";
    cin >> Priority;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Input tidak valid!" << endl;
        return;
    }

    cin.ignore(1000, '\n');

    if (Priority < 1 || Priority > 3) {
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

// Menu 4: Menghapus tiket berstatus PENDING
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

//Fungsi bantu cari tiket pakai ID (dipakai Menu 5 dan 6)
node* findTicketById(node* head, string ticketId) {
    node* curr = head;
    while (curr != nullptr) {
        if (curr->ticketId == ticketId) return curr;
        curr = curr->next;
    }
    return nullptr;
}

// Fungsi bantu push ke queue (dipakai Menu 6)
void pushToQueue(node* target) {
    if (target->Status != "PENDING") {
        cout << "[Gagal] Tiket sudah berada di antrean atau sudah selesai (Status: "
             << target->Status << ")." << endl;
        return;
    }

    if (qCount == CAP) {
        cout << "[Gagal] Antrean penuh." << endl;
        return;
    }

    target->Status = "QUEUED";

    queueArr[qRear] = target->ticketId;
    qRear = (qRear + 1) % CAP;
    qCount++;

    cout << ">> Tiket #" << target->ticketId << " berhasil masuk ke antrean pemrosesan." << endl;
}

// Menu 5: Mencari tiket berdasarkan ID
void searchTicket(node* head) {
    string ticketId;
    cout << "Masukkan Ticket ID yang dicari: ";
    getline(cin, ticketId);

    node* target = findTicketById(head, ticketId);
    if (target == nullptr) {
        cout << "[Info] Tiket dengan ID #" << ticketId << " tidak ditemukan." << endl;
        return;
    }

    cout << "\n--- Detail Tiket #" << target->ticketId << " ---\n"
         << "Pelapor   : " << target->reporterName << "\n"
         << "Masalah   : " << target->probDesc << "\n"
         << "Kategori  : " << target->Category << "\n"
         << "Prioritas : " << target->Priority << "\n"
         << "Durasi    : " << target->Duration << " menit\n"
         << "Status    : " << target->Status << "\n";
}

//  Menu 6: Memasukkan tiket ke antrean (Enqueue - FIFO)
void enqueueTicket(node* head) {
    string ticketId;
    cout << "Masukkan Ticket ID untuk dimasukkan ke antrean: ";
    getline(cin, ticketId);

    node* target = findTicketById(head, ticketId);
    if (target == nullptr) {
        cout << "[Error] Tiket tidak ditemukan." << endl;
        return;
    }

    pushToQueue(target);
}

// Menu 7: Memproses tiket berikutnya hingga selesai (Dequeue)
void processNextTicket(node* head){
    if(qCount == 0){
        cout << "[Info] Antrean pemrosesan kosong." << endl;
        return;
    }

    if (top == CAP - 1) {
        cout << "[Gagal] Stack riwayat penuh, tiket tidak diproses." << endl;
        return;
    }

    string currentId = queueArr[qFront];
    qFront = (qFront + 1) % CAP;
    qCount--;

    node* processedTicket = findTicketById(head, currentId);

    if (processedTicket != nullptr) {
        processedTicket->Status = "COMPLETED";

        top++;
        stackArr[top] = currentId;

        cout << ">> Memproses & Menyelesaikan Tiket #" << processedTicket->ticketId
             << " (" << processedTicket->reporterName << " - "
             << processedTicket->probDesc << ") [Estimasi: "
             << processedTicket->Duration << " menit]." << endl;
    } else {
        cout << "[Error] Data tiket #" << currentId << " tidak ditemukan di sistem." << endl;
    }
}

// Menu 8: Menampilkan antrean tiket
void displayQueue(node* head){
    if(qCount == 0){
        cout << "[Info] Antrean saat ini kosong." << endl;
        return;
    }

    cout << "\n=== ANTREAN PEMROSESAN TIKET ===" << endl;
    for (int i = 0; i < qCount; i++) {
        int idx = (qFront + i) % CAP;
        string currentId = queueArr[idx];

        node* t = findTicketById(head, currentId);
        if (t != nullptr) {
            cout << (i + 1) << ". ID: #" << t->ticketId
                 << " | Pelapor: " << t->reporterName
                 << " | Masalah: " << t->probDesc
                 << " | Durasi: " << t->Duration << " menit" << endl;
        }
    }
    cout << "================================" << endl;
}

// Menu 9: Menampilkan riwayat penyelesaian (terbaru ke terlama)
void tampilRiwayat(node* head) {
    if (top == -1) {
        cout << "[Info] Riwayat penyelesaian kosong." << endl;
        return;
    }

    cout << "\n=== RIWAYAT PENYELESAIAN (TERBARU -> TERLAMA) ===" << endl;

    int nomor = 1;
    for (int i = top; i >= 0; i--) {
        node* t = findTicketById(head, stackArr[i]);

        if (t != nullptr) {
            cout << nomor << ". ID: #" << t->ticketId
                 << " | Pelapor: " << t->reporterName
                 << " | Masalah: " << t->probDesc
                 << " | Durasi: " << t->Duration << " menit" << endl;
        }
        nomor++;
    }
    cout << "=================================================" << endl;
}

// Menu 10: Membatalkan penyelesaian terakhir dan mengantrekan ulang (Undo)
void undoTiket(node* head) {
    if (top == -1) {
        cout << "[Info] Riwayat kosong, tidak ada yang bisa di-undo." << endl;
        return;
    }

    if (qCount == CAP) {
        cout << "[Gagal] Antrean penuh, undo dibatalkan." << endl;
        return;
    }

    string ticketId = stackArr[top];
    node* t = findTicketById(head, ticketId);

    if (t == nullptr) {
        cout << "[Error] Tiket tidak ditemukan." << endl;
        return;
    }

    if (t->Status != "COMPLETED") {
        cout << "[Error] Tiket tidak bisa di-undo (Status: " << t->Status << ")." << endl;
        return;
    }

    top--;

    queueArr[qRear] = ticketId;
    qRear = (qRear + 1) % CAP;
    qCount++;

    t->Status = "QUEUED";

    cout << ">> Tiket #" << ticketId << " dikembalikan ke antrean." << endl;
}

// Menu 11 (Bubble Sort)
void sortByPriority(node* head) {
    if (head == nullptr || head->next == nullptr) {
        cout << "Data tidak cukup untuk diurutkan." << endl;
        return;
    }

    bool swapped;
    node* current;
    node* lastSortedBoundary = nullptr;

    do {
        swapped = false;
        current = head;

        while (current->next != lastSortedBoundary) {
            if (current->Priority > current->next->Priority) {
                
                int tempDuration = current->Duration;
                current->Duration = current->next->Duration;
                current->next->Duration = tempDuration;

                int tempPriority = current->Priority;
                current->Priority = current->next->Priority;
                current->next->Priority = tempPriority;

                string tempId = current->ticketId;
                current->ticketId = current->next->ticketId;
                current->next->ticketId = tempId;

                string tempReporter = current->reporterName;
                current->reporterName = current->next->reporterName;
                current->next->reporterName = tempReporter;

                string tempProb = current->probDesc;
                current->probDesc = current->next->probDesc;
                current->next->probDesc = tempProb;

                string tempCat = current->Category;
                current->Category = current->next->Category;
                current->next->Category = tempCat;

                string tempStatus = current->Status;
                current->Status = current->next->Status;
                current->next->Status = tempStatus;

                swapped = true;
            }
            current = current->next;
        }
        lastSortedBoundary = current;

    } while (swapped);

    cout << ">> Data tiket berhasil diurutkan berdasarkan Prioritas (Ascending)." << endl;
}

// Menu 12 (Selection Sort)
void sortByDuration(node* head) {
    if (head == nullptr || head->next == nullptr) {
        cout << "Data tidak cukup untuk diurutkan." << endl;
        return;
    }

    node* current = head;

    while (current != nullptr) {
        node* minimum = current;
        node* temp = current->next;

        while (temp != nullptr) {
            if (temp->Duration < minimum->Duration) {
                minimum = temp;
            }
            temp = temp->next;
        }

        if (minimum != current) {
            int tempDuration = current->Duration;
            current->Duration = minimum->Duration;
            minimum->Duration = tempDuration;
            int tempPriority = current->Priority;
            current->Priority = minimum->Priority;
            minimum->Priority = tempPriority;
            string tempticketId = current->ticketId;
            current->ticketId = minimum->ticketId;
            minimum->ticketId = tempticketId;
            string tempreporterName = current->reporterName;
            current->reporterName = minimum->reporterName;
            minimum->reporterName = tempreporterName;
            string tempprobDesc = current->probDesc;
            current->probDesc = minimum->probDesc;
            minimum->probDesc = tempprobDesc;
            string tempCategory = current->Category;
            current->Category = minimum->Category;
            minimum->Category = tempCategory;
            string tempStatus = current->Status;
            current->Status = minimum->Status;
            minimum->Status = tempStatus;
        }

        current = current->next;
    }

    cout << ">> Data tiket berhasil diurutkan berdasarkan Durasi (Ascending)." << endl;
}

// Menu 13: Menghitung jumlah tiket selesai (Rekursif)
int hitungTiketSelesai(node* current) {
    // Base case: akhir list atau list kosong
    if (current == nullptr) {
        return 0;
    }

    int nilaiTiketIni = 0;
    if (current->Status == "COMPLETED") {
        nilaiTiketIni = 1;
    }

    return nilaiTiketIni + hitungTiketSelesai(current->next);
}

// Menu 14: Menghitung total estimasi durasi tiket belum selesai (Rekursif)
int hitungDurasiBelumSelesai(node* current) {
    // Base case: akhir list atau list kosong
    if (current == nullptr) {
        return 0;
    }

    int durasiTiketIni = 0;
    if (current->Status != "COMPLETED") {
        durasiTiketIni = current->Duration;
    }

    return durasiTiketIni + hitungDurasiBelumSelesai(current->next);
}

int main(){
    node* head = nullptr;
    int pilihan;

    do {
        cout << "\n=== MENU TIKET ===" << endl;
        cout << "1. Tambah tiket" << endl;
        cout << "2. Tampil seluruh tiket" << endl;
        cout << "3. Ubah tiket pending" << endl;
        cout << "4. Hapus tiket pending" << endl;
        cout << "5. Cari tiket berdasarkan ID" << endl;
        cout << "6. Masukkan tiket ke antrean" << endl;
        cout << "7. Proses Tiket Berikutnya" << endl;
        cout << "8. Tampilkan Antrean Tiket" << endl;
        cout << "9. Tampilkan Riwayat Penyelesaian" << endl;
        cout << "10. Undo Penyelesaian Terakhir" << endl;
        cout << "11. Mengurutkan Berdasarkan Angka Priority" << endl;
        cout << "12. Mengurutkan Berdasarkan Duration" << endl;
        cout << "13. Menghitung Jumlah Tiket Selesai" << endl;
        cout << "14. Menghitung Total Durasi Tiket Belum Selesai" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Input tidak valid!" << endl;
            pilihan = -1;
            continue;
        }

        cin.ignore(1000, '\n');

        // Menu 1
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
            if (!(cin >> Duration)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Duration harus berupa angka!" << endl;
                continue;
            }
            cout << "Priority(1-3): ";
            if (!(cin >> Priority)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Priority harus berupa angka!" << endl;
                continue;
            }
            cin.ignore(1000, '\n');

            tambahTiket(head, ticketId, probDesc, reporterName, Category, Duration, Priority);
        }
        // Menu 2
        else if (pilihan == 2) {
            tampilTiket(head);
        }
        // Menu 3
        else if (pilihan == 3) {
            string ticketId;
            cout << "Ticket ID: ";
            getline(cin, ticketId);
            ubahPending(head, ticketId);
        }
        // Menu 4
        else if (pilihan == 4) {
            string ticketId;
            cout << "Ticket ID: ";
            getline(cin, ticketId);
            deletePending(head, ticketId);
        }
        // Menu 5
        else if (pilihan == 5) {
            searchTicket(head);
        }
        // Menu 6
        else if (pilihan == 6) {
            enqueueTicket(head);
        }
        // Menu 7
        else if (pilihan == 7) {
            processNextTicket(head);
        }
        // Menu 8
        else if (pilihan == 8) {
            displayQueue(head);
        }
        // Menu 9
        else if (pilihan == 9) {
            tampilRiwayat(head);
        }
        // Menu 10
        else if (pilihan == 10) {
            undoTiket(head);
        }
        // Menu 11
        else if (pilihan == 11) {
            sortByPriority(head);
        }
        // Menu 12
        else if (pilihan == 12) {
            sortByDuration(head);
        }
        // Menu 13
        else if (pilihan == 13) {
            int jumlahSelesai = hitungTiketSelesai(head);
            cout << "Jumlah tiket selesai: " << jumlahSelesai << endl;
        }
        // Menu 14
        else if (pilihan == 14) {
            int totalDurasi = hitungDurasiBelumSelesai(head);
            cout << "Total durasi tiket belum selesai: " << totalDurasi << " menit" << endl;
        }
        else if (pilihan != 0) {
            cout << "Pilihan tidak valid!" << endl;
        }

    } while (pilihan != 0);

    return 0;
}
