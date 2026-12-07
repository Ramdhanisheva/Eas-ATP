#include <iostream>
#include <string>

using namespace std;

// Metode Doubly Linked List

// 1. Data Tiket (Linked List)
struct Ticket {
    int id;
    string reporterName;
    string problemDescription;
    string category; // Contoh: Hardware, Software, Network, Account
    int priority; // 1 = tinggi, 2 = sedang, 3 = rendah
    int duration; // dalam menit
    string status; // "PENDING", "IN_QUEUE", "COMPLETED"
    Ticket* next;
};

// 2. Struct Node Antrean (Queue FIFO)
struct QueueNode {
    Ticket* ticketRef;
    QueueNode* next;
};

// 3. Stack Node Antrean Selesai (Stack LIFO)

struct StackNode {
    Ticket* ticketRef;
    StackNode* next;
};

// Pointer Global untuk Linked List
Ticket* headList = nullptr;

// Pointer Global untuk Queue (Front & Rear)
QueueNode* frontQueue = nullptr;
QueueNode* rearQueue = nullptr;

// Pointer Global untuk Stack (Top)
StackNode* topStack = nullptr;

// Fungsi bantu cari tiket pake ID
Ticket* findTicketById(int id) {
    Ticket* curr = headList;
    while (curr != nullptr) {
        if (curr->id == id) return curr;
        curr = curr->next;
    }
    return nullptr;
}

// Fungsi push ke queue
void pushToQueue(Ticket* target) {
    if (target->status != "PENDING") {
        cout << "[Gagal] Tiket sudah berada di antrean atau sudah selesai (Status: " 
             << target->status << ").\n";
        return;
    }

    target->status = "IN_QUEUE";

    QueueNode* newQNode = new QueueNode{target, nullptr};
    if (rearQueue == nullptr) {
        frontQueue = rearQueue = newQNode;
    } else {
        rearQueue->next = newQNode;
        rearQueue = newQNode;
    }

    cout << ">> Tiket #" << target->id << " berhasil masuk ke antrean pemrosesan.\n";
}

// Fungsi push ke stack
void pushStack(Ticket* ticket) {
    StackNode* newStack = new StackNode();
    newStack->ticketRef = ticket;
    newStack->next = topStack;
    topStack = newStack;
}

// Fungsi pop dari stack 
void popStack(){
    if (topStack == nullptr) {
        cout << "[Info] Riwayat tiket selesai (Stack) kosong.\n";
        return;
    }

    StackNode* temp = topStack;
    topStack = topStack->next;

    delete temp;
}

// Menu 1: Menambahkan tiket baru ke Linked List
void addTicket() {
    int id, priority, duration;
    string name, desc, cat;

    cout << "Masukkan Ticket ID (angka): ";
    cin >> id;
    if (findTicketById(id) != nullptr) {
        cout << "[Error] Ticket ID sudah digunakan!\n";
        return;
    }
    cin.ignore();

    cout << "Nama Pelapor: ";
    getline(cin, name);
    cout << "Deskripsi Masalah: ";
    getline(cin, desc);
    cout << "Kategori: ";
    getline(cin, cat);
    cout << "Prioritas (1=Tinggi, 2=Sedang, 3=Rendah): ";
    cin >> priority;
    cout << "Estimasi Durasi (menit): ";
    cin >> duration;

    Ticket* newTicket = new Ticket{
        id, name, desc, cat, priority, duration, "PENDING", nullptr
    };

    if (headList == nullptr) {
        headList = newTicket;
    } else {
        Ticket* curr = headList;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = newTicket;
    }
    cout << ">> Tiket #" << id << " berhasil ditambahkan dengan status PENDING.\n";
}

// Menu 2: Menampilkan seluruh tiket di Linked List
void displayAllTickets() {
    if (headList == nullptr) {
        cout << "[Info] Belum ada tiket terdaftar.\n";
        return;
    }

    cout << "\n=== DAFTAR SELURUH TIKET ===\n";
    Ticket* curr = headList;
    while (curr != nullptr) {
        cout << "ID: #" << curr->id
             << " | Pelapor: " << curr->reporterName
             << " | Kategori: " << curr->category
             << " | Prioritas: " << curr->priority
             << " | Durasi: " << curr->duration << " mnt"
             << " | Status: " << curr->status << "\n"
             << "   Masalah: " << curr->problemDescription << "\n";
        curr = curr->next;
    }
    cout << "===========================\n";
}

// Menu 3: Mengubah tiket berstatus PENDING
void editPendingTicket() {
    int id;
    cout << "Masukkan Ticket ID yang ingin diubah: ";
    cin >> id;

    Ticket* target = findTicketById(id);
    if (target == nullptr) {
        cout << "[Error] Tiket tidak ditemukan.\n";
        return;
    }
    if (target->status != "PENDING") {
        cout << "[Gagal] Hanya tiket berstatus PENDING yang dapat diubah (Status saat ini: " 
             << target->status << ").\n";
        return;
    }

    cin.ignore();
    cout << "Deskripsi Masalah Baru: ";
    getline(cin, target->problemDescription);
    cout << "Kategori Baru: ";
    getline(cin, target->category);
    cout << "Prioritas Baru (1=Tinggi, 2=Sedang, 3=Rendah): ";
    cin >> target->priority;
    cout << "Estimasi Durasi Baru (menit): ";
    cin >> target->duration;

    cout << ">> Tiket #" << id << " berhasil diperbarui.\n";
}

// Menu 4: Menghapus tiket berstatus PENDING
void deletePendingTicket() {
    int id;
    cout << "Masukkan Ticket ID yang ingin dihapus: ";
    cin >> id;

    if (headList == nullptr) {
        cout << "[Error] Daftar tiket kosong.\n";
        return;
    }

    Ticket* curr = headList;
    Ticket* prev = nullptr;

    while (curr != nullptr && curr->id != id) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "[Error] Tiket tidak ditemukan.\n";
        return;
    }
    if (curr->status != "PENDING") {
        cout << "[Gagal] Hanya tiket berstatus PENDING yang dapat dihapus (Status saat ini: " 
             << curr->status << ").\n";
        return;
    }

    if (prev == nullptr) {
        headList = curr->next;
    } else {
        prev->next = curr->next;
    }

    delete curr;
    cout << ">> Tiket #" << id << " berhasil dihapus dari sistem.\n";
}

// Menu 5: Mencari tiket berdasarkan ID
void searchTicket() {
    int id;
    cout << "Masukkan Ticket ID yang dicari: ";
    cin >> id;

    Ticket* target = findTicketById(id);
    if (target == nullptr) {
        cout << "[Info] Tiket dengan ID #" << id << " tidak ditemukan.\n";
        return;
    }

    cout << "\n--- Detail Tiket #" << target->id << " ---\n"
         << "Pelapor   : " << target->reporterName << "\n"
         << "Masalah   : " << target->problemDescription << "\n"
         << "Kategori  : " << target->category << "\n"
         << "Prioritas : " << target->priority << "\n"
         << "Durasi    : " << target->duration << " menit\n"
         << "Status    : " << target->status << "\n";
}

// Menu 6: Memasukkan tiket ke antrean (Enqueue - FIFO)
void enqueueTicket() {
    int id;
    cout << "Masukkan Ticket ID untuk dimasukkan ke antrean: ";
    cin >> id;

    Ticket* target = findTicketById(id);
    if (target == nullptr) {
        cout << "[Error] Tiket tidak ditemukan.\n";
        return;
    }
    
    pushToQueue(target);
}

// Menu 7: Memproses tiket berikutnya hingga selesai (Dequeue)
void processNextInQueue() {
    if (frontQueue == nullptr) {
        cout << "[Info] Antrean pemrosesan kosong.\n";
        return;
    }

    QueueNode* temp = frontQueue;
    Ticket* processedTicket = temp->ticketRef;

    // Update status yang di Linked List
    processedTicket->status = "COMPLETED";

    // Masukin pointer tiket yang udah selesai
    pushStack(processedTicket);

    cout << ">> Memproses & Menyelesaikan Tiket #" << processedTicket->id
         << " (" << processedTicket->reporterName << " - "
         << processedTicket->problemDescription << ") [Estimasi: "
         << processedTicket->duration << " menit].\n";

    frontQueue = frontQueue->next;
    if (frontQueue == nullptr) {
        rearQueue = nullptr;
    }
    delete temp;
}

// Menu 8: Menampilkan antrean tiket
void displayQueue() {
    if (frontQueue == nullptr) {
        cout << "[Info] Antrean saat ini kosong.\n";
        return;
    }

    cout << "\n=== ANTREAN PEMROSESAN TIKET ===\n";
    QueueNode* curr = frontQueue;
    int urutan = 1;
    while (curr != nullptr) {
        Ticket* t = curr->ticketRef;
        cout << urutan++ << ". ID: #" << t->id
             << " | Pelapor: " << t->reporterName
             << " | Masalah: " << t->problemDescription
             << " | Durasi: " << t->duration << " mnt\n";
        curr = curr->next;
    }
    cout << "================================\n";
}

// Menu 9: Menampilkan riwayat penyelesaian
void displayCompletedHistory(){
    if (topStack == nullptr) {
        cout << "[Info] Belum ada tiket yang selesai.\n";
        return;
    }

    cout << "\n=== Riwayat Tiket Selesai (Terbaru ke Terlama) ===\n";
    StackNode* curr = topStack;
    while (curr != nullptr) {
        Ticket* t = curr->ticketRef;
        cout << "- Tiket #" << t->id << " | " << t->reporterName 
             << " | Status: " << t->status << "\n";
        curr = curr->next;
    }
}

// Menu 10: Membatalkan penyelesaian terakhir dan mengantrekan ulang
void undoAndRequeue(){
    if (topStack == nullptr) {
        cout << "[Info] Tidak ada tiket selesai yang bisa di-undo.\n";
        return;
    }

    Ticket* lastTicket = topStack->ticketRef;
    popStack();
    
    lastTicket->status = "PENDING";
    cout << "<< Undo berhasil! Mengembalikan Tiket #" << lastTicket->id << " ke antrean...\n";

    pushToQueue(lastTicket);
}

int main() {
    int pilihan;
    do {
        cout << "\n=== IT HELPDESK TICKETING SYSTEM ===\n"
             << "1. Tambah Tiket Baru\n"
             << "2. Tampilkan Seluruh Tiket\n"
             << "3. Ubah Tiket PENDING\n"
             << "4. Hapus Tiket PENDING\n"
             << "5. Cari Tiket berdasarkan ID\n"
             << "6. Masukkan Tiket ke Antrean\n"
             << "7. Proses Tiket Berikutnya\n"
             << "8. Tampilkan Antrean Tiket\n"
             << "9. Tampilkan Riwayat Tiket Selesai\n"
             << "10.Membatalkan Tiket Selesai Terakhir dan Mengantrekannya Ulang\n"
             << "0. Keluar\n"
             << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: addTicket(); break;
            case 2: displayAllTickets(); break;
            case 3: editPendingTicket(); break;
            case 4: deletePendingTicket(); break;
            case 5: searchTicket(); break;
            case 6: enqueueTicket(); break;
            case 7: processNextInQueue(); break;
            case 8: displayQueue(); break;
            case 9: displayCompletedHistory(); break;
            case 10:undoAndRequeue(); break;
            case 0: cout << "Program selesai.\n"; break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);

    return 0;
}