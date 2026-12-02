#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct Pasien {
    int id;
    string nama;
    int usia;
    int tingkatDarurat;
    string keluhan;
};

string labelDarurat(int level) { 
    if (level == 3) return "Kritis";
    if (level == 2) return "Sedang";
    return "Ringan";
}

bool inputInteger(string pesan, int &nilai) {
    while (true) {
        cout << pesan;
        if (cin >> nilai) {
            cin.ignore(10000, '\n');
            return true;
        }

        if (cin.eof()) {
            return false;
        }

        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Input harus berupa angka. Coba lagi." << endl;
    }
}

bool muatData(string namaFile, Pasien antrean[], int &jumlah, int &nextId, int maks) {
    ifstream file(namaFile);
    if (!file.is_open()) {
        return false;
    }

    jumlah = 0;
    int maxId = 1000;
    string baris;

    while (jumlah < maks && getline(file, baris)) {
        size_t p1 = baris.find('|');
        size_t p2 = baris.find('|', p1 == string::npos ? p1 : p1 + 1);
        size_t p3 = baris.find('|', p2 == string::npos ? p2 : p2 + 1);
        size_t p4 = baris.find('|', p3 == string::npos ? p3 : p3 + 1);

        if (p1 == string::npos || p2 == string::npos ||
            p3 == string::npos || p4 == string::npos) {
            cout << "Baris data tidak valid, dilewati." << endl;
            continue;
        }

        string teksId = baris.substr(0, p1);
        string nama = baris.substr(p1 + 1, p2 - p1 - 1);
        string teksUsia = baris.substr(p2 + 1, p3 - p2 - 1);
        string teksDarurat = baris.substr(p3 + 1, p4 - p3 - 1);
        string keluhan = baris.substr(p4 + 1);

        try {
            size_t posisi;
            int id = stoi(teksId, &posisi);
            if (posisi != teksId.length()) throw 1;
            int usia = stoi(teksUsia, &posisi);
            if (posisi != teksUsia.length()) throw 1;
            int darurat = stoi(teksDarurat, &posisi);
            if (posisi != teksDarurat.length()) throw 1;

            if (id < 0 || usia <= 0 || darurat < 1 || darurat > 3) throw 1;

            antrean[jumlah].id = id;
            antrean[jumlah].nama = nama;
            antrean[jumlah].usia = usia;
            antrean[jumlah].tingkatDarurat = darurat;
            antrean[jumlah].keluhan = keluhan;

            if (id > maxId) maxId = id;
            jumlah++;
        } catch (...) {
            cout << "Baris data tidak valid, dilewati: " << baris << endl;
        }
    }

    file.close();
    nextId = maxId + 1;

    ifstream fileId("id_terakhir.txt");
    int idTersimpan;
    if (fileId >> idTersimpan && idTersimpan >= maxId) {
        nextId = idTersimpan + 1;
    } else {
        ofstream fileIdBaru("id_terakhir.txt");
        if (fileIdBaru.is_open()) fileIdBaru << maxId << endl;
    }
    fileId.close();

    return true;
}

bool simpanIdTerakhir(int id) {
    ofstream file("id_terakhir.txt");
    if (!file.is_open()) return false;
    file << id << endl;
    file.close();
    return true;
}

bool simpanKeFile(string namaFile, Pasien p) {
    ofstream file(namaFile, ios::app);
    if (!file.is_open()) {
        cout << "Gagal menyimpan ke file!" << endl;
        return false;
    }

    file << p.id << "|" << p.nama << "|" << p.usia << "|"
         << p.tingkatDarurat << "|" << p.keluhan << endl;
    bool berhasil = file.good();
    file.close();
    return berhasil;
}

bool perbaruiFile(string namaFile, Pasien antrean[], int jumlah) {
    Pasien salinan[1500];

    for (int i = 0; i < jumlah; i++) {
        salinan[i] = antrean[i];
    }

    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = i + 1; j < jumlah; j++) {
            if (salinan[i].id > salinan[j].id) {
                Pasien temp = salinan[i];
                salinan[i] = salinan[j];
                salinan[j] = temp;
            }
        }
    }

    ofstream file(namaFile);
    if (!file.is_open()) {
        cout << "Gagal memperbarui file!" << endl;
        return false;
    }

    for (int i = 0; i < jumlah; i++) {
        file << salinan[i].id << "|"
             << salinan[i].nama << "|"
             << salinan[i].usia << "|"
             << salinan[i].tingkatDarurat << "|"
             << salinan[i].keluhan << endl;
    }

    bool berhasil = file.good();
    file.close();
    return berhasil;
}

void tampilkanAntrean(Pasien antrean[], int jumlah) {
    if (jumlah == 0) {
        cout << "Antrean masih kosong." << endl;
        return;
    }

    int kritis = 0, sedang = 0, ringan = 0;
    for (int i = 0; i < jumlah; i++) {
        if (antrean[i].tingkatDarurat == 3) kritis++;
        else if (antrean[i].tingkatDarurat == 2) sedang++;
        else ringan++;
    }

    cout << "Total Pasien: " << jumlah << " (Kritis: " << kritis << ", Sedang: " << sedang << ", Ringan: " << ringan << ")" << endl;
    cout << "-----------------------------------------------------------------------" << endl;
    cout << "No\tID\tNama\t\t\tUsia\tStatus\tKeluhan" << endl;
    cout << "-----------------------------------------------------------------------" << endl;

    int batas = jumlah;
    if (batas > 15) batas = 15;

    for (int i = 0; i < batas; i++) {
        cout << i + 1 << "\t"
             << antrean[i].id << "\t"
             << antrean[i].nama << "\t\t"
             << antrean[i].usia << " th\t"
             << labelDarurat(antrean[i].tingkatDarurat) << "\t"
             << antrean[i].keluhan << endl;
    }
    cout << "-----------------------------------------------------------------------" << endl;
    if (jumlah > 15) {
        cout << "(Menampilkan 15 antrean teratas dari " << jumlah << " data)" << endl;
    }
}

bool cekPrioritas(Pasien a, Pasien b) {
    if (a.tingkatDarurat != b.tingkatDarurat) {
        return a.tingkatDarurat > b.tingkatDarurat;
    }
    if (a.id != b.id) {
        return a.id < b.id;
    }
    return a.usia > b.usia;
}

int partition(Pasien antrean[], int low, int high) {
    Pasien pivot = antrean[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (cekPrioritas(antrean[j], pivot)) {
            i++;
            Pasien temp = antrean[i];
            antrean[i] = antrean[j];
            antrean[j] = temp;
        }
    }

    Pasien temp = antrean[i + 1];
    antrean[i + 1] = antrean[high];
    antrean[high] = temp;

    return i + 1;
}

void quickSort(Pasien antrean[], int low, int high) {
    if (low < high) {
        int pi = partition(antrean, low, high);
        quickSort(antrean, low, pi - 1);
        quickSort(antrean, pi + 1, high);
    }
}

void cariById(Pasien antrean[], int jumlah, int targetId) {
    bool ketemu = false;
    for (int i = 0; i < jumlah; i++) {
        if (antrean[i].id == targetId) {
            cout << "\nData ditemukan di urutan ke-" << i + 1 << ":" << endl;
            cout << "ID      : " << antrean[i].id << endl;
            cout << "Nama    : " << antrean[i].nama << endl;
            cout << "Usia    : " << antrean[i].usia << endl;
            cout << "Status  : " << labelDarurat(antrean[i].tingkatDarurat) << endl;
            cout << "Keluhan : " << antrean[i].keluhan << endl;
            ketemu = true;
            break;
        }
    }
    if (!ketemu) {
        cout << "ID " << targetId << " tidak ditemukan." << endl;
    }
}

void cariByNama(Pasien antrean[], int jumlah, string dicari) {
    int totalKetemu = 0;
    cout << "\nHasil pencarian '" << dicari << "':" << endl;
    for (int i = 0; i < jumlah; i++) {
        if (antrean[i].nama.find(dicari) != string::npos) {
            cout << "- Urutan ke-" << i + 1 << " | ID: " << antrean[i].id
                 << " | " << antrean[i].nama << " (" << antrean[i].usia << " th)"
                 << " | " << labelDarurat(antrean[i].tingkatDarurat)
                 << " | Keluhan: " << antrean[i].keluhan << endl;
            totalKetemu++;
        }
    }
    if (totalKetemu == 0) {
        cout << "Nama tidak ditemukan." << endl;
    }
}

void tambahPasien(string namaFile, Pasien antrean[], int &jumlah, int &nextId, int maks) {
    if (jumlah >= maks) {
        cout << "Antrean sudah penuh!" << endl;
        return;
    }

    Pasien baru;
    baru.id = nextId;

    cout << "\n--- Input Pasien Baru ---" << endl;
    cout << "ID Pasien: " << baru.id << endl;

    cout << "Nama Lengkap: ";
    getline(cin, baru.nama);

    do {
        if (!inputInteger("Usia: ", baru.usia)) return;
        if (baru.usia <= 0) cout << "Usia harus lebih dari 0." << endl;
    } while (baru.usia <= 0);

    do {
        if (!inputInteger("Tingkat Darurat (3=Kritis, 2=Sedang, 1=Ringan): ", baru.tingkatDarurat)) return;
        if (baru.tingkatDarurat < 1 || baru.tingkatDarurat > 3) {
            cout << "Tingkat darurat harus 1, 2, atau 3." << endl;
        }
    } while (baru.tingkatDarurat < 1 || baru.tingkatDarurat > 3);

    cout << "Keluhan: ";
    getline(cin, baru.keluhan);

    if (!simpanIdTerakhir(baru.id)) {
        cout << "Gagal menyimpan nomor ID. Pasien tidak ditambahkan." << endl;
        return;
    }

    if (!simpanKeFile(namaFile, baru)) {
        cout << "Pasien tidak berhasil disimpan." << endl;
        return;
    }

    antrean[jumlah] = baru;
    jumlah++;
    nextId++;

    quickSort(antrean, 0, jumlah - 1);
    cout << "Pasien berhasil ditambahkan dan diurutkan!" << endl;
}

void panggilPasien(string namaFile, Pasien antrean[], int &jumlah) {
    if (jumlah == 0) {
        cout << "Tidak ada pasien di antrean." << endl;
        return;
    }

    cout << "\n>>> MEMANGGIL PASIEN <<<" << endl;
    cout << "ID      : " << antrean[0].id << endl;
    cout << "Nama    : " << antrean[0].nama << endl;
    cout << "Usia    : " << antrean[0].usia << " tahun" << endl;
    cout << "Status  : " << labelDarurat(antrean[0].tingkatDarurat) << endl;
    cout << "Keluhan : " << antrean[0].keluhan << endl;

    Pasien salinan[1500];
    for (int i = 1; i < jumlah; i++) {
        salinan[i - 1] = antrean[i];
    }

    if (!perbaruiFile(namaFile, salinan, jumlah - 1)) {
        cout << "Data antrean tidak diubah karena file gagal diperbarui." << endl;
        return;
    }

    for (int i = 0; i < jumlah - 1; i++) {
        antrean[i] = salinan[i];
    }
    jumlah--;

    cout << "Sisa antrean sekarang: " << jumlah << endl;
}

int main() {
    string namaFile = "data_pasien.txt";
    int maks = 1500;
    Pasien antrean[1500];
    int jumlahPasien = 0;
    int nextId = 1001;

    if (!muatData(namaFile, antrean, jumlahPasien, nextId, maks)) {
        cout << "File data_pasien.txt belum ada, mulai dari antrean kosong." << endl;
    }

    int pilihan;
    string ulang;
    do {
        if (jumlahPasien > 0) {
            quickSort(antrean, 0, jumlahPasien - 1);
        }

        cout << "\n=== PROGRAM ANTREAN RUMAH SAKIT ===" << endl;
        tampilkanAntrean(antrean, jumlahPasien);

        cout << "\nMenu:" << endl;
        cout << "1. Tambah Pasien" << endl;
        cout << "2. Panggil Pasien" << endl;
        cout << "3. Cari ID Pasien" << endl;
        cout << "4. Cari Nama Pasien" << endl;

        if (!inputInteger("Pilih (1-4): ", pilihan)) {
            cout << "\nInput berakhir. Program dihentikan." << endl;
            return 0;
        }

        if (pilihan == 1) {
            tambahPasien(namaFile, antrean, jumlahPasien, nextId, maks);
        } else if (pilihan == 2) {
            panggilPasien(namaFile, antrean, jumlahPasien);
        } else if (pilihan == 3) {
            int cariId;
            if (!inputInteger("Masukkan ID: ", cariId)) return 0;
            cariById(antrean, jumlahPasien, cariId);
        } else if (pilihan == 4) {
            string nama;
            cout << "Masukkan Nama: ";
            getline(cin, nama);
            cariByNama(antrean, jumlahPasien, nama);
        } else {
            cout << "Pilihan tidak ada." << endl;
        }

        while (true) {
            cout << "\nLanjut? (y/n): ";
            if (!(cin >> ulang)) {
                cout << "\nInput berakhir. Program dihentikan." << endl;
                return 0;
            }
            cin.ignore(10000, '\n');

            if (ulang == "y" || ulang == "Y" || ulang == "n" || ulang == "N") {
                break;
            }
            cout << "Input salah, ketik y atau n." << endl;
        }

    } while (ulang == "y" || ulang == "Y");

    cout << "Program selesai." << endl;
    return 0;
}
