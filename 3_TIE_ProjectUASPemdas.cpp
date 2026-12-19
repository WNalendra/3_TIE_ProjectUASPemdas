#include <bits/stdc++.h>

using namespace std;

// ==========================================
// 1. STRUCT
// ==========================================

struct Buku {
    int id; 
    string judul;
    string penulis;
    string kategori;
    int stok;
    int totalDipinjam;
};  

struct Transaksi {
    int idTransaksi;
    int idBuku;
    string namaPeminjam;
    string nim;
    string tanggalPinjam;
    string tanggalKembali;
    int status; // 0 = Dipinjam, 1 = Dikembalikan
};

// ==========================================
// 2. ARRAY DAN VARIABEL GLOBAL
// ==========================================

Buku daftarBuku[100];
Transaksi daftarTransaksi[500];

int jumlahBuku = 0;
int jumlahTransaksi = 0;

string namaPengguna;
string nimPengguna;

// ==========================================
// 3. PROTOTYPE FUNGSI
// ==========================================

// Input
int inputAngka(string pesan);
string inputTeks(string pesan);

// File handling
void bacaBuku();
void simpanBuku();
void bacaTransaksi();
void simpanTransaksi();

// Menu
void menuUtama();
bool kembaliKeMenu();

// Katalog
void tampilkanKatalog();
void cariBuku();
void detailBuku();
int cariBukuRekursif(int id, int index);
int cariIndexBuku(int id);

// Transaksi
void pinjamBuku();
void kembalikanBuku();
void riwayatPeminjaman();
int cariIndexTransaksi(int id);

// Ranking
void rankingBuku();

// Pointer
void kurangiStok(Buku *buku);
void tambahStok(Buku *buku);

// Pendukung
void simpanSemuaData();
bool masihDipinjam(int idBuku);

// ==========================================
// 4. FUNGSI INPUT
// ==========================================

int inputAngka(string pesan) {
    int angka;

    while (true) {
        cout << pesan;

        if (cin >> angka) {
            cin.ignore(10000, '\n');
            return angka;
        }

        cout << "Input harus berupa angka!\n";

        cin.clear();
        cin.ignore(10000, '\n');
    }
}

string inputTeks(string pesan) {
    string teks;

    while (true) {
        cout << pesan;
        getline(cin, teks);

        if (teks.length() > 0 &&
            teks.find('|') == string::npos) {
            return teks;
        }

        cout << "Input tidak boleh kosong "
             << "atau mengandung karakter |!\n";
    }
}

// ==========================================
// 5. FUNGSI FILE HANDLING
// ==========================================

// Mengambil satu kolom dari file
string ambilField(string baris, int &posisi) {
    string hasil;

    string::size_type akhir =
        baris.find('|', posisi);

    if (akhir == string::npos) {
        hasil = baris.substr(posisi);
        posisi = baris.length();
    } else {
        hasil = baris.substr(
            posisi, akhir - posisi
        );

        posisi = akhir + 1;
    }

    return hasil;
}

// Mengubah string menjadi angka
int keAngka(string teks) {
    int hasil = 0;

    for (int i = 0; i < teks.length(); i++) {
        if (teks[i] >= '0' && teks[i] <= '9') {
            hasil = hasil * 10 + (teks[i] - '0');
        }
    }

    return hasil;
}

// Membaca data buku
void bacaBuku() {
    ifstream file("buku.txt");

    jumlahBuku = 0;

    string baris;

    while (getline(file, baris) &&
           jumlahBuku < 100) {

        int posisi = 0;

        daftarBuku[jumlahBuku].id =
            keAngka(ambilField(baris, posisi));

        daftarBuku[jumlahBuku].judul =
            ambilField(baris, posisi);

        daftarBuku[jumlahBuku].penulis =
            ambilField(baris, posisi);

        daftarBuku[jumlahBuku].kategori =
            ambilField(baris, posisi);

        daftarBuku[jumlahBuku].stok =
            keAngka(ambilField(baris, posisi));

        daftarBuku[jumlahBuku].totalDipinjam =
            keAngka(ambilField(baris, posisi));

        jumlahBuku++;
    }

    file.close();

    // Data contoh jika katalog masih kosong
    if (jumlahBuku == 0) {

        daftarBuku[0] = {
            101, "Bumi", "Tere Liye",
            "Novel", 5, 0
        };

        daftarBuku[1] = {
            102, "Laskar Pelangi", "Andrea Hirata",
            "Novel", 3, 0
        };

        daftarBuku[2] = {
            103, "Laut Bercerita", "Leila S. Chudori",
            "Novel", 2, 0
        };

        daftarBuku[3] = {
            104, "Hujan", "Tere Liye",
            "Novel", 4, 0
        };

        daftarBuku[4] = {
            105, "Negeri 5 Menara", "Ahmad Fuadi",
            "Novel", 3, 0
        };

        jumlahBuku = 5;

        simpanBuku();
    }
}

// Menyimpan data buku
void simpanBuku() {
    ofstream file("buku.txt");

    for (int i = 0; i < jumlahBuku; i++) {

        file << daftarBuku[i].id << "|"
             << daftarBuku[i].judul << "|"
             << daftarBuku[i].penulis << "|"
             << daftarBuku[i].kategori << "|"
             << daftarBuku[i].stok << "|"
             << daftarBuku[i].totalDipinjam
             << endl;
    }

    file.close();
}

// Membaca riwayat transaksi
void bacaTransaksi() {
    ifstream file("transaksi.txt");

    jumlahTransaksi = 0;

    string baris;

    while (getline(file, baris) &&
           jumlahTransaksi < 500) {

        int posisi = 0;

        daftarTransaksi[jumlahTransaksi].idTransaksi =
            keAngka(ambilField(baris, posisi));

        daftarTransaksi[jumlahTransaksi].idBuku =
            keAngka(ambilField(baris, posisi));

        daftarTransaksi[jumlahTransaksi].namaPeminjam =
            ambilField(baris, posisi);

        daftarTransaksi[jumlahTransaksi].nim =
            ambilField(baris, posisi);

        daftarTransaksi[jumlahTransaksi].tanggalPinjam =
            ambilField(baris, posisi);

        daftarTransaksi[jumlahTransaksi].tanggalKembali =
            ambilField(baris, posisi);

        daftarTransaksi[jumlahTransaksi].status =
            keAngka(ambilField(baris, posisi));

        jumlahTransaksi++;
    }

    file.close();
}

// Menyimpan riwayat transaksi
void simpanTransaksi() {
    ofstream file("transaksi.txt");

    for (int i = 0; i < jumlahTransaksi; i++) {

        file << daftarTransaksi[i].idTransaksi << "|"
             << daftarTransaksi[i].idBuku << "|"
             << daftarTransaksi[i].namaPeminjam << "|"
             << daftarTransaksi[i].nim << "|"
             << daftarTransaksi[i].tanggalPinjam << "|"
             << daftarTransaksi[i].tanggalKembali << "|"
             << daftarTransaksi[i].status
             << endl;
    }

    file.close();
}

// Menyimpan seluruh data
void simpanSemuaData() {
    simpanBuku();
    simpanTransaksi();
}

// ==========================================
// 6. FUNGSI PENCARIAN BUKU
// ==========================================

// Pencarian berdasarkan ID biasa
int cariIndexBuku(int id) {
    for (int i = 0; i < jumlahBuku; i++) {

        if (daftarBuku[i].id == id) {
            return i;
        }
    }

    return -1;
}

// Pencarian berdasarkan ID menggunakan rekursif
int cariBukuRekursif(int id, int index) {

    // Kondisi berhenti
    if (index >= jumlahBuku) {
        return -1;
    }

    // Jika ID ditemukan
    if (daftarBuku[index].id == id) {
        return index;
    }

    // Memanggil fungsi kembali
    return cariBukuRekursif(id, index + 1);
}

// ==========================================
// 7. MENU UTAMA
// ==========================================

bool kembaliKeMenu() {
    string pilihan;

    while (true) {
        cout << "\nKembali ke menu utama? (Y/N): ";
        getline(cin, pilihan);

        if (pilihan == "Y" || pilihan == "y") {
            return true;
        }
        else if (pilihan == "N" || pilihan == "n") {
            return false;
        }
        else {
            cout << "Pilihan tidak valid! Masukkan Y atau N.\n";
        }
    }
}

void menuUtama() {
    int pilihan;

    do {
        cout << "\n";
        cout << "================================================\n";
        cout << "                   LIBRACODE\n";
        cout << "             BOOK BORROWING SYSTEM\n";
        cout << "================================================\n";

        cout << "  Selamat datang, " << namaPengguna << "!\n";
        cout << "  NIM: " << nimPengguna << endl;

        cout << "------------------------------------------------\n";
        cout << "  1. Lihat Katalog Buku\n";
        cout << "  2. Cari Buku\n";
        cout << "  3. Detail Buku\n";
        cout << "  4. Pinjam Buku\n";
        cout << "  5. Kembalikan Buku\n";
        cout << "  6. Riwayat Peminjaman\n";
        cout << "  7. Ranking Buku Terpopuler\n";
        cout << "  8. Keluar\n";
        cout << "================================================\n";

        pilihan = inputAngka("Masukkan pilihan [1-8]: ");

        switch (pilihan) {

            case 1:
                tampilkanKatalog();
                break;

            case 2:
                cariBuku();
                break;

            case 3:
                detailBuku();
                break;

            case 4:
                pinjamBuku();
                break;

            case 5:
                kembalikanBuku();
                break;

            case 6:
                riwayatPeminjaman();
                break;

            case 7:
                rankingBuku();
                break;

            case 8:
                simpanSemuaData();
                cout << "\nData berhasil disimpan.\n";
                cout << "Terima kasih telah menggunakan LIBRACODE!\n";
                return;

            default:
                cout << "Pilihan tidak tersedia!\n";
                break;
        }

        // Konfirmasi hanya muncul setelah fitur 1 sampai 7 dijalankan.
        if (pilihan >= 1 && pilihan <= 7) {
            if (!kembaliKeMenu()) {
                simpanSemuaData();
                cout << "\nData berhasil disimpan.\n";
                cout << "Terima kasih telah menggunakan LIBRACODE!\n";
                return;
            }
        }

    } while (true);
}

// ==========================================
// 8. KATALOG BUKU
// ==========================================

void tampilkanKatalog() {

    cout << "\n";
    cout << "============================================================\n";
    cout << "                     KATALOG BUKU\n";
    cout << "============================================================\n";

    if (jumlahBuku == 0) {
        cout << "Belum ada buku tersedia.\n";
        return;
    }

    for (int i = 0; i < jumlahBuku; i++) {

        cout << "\nID       : " << daftarBuku[i].id;
        cout << "\nJudul    : " << daftarBuku[i].judul;
        cout << "\nPenulis  : " << daftarBuku[i].penulis;
        cout << "\nKategori : " << daftarBuku[i].kategori;
        cout << "\nStok     : " << daftarBuku[i].stok;

        if (daftarBuku[i].stok > 0) {
            cout << "\nStatus   : Tersedia";
        } else {
            cout << "\nStatus   : Sedang Habis";
        }

        cout << "\n------------------------------------------------\n";
    }

    cout << "\nTotal Judul Buku: " << jumlahBuku << endl;
}

// ==========================================
// 9. PENCARIAN BUKU
// ==========================================

void cariBuku() {
    int pilihan;

    cout << "\n";
    cout << "========================================\n";
    cout << "               CARI BUKU\n";
    cout << "========================================\n";
    cout << "1. Cari berdasarkan ID (Rekursif)\n";
    cout << "2. Cari berdasarkan Judul\n";
    cout << "========================================\n";

    pilihan = inputAngka("Pilih metode pencarian: ");

    int index = -1;

    if (pilihan == 1) {

        int id = inputAngka("Masukkan ID Buku: ");

        index = cariBukuRekursif(id, 0);

    } else if (pilihan == 2) {

        string judul = inputTeks("Masukkan Judul Buku: ");

        for (int i = 0; i < jumlahBuku; i++) {

            if (daftarBuku[i].judul.find(judul) !=
                string::npos) {

                index = i;
                break;
            }
        }

    } else {
        cout << "Pilihan tidak tersedia!\n";
        return;
    }

    if (index == -1) {
        cout << "\nBuku tidak ditemukan!\n";
        return;
    }

    cout << "\nBuku ditemukan!\n";

    cout << "ID       : " << daftarBuku[index].id << endl;
    cout << "Judul    : " << daftarBuku[index].judul << endl;
    cout << "Penulis  : " << daftarBuku[index].penulis << endl;
    cout << "Kategori : " << daftarBuku[index].kategori << endl;
    cout << "Stok     : " << daftarBuku[index].stok << endl;
}

// ==========================================
// 10. DETAIL BUKU
// ==========================================

void detailBuku() {

    cout << "\n--- DETAIL BUKU ---\n";

    int id = inputAngka("Masukkan ID Buku: ");

    int index = cariBukuRekursif(id, 0);

    if (index == -1) {
        cout << "Buku tidak ditemukan!\n";
        return;
    }

    cout << "\n========================================\n";
    cout << "              DETAIL BUKU\n";
    cout << "========================================\n";

    cout << "ID              : " << daftarBuku[index].id << endl;
    cout << "Judul           : " << daftarBuku[index].judul << endl;
    cout << "Penulis         : " << daftarBuku[index].penulis << endl;
    cout << "Kategori        : " << daftarBuku[index].kategori << endl;
    cout << "Stok Tersedia   : " << daftarBuku[index].stok << endl;
    cout << "Total Dipinjam  : " << daftarBuku[index].totalDipinjam << endl;

    if (daftarBuku[index].stok > 0) {
        cout << "Status          : Tersedia\n";
    } else {
        cout << "Status          : Tidak Tersedia\n";
    }

    cout << "========================================\n";
}

// ==========================================
// 11. FUNGSI POINTER
// ==========================================

void kurangiStok(Buku *buku) {

    if (buku->stok > 0) {
        buku->stok--;
    }
}

void tambahStok(Buku *buku) {
    buku->stok++;
}

// ==========================================
// 12. PEMINJAMAN BUKU
// ==========================================

void pinjamBuku() {

    cout << "\n";
    cout << "========================================\n";
    cout << "              PINJAM BUKU\n";
    cout << "========================================\n";

    if (jumlahTransaksi >= 500) {
        cout << "Kapasitas transaksi sudah penuh!\n";
        return;
    }

    int id = inputAngka("Masukkan ID Buku: ");

    int index = cariBukuRekursif(id, 0);

    if (index == -1) {
        cout << "Buku tidak ditemukan!\n";
        return;
    }

    if (daftarBuku[index].stok <= 0) {
        cout << "Maaf, stok buku sedang habis!\n";
        return;
    }

    cout << "\nBuku ditemukan!\n";

    cout << "Judul Buku    : "
         << daftarBuku[index].judul << endl;

    cout << "Penulis       : "
         << daftarBuku[index].penulis << endl;

    cout << "Stok Tersedia : "
         << daftarBuku[index].stok << endl;

    string konfirmasi = inputTeks(
        "Konfirmasi peminjaman (Y/N): "
    );

    if (konfirmasi != "Y" && konfirmasi != "y") {
        cout << "Peminjaman dibatalkan.\n";
        return;
    }

    // Membuat ID transaksi otomatis
    int idTransaksi = 1;

    for (int i = 0; i < jumlahTransaksi; i++) {

        if (daftarTransaksi[i].idTransaksi >= idTransaksi) {
            idTransaksi =
                daftarTransaksi[i].idTransaksi + 1;
        }
    }

    // Menyimpan data transaksi
    daftarTransaksi[jumlahTransaksi].idTransaksi =
        idTransaksi;

    daftarTransaksi[jumlahTransaksi].idBuku =
        id;

    daftarTransaksi[jumlahTransaksi].namaPeminjam =
        namaPengguna;

    daftarTransaksi[jumlahTransaksi].nim =
        nimPengguna;

    daftarTransaksi[jumlahTransaksi].tanggalPinjam =
        inputTeks("Tanggal Pinjam (DD-MM-YYYY): ");

    daftarTransaksi[jumlahTransaksi].tanggalKembali = "-";

    daftarTransaksi[jumlahTransaksi].status = 0;

    jumlahTransaksi++;

    // Menggunakan pointer untuk mengurangi stok
    kurangiStok(&daftarBuku[index]);

    // Menambah jumlah peminjaman
    daftarBuku[index].totalDipinjam++;

    simpanSemuaData();

    cout << "\n========================================\n";
    cout << "       PEMINJAMAN BERHASIL!\n";
    cout << "========================================\n";

    cout << "ID Transaksi : " << idTransaksi << endl;
    cout << "Nama         : " << namaPengguna << endl;
    cout << "Buku         : " << daftarBuku[index].judul << endl;
    cout << "Status       : Sedang Dipinjam\n";

    cout << "========================================\n";
}

// ==========================================
// 13. PENCARIAN TRANSAKSI
// ==========================================

int cariIndexTransaksi(int id) {

    for (int i = 0; i < jumlahTransaksi; i++) {

        if (daftarTransaksi[i].idTransaksi == id &&
            daftarTransaksi[i].nim == nimPengguna &&
            daftarTransaksi[i].status == 0) {

            return i;
        }
    }

    return -1;
}

// ==========================================
// 14. PENGEMBALIAN BUKU
// ==========================================

void kembalikanBuku() {

    cout << "\n";
    cout << "========================================\n";
    cout << "           PENGEMBALIAN BUKU\n";
    cout << "========================================\n";

    bool ada = false;

    cout << "\nDaftar buku yang masih dipinjam:\n";

    for (int i = 0; i < jumlahTransaksi; i++) {

        if (daftarTransaksi[i].nim == nimPengguna &&
            daftarTransaksi[i].status == 0) {

            int indexBuku =
                cariIndexBuku(daftarTransaksi[i].idBuku);

            cout << "\nID Transaksi : "
                 << daftarTransaksi[i].idTransaksi;

            if (indexBuku != -1) {
                cout << "\nJudul Buku   : "
                     << daftarBuku[indexBuku].judul;
            }

            cout << "\nTanggal Pinjam: "
                 << daftarTransaksi[i].tanggalPinjam;

            cout << "\n------------------------------\n";

            ada = true;
        }
    }

    if (!ada) {
        cout << "Tidak ada buku yang sedang dipinjam.\n";
        return;
    }

    int id = inputAngka("\nMasukkan ID Transaksi: ");

    int index = cariIndexTransaksi(id);

    if (index == -1) {
        cout << "Transaksi tidak ditemukan atau bukan milik Anda!\n";
        return;
    }

    int indexBuku =
        cariIndexBuku(daftarTransaksi[index].idBuku);

    if (indexBuku == -1) {
        cout << "Data buku tidak ditemukan!\n";
        return;
    }

    daftarTransaksi[index].tanggalKembali =
        inputTeks("Tanggal Kembali (DD-MM-YYYY): ");

    daftarTransaksi[index].status = 1;

    // Menggunakan pointer untuk menambah stok
    tambahStok(&daftarBuku[indexBuku]);

    simpanSemuaData();

    cout << "\nPengembalian berhasil!\n";
    cout << "Buku: " << daftarBuku[indexBuku].judul << endl;
    cout << "Terima kasih telah mengembalikan buku!\n";
}

// ==========================================
// 15. RIWAYAT PEMINJAMAN
// ==========================================

void riwayatPeminjaman() {

    cout << "\n";
    cout << "==================================================\n";
    cout << "             RIWAYAT PEMINJAMAN\n";
    cout << "==================================================\n";

    cout << "Nama : " << namaPengguna << endl;
    cout << "NIM  : " << nimPengguna << endl;

    cout << "--------------------------------------------------\n";

    bool ada = false;

    for (int i = 0; i < jumlahTransaksi; i++) {

        // Hanya menampilkan transaksi milik pengguna
        if (daftarTransaksi[i].nim == nimPengguna) {

            int indexBuku =
                cariIndexBuku(daftarTransaksi[i].idBuku);

            cout << "\nID Transaksi : "
                 << daftarTransaksi[i].idTransaksi;

            cout << "\nJudul Buku   : ";

            if (indexBuku != -1) {
                cout << daftarBuku[indexBuku].judul;
            } else {
                cout << "Data buku tidak tersedia";
            }

            cout << "\nTanggal Pinjam : "
                 << daftarTransaksi[i].tanggalPinjam;

            cout << "\nTanggal Kembali: "
                 << daftarTransaksi[i].tanggalKembali;

            cout << "\nStatus         : ";

            if (daftarTransaksi[i].status == 0) {
                cout << "Sedang Dipinjam";
            } else {
                cout << "Sudah Dikembalikan";
            }

            cout << "\n----------------------------------------\n";

            ada = true;
        }
    }

    if (!ada) {
        cout << "Anda belum memiliki riwayat peminjaman.\n";
    }
}

// ==========================================
// 16. RANKING BUKU TERPOPULER
// ==========================================

void rankingBuku() {

    cout << "\n";
    cout << "==================================================\n";
    cout << "              RANKING BUKU TERPOPULER\n";
    cout << "==================================================\n";

    if (jumlahBuku == 0) {
        cout << "Belum ada data buku.\n";
        return;
    }

    // Membuat array salinan
    Buku ranking[100];

    for (int i = 0; i < jumlahBuku; i++) {
        ranking[i] = daftarBuku[i];
    }

    // Bubble Sort manual
    for (int i = 0; i < jumlahBuku - 1; i++) {

        for (int j = 0; j < jumlahBuku - i - 1; j++) {

            if (ranking[j].totalDipinjam <
                ranking[j + 1].totalDipinjam) {

                Buku sementara = ranking[j];

                ranking[j] = ranking[j + 1];

                ranking[j + 1] = sementara;
            }
        }
    }

    cout << "\n";

    cout << "RANK | ID | JUDUL BUKU | TOTAL DIPINJAM\n";

    cout << "--------------------------------------------------\n";

    for (int i = 0; i < jumlahBuku; i++) {

        cout << i + 1 << ". "
             << ranking[i].id << " | "
             << ranking[i].judul << " | "
             << ranking[i].totalDipinjam
             << " kali\n";
    }

    cout << "--------------------------------------------------\n";

    cout << "Buku Terpopuler: "
         << ranking[0].judul << endl;
}

// ==========================================
// 17. MAIN PROGRAM
// ==========================================

int main() {

    // Membaca data dari file
    bacaBuku();
    bacaTransaksi();

    cout << "\n";
    cout << "========================================\n";
    cout << "          SELAMAT DATANG\n";
    cout << "               LIBRACODE\n";
    cout << "========================================\n";

    // Identitas pengguna
    namaPengguna = inputTeks("Masukkan Nama: ");
    nimPengguna = inputTeks("Masukkan NIM: ");

    cout << "\nHalo, " << namaPengguna << "!\n";
    cout << "Data perpustakaan berhasil dimuat.\n";

    // Menjalankan menu
    menuUtama();

    return 0;
}
