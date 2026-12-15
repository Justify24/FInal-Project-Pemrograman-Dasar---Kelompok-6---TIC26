#include <iostream>
#include <fstream>
using namespace std;

// STRUCT
struct Soal {
    string pertanyaan, pilihan[4];
    char kunci;
};

struct Peserta {
    string nama, nim;
    int nilai;
};

// ARRAY GLOBAL
Soal daftarSoal[10];
Peserta dataNilai[100];

int jumlahSoal = 10;
int jumlahPeserta = 0;

// MEMBACA FILE SOAL
void bacaSoal() {
    ifstream file("soal.txt");

    if (!file.is_open()) {
        cout << "File soal.txt tidak ditemukan!\n";
        jumlahSoal = 0;
        return;
    }

    for (int i = 0; i < jumlahSoal; i++) {
        getline(file, daftarSoal[i].pertanyaan);

        for (int j = 0; j < 4; j++)
            getline(file, daftarSoal[i].pilihan[j]);

        file >> daftarSoal[i].kunci;
        file.ignore();
    }

    file.close();
    cout << "Soal berhasil dimuat!\n";
}

// REKURSI
int hitungBenar(int jawaban[], int jumlah, int index) {
    if (index == jumlah) return 0;

    return jawaban[index] + hitungBenar(jawaban, jumlah, index + 1);
}

// MENU PESERTA
void mulaiKuis() {
    if (jumlahSoal == 0) {
        cout << "Soal belum tersedia!\n";
        return;
    }

    string nama, nim;
    char jawaban[10];
    int status[10];

    cout << "\nNama: ";
    cin >> nama;
    cout << "NIM : ";
    cin >> nim;

    for (int i = 0; i < jumlahSoal; i++) {
        cout << "\nSoal " << i + 1 << endl;
        cout << daftarSoal[i].pertanyaan << endl;

        for (int j = 0; j < 4; j++)
            cout << daftarSoal[i].pilihan[j] << endl;

        cout << "Jawaban (A/B/C/D): ";
        cin >> jawaban[i];

        if (jawaban[i] >= 'a' && jawaban[i] <= 'z')
            jawaban[i] -= 32;

        status[i] = (jawaban[i] == daftarSoal[i].kunci);
    }

    int benar = hitungBenar(status, jumlahSoal, 0);
    int salah = jumlahSoal - benar;
    int nilai = benar * 100 / jumlahSoal;

    cout << "\n===== HASIL KUIS =====\n";
    cout << "Nama          : " << nama << endl;
    cout << "NIM           : " << nim << endl;
    cout << "Jawaban Benar : " << benar << endl;
    cout << "Jawaban Salah : " << salah << endl;
    cout << "Nilai Akhir   : " << nilai << endl;

    cout << "Predikat      : ";
    if (nilai >= 85) cout << "A\n";
    else if (nilai >= 75) cout << "B\n";
    else if (nilai >= 65) cout << "C\n";
    else if (nilai >= 50) cout << "D\n";
    else cout << "E\n";

    if (jumlahPeserta < 100) {
        dataNilai[jumlahPeserta] = {nama, nim, nilai};
        jumlahPeserta++;
        cout << "Nilai berhasil disimpan!\n";
    } else {
        cout << "Penyimpanan penuh!\n";
    }
}

// TAMBAH DATA
void tambahData(Peserta *p, int &jumlah) {
    if (jumlah >= 100) {
        cout << "Data penuh!\n";
        return;
    }

    cout << "Nama : ";
    cin >> p[jumlah].nama;
    cout << "NIM  : ";
    cin >> p[jumlah].nim;
    cout << "Nilai: ";
    cin >> p[jumlah].nilai;

    if (p[jumlah].nilai < 0 || p[jumlah].nilai > 100) {
        cout << "Nilai tidak valid!\n";
        return;
    }

    jumlah++;
    cout << "Data berhasil ditambahkan!\n";
}

// LIHAT DATA
void lihatData(Peserta *p, int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada data!\n";
        return;
    }

    for (int i = 0; i < jumlah; i++) {
        cout << "\nData ke-" << i + 1 << endl;
        cout << "Nama  : " << p[i].nama << endl;
        cout << "NIM   : " << p[i].nim << endl;
        cout << "Nilai : " << p[i].nilai << endl;
    }
}

// UBAH DATA
void ubahData(Peserta *p, int jumlah) {
    string cariNIM;

    cout << "Masukkan NIM: ";
    cin >> cariNIM;

    for (int i = 0; i < jumlah; i++) {
        if (p[i].nim == cariNIM) {
            string nimBaru, namaBaru;
            int nilaiBaru;

            cout << "NIM baru   : ";
            cin >> nimBaru;
            cout << "Nama baru  : ";
            cin >> namaBaru;
            cout << "Nilai baru : ";
            cin >> nilaiBaru;

            if (nilaiBaru < 0 || nilaiBaru > 100) {
                cout << "Nilai tidak valid!\n";
                return;
            }

            p[i] = {namaBaru, nimBaru, nilaiBaru};
            cout << "Data berhasil diubah!\n";
            return;
        }
    }

    cout << "Data tidak ditemukan!\n";
}

// HAPUS DATA
void hapusData(Peserta *p, int &jumlah) {
    string cariNIM;

    cout << "Masukkan NIM: ";
    cin >> cariNIM;

    for (int i = 0; i < jumlah; i++) {
        if (p[i].nim == cariNIM) {
            for (int j = i; j < jumlah - 1; j++)
                p[j] = p[j + 1];

            jumlah--;
            cout << "Data berhasil dihapus!\n";
            return;
        }
    }

    cout << "Data tidak ditemukan!\n";
}

// MENU ADMIN
void menuAdmin() {
    int pilih;

    do {
        cout << "\n===== MENU ADMIN =====\n";
        cout << "1. Tambah Data Nilai\n";
        cout << "2. Lihat Data Nilai\n";
        cout << "3. Ubah Data Nilai\n";
        cout << "4. Hapus Data Nilai\n";
        cout << "5. Kembali\n";
        cout << "Pilih: ";
        cin >> pilih;

        switch (pilih) {
            case 1: tambahData(dataNilai, jumlahPeserta); break;
            case 2: lihatData(dataNilai, jumlahPeserta); break;
            case 3: ubahData(dataNilai, jumlahPeserta); break;
            case 4: hapusData(dataNilai, jumlahPeserta); break;
            case 5: cout << "Kembali ke menu utama.\n"; break;
            default: cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilih != 5);
}

// MAIN
int main() {
    int pilih;
    bacaSoal();

    do {
        cout << "\n===== SISTEM KUIS C++ =====\n";
        cout << "1. Menu Peserta\n";
        cout << "2. Menu Admin\n";
        cout << "3. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        switch (pilih) {
            case 1: mulaiKuis(); break;
            case 2: menuAdmin(); break;
            case 3: cout << "Terima kasih!\n"; break;
            default: cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilih != 3);

    return 0;
}