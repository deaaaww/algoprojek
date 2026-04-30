#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
using namespace std;

struct Barang
{
    char nama[1000];
    float harga;
    int stok;

    Barang *next;
};

Barang *head = nullptr;

Barang *createBarang(char nama[], float harga, int stok)
{
    Barang *newBarang = new Barang;
    strcpy(newBarang->nama, nama);
    newBarang->harga = harga;
    newBarang->stok = stok;
    newBarang->next = nullptr;
    return newBarang;
}

void menuUtama();
void transaksiPelanggan();
void kelolaData();

void sorting();
void tampilData();
void cariBarang();
void tambahData();
void hapusData();
void updateBarang();

void saveFile(char nama[], float harga, int stok)
{
    FILE *file = fopen("swalayan.txt", "a");
    if (file == NULL)
    {
        cout << "Gagal buka file!\n";
        return;
    }

    fprintf(file, "%s;%.2f;%d\n", nama, harga, stok);

    fclose(file);
}

void bacaFile()
{
    FILE *file = fopen("swalayan.txt", "r");
    if (file == NULL)
        return;

    char nama[1000];
    float harga;
    int stok;

    while (fscanf(file, "%[^;];%f;%d\n", nama, &harga, &stok) == 3)
    {
        Barang *baru = createBarang(nama, harga, stok);
        baru->next = head;
        head = baru;
    }

    fclose(file);
}

void rewriteFile()
{
    FILE *file = fopen("swalayan.txt", "w");
    if (file == NULL)
    {
        cout << "file kosong\n";
        return;
    }

    Barang *bantu = head;

    while (bantu != nullptr)
    {
        fprintf(file, "%s;%.2f;%d\n",
                bantu->nama,
                bantu->harga,
                bantu->stok);
        bantu = bantu->next;
    }

    fclose(file);
}

int main()
{
    bacaFile();
    menuUtama();
    return 0;
}
void menuUtama()
{
    int pilihan;
    do
    {
        cout << "\nSYWALAYAN A" << endl;
        cout << "1. Transaksi Pelanggan" << endl;
        cout << "2. Kelola Data Barang" << endl;
        cout << "3. Keluar" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;
        switch (pilihan)
        {
        case 1:
            transaksiPelanggan();
            break;
        case 2:
            kelolaData();
            break;
        case 3:
            cout << "Program telah keluar" << endl;
            break;
        default:
            cout << "Pilihan tidak valid, silahkan pilih ulang!" << endl;
        }
    } while (pilihan != 3);
}

void transaksiPelanggan()
{
    if (head == nullptr)
    {
        cout << "Data barang kosong!\n";
        return;
    }

    char nama[1000];
    int jumlah;

    cin.ignore();
    cout << "Masukkan nama barang: ";
    cin.getline(nama, 1000);

    Barang *current = head;

    while (current != nullptr && strcmp(current->nama, nama) != 0)
    {
        current = current->next;
    }

    if (current == nullptr)
    {
        cout << "Barang tidak ditemukan!\n";
        return;
    }

    cout << "Harga : " << current->harga << endl;
    cout << "Stok  : " << current->stok << endl;

    cout << "Jumlah beli: ";
    cin >> jumlah;

    if (jumlah > current->stok)
    {
        cout << "Stok tidak cukup!\n";
        return;
    }

    float total = jumlah * current->harga;
    current->stok = current->stok - jumlah;

    rewriteFile();

    cout << "\n=== STRUK ===\n";
    cout << "Nama   : " << current->nama << endl;
    cout << "Jumlah : " << jumlah << endl;
    cout << "Total  : " << total << endl;

    cout << "\nTransaksi berhasil!\n";
}

void kelolaData()
{
    int pilihan;
    do
    {
        cout << "\nKELOLA DATA BARANG" << endl;
        cout << "1. Tampilkan Data Barang" << endl;
        cout << "2. Cari Data Barang" << endl;
        cout << "3. Tambah Data Barang" << endl;
        cout << "4. Hapus Data Barang" << endl;
        cout << "5. Update Barang" << endl;
        cout << "6. Kembali ke Menu Utama" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;
        switch (pilihan)
        {
        case 1:
            tampilData();
            break;
        case 2:
            cariBarang();
            break;
        case 3:
            tambahData();
            break;
        case 4:
            hapusData();
            break;
        case 5:
            updateBarang();
            break;
        case 6:
            break;
        default:
            cout << "Pilihan tidak valid, silahakan pilih ulang!" << endl;
        }
    } while (pilihan != 6);
}

void tampilData()
{
    sorting();

    Barang *bantu = head;
    if (bantu == NULL)
    {
        cout << "Belum ada data barang\n";
        return;
    }

    cout << setfill('=') << setw(50) << "" << endl;

    cout << setfill(' ')
         << "|" << right << setw(30) << "DATA BARANG" << setw(19) << "|" << endl;

    cout << setfill('=') << setw(50) << "" << endl;

    cout << setfill(' ');
    cout << "|"
         << left << setw(20) << "Nama" << "|"
         << setw(13) << "Harga" << "|"
         << setw(13) << "Stok" << "|" << endl;

    cout << setfill('-') << setw(50) << "" << endl;
    cout << setfill(' ');

    while (bantu != NULL)
    {
        cout << "|"
             << left << setw(20) << bantu->nama << "|"
             << setw(13) << bantu->harga << "|"
             << setw(13) << bantu->stok << "|" << endl;

        bantu = bantu->next;
    }

    cout << setfill('=') << setw(50) << "" << endl;
}

void cariBarang()
{
    char keyword[1000];
    cin.ignore();
    cout << "Masukkan kata kunci: ";
    cin.getline(keyword, 1000);

    Barang *current = head;
    int ketemu = 0;

    cout << "\nHasil pencarian:\n";
    while (current != nullptr)
    {
        // strstr cek apakah keyword ada di dalam nama barang
        if (strstr(current->nama, keyword) != nullptr)
        {
            cout << "- " << current->nama
                 << " | Harga: " << current->harga
                 << " | Stok: " << current->stok << endl;
            ketemu++;
        }
        current = current->next;
    }

    if (ketemu == 0)
        cout << "Barang tidak ditemukan!\n";
    else
        cout << ketemu << " barang ditemukan.\n";
}     

void sorting()
{
    Barang *i, *j;

    for (i = head; i != NULL; i = i->next)
    {
        for (j = i->next; j != NULL; j = j->next)
        {
            if (strcmp(i->nama, j->nama) > 0)
            {

                char tempNama[1000];
                float tempHarga;
                int tempStok;

                strcpy(tempNama, i->nama);
                tempHarga = i->harga;
                tempStok = i->stok;

                strcpy(i->nama, j->nama);
                i->harga = j->harga;
                i->stok = j->stok;

                strcpy(j->nama, tempNama);
                j->harga = tempHarga;
                j->stok = tempStok;
            }
        }
    }
}

void tambahData()
{
    char nama[1000];
    float harga;
    int stok;
    int jumlah;

    cout << "Jumlah data yang ingin ditambahkan: ";
    cin >> jumlah;

    for (int i = 0; i < jumlah; i++)
    {
        cout << "\nData ke-" << i + 1 << endl;
        cin.ignore();

        cout << "Masukkan nama barang: ";
        cin.getline(nama, 1000);

        cout << "Masukkan harga barang: ";
        cin >> harga;

        cout << "Masukkan stok barang: ";
        cin >> stok;

        Barang *newBarang = createBarang(nama, harga, stok);
        newBarang->next = head;
        head = newBarang;

        saveFile(nama, harga, stok);
        cout << "Data barang berhasil ditambahkan!" << endl;
    }
}

void hapusData()
{
    if (head == nullptr)
        return;

    char namaToDelete[1000];

    cin.ignore();
    cout << "Masukkan nama barang yang ingin dihapus: ";
    cin.getline(namaToDelete, 100);

    if (strcmp(head->nama, namaToDelete) == 0)
    {
        Barang *toDeleteNode = head;
        head = head->next;

        delete toDeleteNode;
        cout << "Data berhasil dihapus!\n";
        return;
    }

    Barang *current = head;

    while (current->next != nullptr && strcmp(current->next->nama, namaToDelete) != 0)
    {
        current = current->next;
    }

    if (current->next == nullptr)
    {
        cout << "Barang tidak ditemukan\n";
        return;
    }

    Barang *toDeleteNode = current->next;
    current->next = toDeleteNode->next;

    delete toDeleteNode;

    rewriteFile();

    cout << "Data berhasil dihapus!\n";
}

void updateBarang()
{
    if (head == nullptr)
    {
        cout << "Data kosong!\n";
        return;
    }

    char nama[1000];

    cout << "Masukkan nama barang yang ingin diupdate: ";
    cin.ignore();
    cin.getline(nama, 1000);

    Barang *current = head;

    while (current != nullptr && strcmp(current->nama, nama) != 0)
    {
        current = current->next;
    }

    if (current == nullptr)
    {
        cout << "Barang tidak ditemukan!\n";
        return;
    }

    char namaBaru[1000];
    float hargaBaru;
    int stokBaru;

    cout << "Nama baru  : ";
    cin.getline(namaBaru, 1000);

    cout << "Harga baru : ";
    cin >> hargaBaru;

    cout << "Stok baru  : ";
    cin >> stokBaru;

    strcpy(current->nama, namaBaru);
    current->harga = hargaBaru;
    current->stok = stokBaru;

    rewriteFile();

    cout << "Data berhasil diupdate!\n";
}
