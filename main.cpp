#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>
using namespace std;

const int UKURAN = 10;

struct Buku {
    int kode;
    string isbn;
    string judul;
    string penulis;
    string penerbit;
    int tahun;
    string kategori;
    int stok;
};

struct Node {
    Buku data;
    Node* next;
};

Node* hashTable[UKURAN];

// Mengubah kode buku menjadi indeks Hash Table.
int hashFunction(int kode) {
    return kode % UKURAN;
}

// Mencari node berdasarkan kode buku.
Node* cariNode(int kode) {
    int indeks = hashFunction(kode);
    Node* bantu = hashTable[indeks];

    while (bantu != nullptr) {
        if (bantu->data.kode == kode) {
            return bantu;
        }
        bantu = bantu->next;
    }
    return nullptr;
}

// Menambahkan buku ke Hash Table dengan Separate Chaining.
bool tambahBuku(Buku buku) {
    if (cariNode(buku.kode) != nullptr) {
        return false; // Kode buku tidak boleh sama.
    }

    int indeks = hashFunction(buku.kode);
    Node* baru = new Node;
    baru->data = buku;
    baru->next = hashTable[indeks];
    hashTable[indeks] = baru;

    return true;
}

// Membaca data dari file data.txt.
void bacaFile() {
    ifstream file("data.txt");
    if (!file.is_open()) {
        cout << "File data.txt belum ditemukan. File baru akan dibuat saat penyimpanan.\n";
        return;
    }

    string baris;
    int jumlah = 0;

    while (getline(file, baris)) {
        if (baris.empty()) continue;

        stringstream ss(baris);
        Buku buku;
        string tahun, stok;

        string kode;
        getline(ss, kode, ';');
        getline(ss, buku.isbn, ';');
        getline(ss, buku.judul, ';');
        getline(ss, buku.penulis, ';');
        getline(ss, buku.penerbit, ';');
        getline(ss, tahun, ';');
        getline(ss, buku.kategori, ';');
        getline(ss, stok, ';');

        try {
            buku.kode = stoi(kode);
            buku.tahun = stoi(tahun);
            buku.stok = stoi(stok);

            if (tambahBuku(buku)) {
                jumlah++;
            }
        } catch (...) {
            cout << "Ada baris data yang formatnya tidak valid dan dilewati.\n";
        }
    }

    file.close();
    cout << jumlah << " data buku berhasil dimuat.\n";
}

// Menyimpan seluruh isi Hash Table ke data.txt.
void simpanFile() {
    ofstream file("data.txt");

    if (!file.is_open()) {
        cout << "Gagal membuka data.txt untuk menyimpan data.\n";
        return;
    }

    for (int i = 0; i < UKURAN; i++) {
        Node* bantu = hashTable[i];

        while (bantu != nullptr) {
            Buku b = bantu->data;
            file << b.kode << ';'
                 << b.isbn << ';'
                 << b.judul << ';'
                 << b.penulis << ';'
                 << b.penerbit << ';'
                 << b.tahun << ';'
                 << b.kategori << ';'
                 << b.stok << '\n';

            bantu = bantu->next;
        }
    }

    file.close();
}

// Menampilkan satu data buku.
void tampilkanSatuBuku(const Buku& b) {
    cout << "Kode      : " << b.kode << '\n';
    cout << "ISBN      : " << b.isbn << '\n';
    cout << "Judul     : " << b.judul << '\n';
    cout << "Penulis   : " << b.penulis << '\n';
    cout << "Penerbit  : " << b.penerbit << '\n';
    cout << "Tahun     : " << b.tahun << '\n';
    cout << "Kategori  : " << b.kategori << '\n';
    cout << "Stok      : " << b.stok << '\n';
    cout << "----------------------------------------\n";
}

// Menampilkan seluruh buku.
void tampilkanSemua() {
    int jumlah = 0;

    cout << "\n========== DAFTAR SELURUH BUKU ==========\n";
    for (int i = 0; i < UKURAN; i++) {
        Node* bantu = hashTable[i];

        while (bantu != nullptr) {
            tampilkanSatuBuku(bantu->data);
            jumlah++;
            bantu = bantu->next;
        }
    }

    if (jumlah == 0) cout << "Belum ada data buku.\n";
    cout << "Jumlah buku: " << jumlah << '\n';
}

// Menambahkan buku melalui input pengguna.
void menuTambah() {
    Buku b;

    cout << "\n========== TAMBAH BUKU ==========\n";
    cout << "Kode buku (angka): ";
    cin >> b.kode;
    cin.ignore(10000, '\n');

    if (b.kode <= 0) {
        cout << "Kode buku harus lebih dari 0.\n";
        return;
    }

    if (cariNode(b.kode) != nullptr) {
        cout << "Kode buku sudah digunakan.\n";
        return;
    }

    cout << "ISBN      : ";
    getline(cin, b.isbn);
    cout << "Judul     : ";
    getline(cin, b.judul);
    cout << "Penulis   : ";
    getline(cin, b.penulis);
    cout << "Penerbit  : ";
    getline(cin, b.penerbit);
    cout << "Tahun     : ";
    cin >> b.tahun;
    cin.ignore(10000, '\n');
    cout << "Kategori  : ";
    getline(cin, b.kategori);
    cout << "Stok      : ";
    cin >> b.stok;
    cin.ignore(10000, '\n');

    if (b.tahun <= 0 || b.stok < 0) {
        cout << "Tahun harus positif dan stok tidak boleh negatif.\n";
        return;
    }

    if (tambahBuku(b)) {
        simpanFile();
        cout << "Buku berhasil ditambahkan.\n";
    }
}

// Mencari buku menggunakan Hash Table.
void menuCari() {
    int kode;
    cout << "\nMasukkan kode buku yang dicari: ";
    cin >> kode;
    cin.ignore(10000, '\n');

    Node* hasil = cariNode(kode);

    if (hasil != nullptr) {
        cout << "\nBuku ditemukan:\n";
        tampilkanSatuBuku(hasil->data);
    } else {
        cout << "Buku dengan kode " << kode << " tidak ditemukan.\n";
    }
}

// Mengubah data buku berdasarkan kode.
void menuUbah() {
    int kode;
    cout << "\nMasukkan kode buku yang akan diubah: ";
    cin >> kode;
    cin.ignore(10000, '\n');

    Node* hasil = cariNode(kode);

    if (hasil == nullptr) {
        cout << "Buku tidak ditemukan.\n";
        return;
    }

    cout << "\nData buku saat ini:\n";
    tampilkanSatuBuku(hasil->data);

    Buku bukuBaru = hasil->data;
    cout << "Masukkan data baru.\n";
    cout << "ISBN baru     : ";
    getline(cin, bukuBaru.isbn);
    cout << "Judul baru    : ";
    getline(cin, bukuBaru.judul);
    cout << "Penulis baru  : ";
    getline(cin, bukuBaru.penulis);
    cout << "Penerbit baru : ";
    getline(cin, bukuBaru.penerbit);
    cout << "Tahun baru    : ";
    cin >> bukuBaru.tahun;
    cin.ignore(10000, '\n');
    cout << "Kategori baru : ";
    getline(cin, bukuBaru.kategori);
    cout << "Stok baru     : ";
    cin >> bukuBaru.stok;
    cin.ignore(10000, '\n');

    if (bukuBaru.tahun <= 0 || bukuBaru.stok < 0) {
        cout << "Tahun atau stok tidak valid. Perubahan dibatalkan.\n";
        return;
    }

    hasil->data = bukuBaru;
    simpanFile();
    cout << "Data buku berhasil diubah.\n";
}

// Menghapus buku dari Linked List pada bucket Hash Table.
void menuHapus() {
    int kode;
    cout << "\nMasukkan kode buku yang akan dihapus: ";
    cin >> kode;
    cin.ignore(10000, '\n');

    int indeks = hashFunction(kode);
    Node* bantu = hashTable[indeks];
    Node* sebelumnya = nullptr;

    while (bantu != nullptr && bantu->data.kode != kode) {
        sebelumnya = bantu;
        bantu = bantu->next;
    }

    if (bantu == nullptr) {
        cout << "Buku tidak ditemukan.\n";
        return;
    }

    if (sebelumnya == nullptr) {
        hashTable[indeks] = bantu->next;
    } else {
        sebelumnya->next = bantu->next;
    }

    delete bantu;
    simpanFile();
    cout << "Buku berhasil dihapus.\n";
}

// Mengubah seluruh data Hash Table menjadi vector untuk proses sorting.
void ambilSemuaData(vector<Buku>& daftar) {
    daftar.clear();

    for (int i = 0; i < UKURAN; i++) {
        Node* bantu = hashTable[i];

        while (bantu != nullptr) {
            daftar.push_back(bantu->data);
            bantu = bantu->next;
        }
    }
}

// Membandingkan dua buku berdasarkan pilihan pengurutan.
bool sebelum(const Buku& a, const Buku& b, int pilihan) {
    if (pilihan == 1) return a.judul < b.judul; // Judul A-Z
    if (pilihan == 2) return a.judul > b.judul; // Judul Z-A
    if (pilihan == 3) return a.tahun < b.tahun; // Tahun terlama
    return a.tahun > b.tahun;                   // Tahun terbaru
}

// Menggabungkan dua bagian vector yang sudah terurut.
void gabung(vector<Buku>& data, int kiri, int tengah, int kanan, int pilihan) {
    vector<Buku> sementara;
    int i = kiri;
    int j = tengah + 1;

    while (i <= tengah && j <= kanan) {
        if (sebelum(data[i], data[j], pilihan)) {
            sementara.push_back(data[i]);
            i++;
        } else {
            sementara.push_back(data[j]);
            j++;
        }
    }

    while (i <= tengah) {
        sementara.push_back(data[i]);
        i++;
    }

    while (j <= kanan) {
        sementara.push_back(data[j]);
        j++;
    }

    for (int k = 0; k < (int)sementara.size(); k++) {
        data[kiri + k] = sementara[k];
    }
}

// Algoritma Merge Sort.
void mergeSort(vector<Buku>& data, int kiri, int kanan, int pilihan) {
    if (kiri < kanan) {
        int tengah = kiri + (kanan - kiri) / 2;
        mergeSort(data, kiri, tengah, pilihan);
        mergeSort(data, tengah + 1, kanan, pilihan);
        gabung(data, kiri, tengah, kanan, pilihan);
    }
}

// Menampilkan hasil pengurutan.
void menuUrutkan() {
    vector<Buku> daftar;
    ambilSemuaData(daftar);

    if (daftar.empty()) {
        cout << "Belum ada data buku untuk diurutkan.\n";
        return;
    }

    int pilihan;
    cout << "\n========== PENGURUTAN MERGE SORT ==========\n";
    cout << "1. Judul A-Z\n";
    cout << "2. Judul Z-A\n";
    cout << "3. Tahun terlama\n";
    cout << "4. Tahun terbaru\n";
    cout << "Pilih: ";
    cin >> pilihan;
    cin.ignore(10000, '\n');

    if (pilihan < 1 || pilihan > 4) {
        cout << "Pilihan tidak valid.\n";
        return;
    }

    mergeSort(daftar, 0, (int)daftar.size() - 1, pilihan);

    cout << "\n========== HASIL PENGURUTAN ==========\n";
    for (int i = 0; i < (int)daftar.size(); i++) {
        tampilkanSatuBuku(daftar[i]);
    }
}

// Menampilkan buku berdasarkan kategori.
void menuFilterKategori() {
    string kategori;
    int jumlah = 0;

    cout << "\nMasukkan kategori yang dicari: ";
    getline(cin, kategori);

    cout << "\nBuku dalam kategori " << kategori << ":\n";
    for (int i = 0; i < UKURAN; i++) {
        Node* bantu = hashTable[i];

        while (bantu != nullptr) {
            if (bantu->data.kategori == kategori) {
                tampilkanSatuBuku(bantu->data);
                jumlah++;
            }
            bantu = bantu->next;
        }
    }

    if (jumlah == 0) cout << "Tidak ada buku dalam kategori tersebut.\n";
}

// Menampilkan informasi stok setiap buku.
void menuStok() {
    int total = 0;
    cout << "\n========== INFORMASI STOK BUKU ==========\n";

    for (int i = 0; i < UKURAN; i++) {
        Node* bantu = hashTable[i];

        while (bantu != nullptr) {
            cout << bantu->data.kode << " | "
                 << bantu->data.judul << " | Stok: "
                 << bantu->data.stok << '\n';
            total += bantu->data.stok;
            bantu = bantu->next;
        }
    }

    cout << "Total seluruh stok: " << total << " buku\n";
}

int main() {
    for (int i = 0; i < UKURAN; i++) {
        hashTable[i] = nullptr;
    }

    cout << "============================================\n";
    cout << "       APLIKASI KATALOG PERPUSTAKAAN\n";
    cout << "============================================\n";

    bacaFile();

    int pilihan;
    do {
        cout << "\n=============== MENU UTAMA ===============\n";
        cout << "1. Tampilkan semua buku\n";
        cout << "2. Tambah buku\n";
        cout << "3. Cari buku (Hash Table)\n";
        cout << "4. Ubah data buku\n";
        cout << "5. Hapus buku\n";
        cout << "6. Urutkan buku (Merge Sort)\n";
        cout << "7. Filter kategori buku\n";
        cout << "8. Informasi stok buku\n";
        cout << "9. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore(10000, '\n');

        switch (pilihan) {
            case 1:
                tampilkanSemua();
                break;
            case 2:
                menuTambah();
                break;
            case 3:
                menuCari();
                break;
            case 4:
                menuUbah();
                break;
            case 5:
                menuHapus();
                break;
            case 6:
                menuUrutkan();
                break;
            case 7:
                menuFilterKategori();
                break;
            case 8:
                menuStok();
                break;
            case 9:
                simpanFile();
                cout << "Data tersimpan. Program selesai.\n";
                break;
            default:
                cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 9);

    // Membebaskan seluruh node sebelum program berakhir.
    for (int i = 0; i < UKURAN; i++) {
        Node* bantu = hashTable[i];
        while (bantu != nullptr) {
            Node* hapus = bantu;
            bantu = bantu->next;
            delete hapus;
        }
        hashTable[i] = nullptr;
    }

    return 0;
}
