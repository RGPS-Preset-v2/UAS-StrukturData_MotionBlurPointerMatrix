#include <iostream>
#include <string>
#include <iomanip>
#include <climits>
#include <cctype>

using namespace std;

// ============================================================================
// FASE 1: STRUKTUR DATA DASAR & DATASET 20 PAKET (VERSI A - FASTTRACK LOGISTICS)
// ============================================================================
struct Paket {
    int id;
    string namaBarang;
    string kategori;
    int biayaDasar;
};

const int JUMLAH_PAKET = 20;
const int HASH_SIZE = 10;
const int JUMLAH_KOTA = 10;
const int TARIF_PER_KM = 4000;

void inisialisasiDataPaket(Paket daftar[]) {
    daftar[0]  = {101, "Laptop Kerja 14 Inch",        "Elektronik", 45000};
    daftar[1]  = {102, "Monitor LED 24 Inch",         "Elektronik", 65000};
    daftar[2]  = {103, "Keyboard Mechanical",         "Elektronik", 25000};
    daftar[3]  = {104, "Powerbank 20.000 mAh",        "Elektronik", 20000};
    daftar[4]  = {105, "Printer Inkjet",              "Elektronik", 75000};
    daftar[5]  = {106, "Berkas Kontrak Kerja",        "Dokumen",    15000};
    daftar[6]  = {107, "Ijazah & Transkrip",          "Dokumen",    18000};
    daftar[7]  = {108, "Sertifikat Tanah",            "Dokumen",    22000};
    daftar[8]  = {109, "Buku Katalog Produk",         "Dokumen",    12000};
    daftar[9]  = {110, "Dokumen Pajak Tahunan",       "Dokumen",    16000};
    daftar[10] = {111, "Jaket Denim Tebal",           "Pakaian",    28000};
    daftar[11] = {112, "Sepatu Lari Olahraga",        "Pakaian",    32000};
    daftar[12] = {113, "Kemeja Batik Lengan Panjang", "Pakaian",    18000};
    daftar[13] = {114, "Tas Ransel Gunung",           "Pakaian",    40000};
    daftar[14] = {115, "Kaos Polos (1 Lusin)",        "Pakaian",    35000};
    daftar[15] = {116, "Kopi Biji Gayo 1 Kg",         "Makanan",    24000};
    daftar[16] = {117, "Kue Kering Lebaran",          "Makanan",    30000};
    daftar[17] = {118, "Madu Hutan Murni",            "Makanan",    26000};
    daftar[18] = {119, "Keripik Pisang Cokelat",      "Makanan",    14000};
    daftar[19] = {120, "Rendang Kemasan Vakum",       "Makanan",    28000};
}

void tampilkanTabelPaket(const Paket daftar[], int jumlah) {
    if (jumlah == 0) {
        cout << "\n[INFO] Tidak ada data paket untuk ditampilkan.\n";
        return;
    }
    cout << "\n=========================================================================\n";
    cout << left  << setw(6)  << "ID"
         << left  << setw(30) << "Nama Barang"
         << left  << setw(15) << "Kategori"
         << right << setw(18) << "Biaya Dasar (Rp)" << "\n";
    cout << "=========================================================================\n";
    for (int i = 0; i < jumlah; i++) {
        cout << left  << setw(6)  << daftar[i].id
             << left  << setw(30) << daftar[i].namaBarang
             << left  << setw(15) << daftar[i].kategori
             << right << setw(18) << daftar[i].biayaDasar << "\n";
    }
    cout << "=========================================================================\n";
}

string keHurufKecil(string teks) {
    for (size_t i = 0; i < teks.length(); i++) {
        teks[i] = static_cast<char>(tolower(static_cast<unsigned char>(teks[i])));
    }
    return teks;
}

// ============================================================================
// FASE 2: SORTING (MERGE SORT), HASH TABLE (POINTER CHAINING), & SEARCHING
// ============================================================================

// --- 2A. MERGE SORT (FITUR 1) ---
// Mode: 1 = Kategori (A-Z), 2 = Biaya Termurah -> Termahal, 3 = Biaya Termahal -> Termurah
bool bandingkanPaket(const Paket& a, const Paket& b, int mode) {
    if (mode == 1) {
        if (a.kategori == b.kategori) return a.biayaDasar < b.biayaDasar;
        return a.kategori < b.kategori;
    } else if (mode == 2) {
        return a.biayaDasar < b.biayaDasar;
    } else {
        return a.biayaDasar > b.biayaDasar;
    }
}

void mergePaket(Paket arr[], int left, int mid, int right, int mode) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Paket* L = new Paket[n1];
    Paket* R = new Paket[n2];

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (bandingkanPaket(L[i], R[j], mode)) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}

void mergeSortPaket(Paket arr[], int left, int right, int mode) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortPaket(arr, left, mid, mode);
        mergeSortPaket(arr, mid + 1, right, mode);
        mergePaket(arr, left, mid, right, mode);
    }
}

// --- 2B. HASH TABLE PAKET DENGAN POINTER SEPARATE CHAINING (FITUR 2) ---
struct NodePaket {
    Paket data;
    NodePaket* next;
};

class HashTablePaket {
private:
    NodePaket* table[HASH_SIZE];

    int hashFunction(int id) const {
        return id % HASH_SIZE;
    }

public:
    HashTablePaket() {
        for (int i = 0; i < HASH_SIZE; i++) {
            table[i] = nullptr;
        }
    }

    void insert(const Paket& p) {
        int index = hashFunction(p.id);
        NodePaket* nodeBaru = new NodePaket{p, nullptr};

        if (table[index] == nullptr) {
            table[index] = nodeBaru;
        } else {
            NodePaket* temp = table[index];
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = nodeBaru;
        }
    }

    Paket* searchById(int id, int& bucketIndex) const {
        bucketIndex = hashFunction(id);
        NodePaket* temp = table[bucketIndex];
        while (temp != nullptr) {
            if (temp->data.id == id) {
                return &(temp->data);
            }
            temp = temp->next;
        }
        return nullptr;
    }
};

// --- 2C. LINEAR SEARCH & BINARY SEARCH (FITUR 3) ---
void linearSearchNama(const Paket daftar[], int jumlah, const string& kataKunci) {
    string kunciLower = keHurufKecil(kataKunci);
    Paket hasil[JUMLAH_PAKET];
    int ketemu = 0;

    for (int i = 0; i < jumlah; i++) {
        string namaLower = keHurufKecil(daftar[i].namaBarang);
        string katLower  = keHurufKecil(daftar[i].kategori);
        if (namaLower.find(kunciLower) != string::npos || katLower.find(kunciLower) != string::npos) {
            hasil[ketemu++] = daftar[i];
        }
    }

    cout << "\n[LINEAR SEARCH] Ditemukan " << ketemu << " paket untuk kata kunci \"" << kataKunci << "\":\n";
    tampilkanTabelPaket(hasil, ketemu);
}

void binarySearchRentangBiaya(const Paket master[], int jumlah, int minBiaya, int maxBiaya) {
    // Salin dan urutkan ascending berdasarkan biayaDasar sebagai syarat wajib Binary Search
    Paket terurut[JUMLAH_PAKET];
    for (int i = 0; i < jumlah; i++) terurut[i] = master[i];
    mergeSortPaket(terurut, 0, jumlah - 1, 2);

    // Cari batas indeks pertama yang >= minBiaya dengan Binary Search
    int low = 0, high = jumlah - 1, indeksAwal = jumlah;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (terurut[mid].biayaDasar >= minBiaya) {
            indeksAwal = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    Paket hasil[JUMLAH_PAKET];
    int ketemu = 0;
    for (int i = indeksAwal; i < jumlah && terurut[i].biayaDasar <= maxBiaya; i++) {
        hasil[ketemu++] = terurut[i];
    }

    cout << "\n[BINARY SEARCH] Ditemukan " << ketemu << " paket pada rentang Rp "
         << minBiaya << " - Rp " << maxBiaya << ":\n";
    tampilkanTabelPaket(hasil, ketemu);
}

// ============================================================================
// FASE 4 (DEKLARASI AWAL): GRAF JARINGAN CABANG UNTUK KALKULASI ONGKIR TRANSAKSI
// ============================================================================
class JaringanCabang {
private:
    int adjMatrix[JUMLAH_KOTA][JUMLAH_KOTA];
    string namaKota[JUMLAH_KOTA] = {
        "Titik 0 (Gudang Pusat)",
        "Titik 1 (Cabang Utara)",
        "Titik 2 (Cabang Barat)",
        "Titik 3 (Cabang Selatan)",
        "Titik 4 (Hub Timur Laut)",
        "Titik 5 (Hub Tengah)",
        "Titik 6 (Hub Tenggara)",
        "Titik 7 (Depot Pesisir)",
        "Titik 8 (Depot Industri)",
        "Titik 9 (Terminal Akhir)"
    };

    void dfsHelper(int u, bool visited[]) const {
        visited[u] = true;
        cout << u << " ";
        for (int v = 0; v < JUMLAH_KOTA; v++) {
            if (adjMatrix[u][v] > 0 && !visited[v]) {
                dfsHelper(v, visited);
            }
        }
    }

public:
    JaringanCabang() {
        for (int i = 0; i < JUMLAH_KOTA; i++) {
            for (int j = 0; j < JUMLAH_KOTA; j++) {
                adjMatrix[i][j] = 0;
            }
        }
        // Inisialisasi 16 jalur (undirected weighted graph) sesuai peta Versi A
        tambahJalur(0, 1, 4);
        tambahJalur(0, 2, 6);
        tambahJalur(0, 3, 5);
        tambahJalur(1, 4, 7);
        tambahJalur(1, 5, 3);
        tambahJalur(2, 3, 2);
        tambahJalur(2, 6, 8);
        tambahJalur(3, 5, 6);
        tambahJalur(3, 6, 4);
        tambahJalur(4, 7, 5);
        tambahJalur(4, 8, 9);
        tambahJalur(5, 7, 4);
        tambahJalur(5, 9, 10);
        tambahJalur(6, 9, 3);
        tambahJalur(7, 8, 2);
        tambahJalur(8, 9, 6);
    }

    void tambahJalur(int u, int v, int jarak) {
        adjMatrix[u][v] = jarak;
        adjMatrix[v][u] = jarak;
    }

    string getNamaKota(int titik) const {
        if (titik >= 0 && titik < JUMLAH_KOTA) return namaKota[titik];
        return "Tidak Diketahui";
    }

    // --- FITUR 5: TRAVERSAL GRAF (BFS & DFS) ---
    void simulasiTraversal() const {
        cout << "\n=== SIMULASI PENELUSURAN JARINGAN CABANG DARI TITIK 0 ===\n";

        // 1. BFS menggunakan Queue Array Manual
        bool visitedBFS[JUMLAH_KOTA] = {false};
        int queue[JUMLAH_KOTA];
        int front = 0, rear = 0;

        visitedBFS[0] = true;
        queue[rear++] = 0;

        cout << "Urutan BFS (Jangkauan Terdekat): ";
        while (front < rear) {
            int curr = queue[front++];
            cout << curr << " ";
            for (int v = 0; v < JUMLAH_KOTA; v++) {
                if (adjMatrix[curr][v] > 0 && !visitedBFS[v]) {
                    visitedBFS[v] = true;
                    queue[rear++] = v;
                }
            }
        }
        cout << "\n";

        // 2. DFS menggunakan Rekursi
        bool visitedDFS[JUMLAH_KOTA] = {false};
        cout << "Urutan DFS (Jalur Mendalam)    : ";
        dfsHelper(0, visitedDFS);
        cout << "\n";
    }

    // --- FITUR 6: SHORTEST PATH (ALGORITMA DIJKSTRA) ---
    int hitungRuteTerpendek(int tujuan, bool tampilkanDetail) const {
        if (tujuan < 0 || tujuan >= JUMLAH_KOTA) return -1;

        int dist[JUMLAH_KOTA];
        bool visited[JUMLAH_KOTA];
        int parent[JUMLAH_KOTA];

        for (int i = 0; i < JUMLAH_KOTA; i++) {
            dist[i] = INT_MAX;
            visited[i] = false;
            parent[i] = -1;
        }
        dist[0] = 0;

        for (int count = 0; count < JUMLAH_KOTA - 1; count++) {
            int minDist = INT_MAX, u = -1;
            for (int i = 0; i < JUMLAH_KOTA; i++) {
                if (!visited[i] && dist[i] < minDist) {
                    minDist = dist[i];
                    u = i;
                }
            }
            if (u == -1) break;
            visited[u] = true;

            for (int v = 0; v < JUMLAH_KOTA; v++) {
                if (!visited[v] && adjMatrix[u][v] > 0 && dist[u] != INT_MAX &&
                    dist[u] + adjMatrix[u][v] < dist[v]) {
                    dist[v] = dist[u] + adjMatrix[u][v];
                    parent[v] = u;
                }
            }
        }

        if (tampilkanDetail) {
            int jalur[JUMLAH_KOTA], panjang = 0;
            for (int curr = tujuan; curr != -1; curr = parent[curr]) {
                jalur[panjang++] = curr;
            }

            cout << "\n=== HASIL PERHITUNGAN RUTE TERPENDEK (DIJKSTRA) ===\n";
            cout << "Asal          : " << namaKota[0] << "\n";
            cout << "Tujuan        : " << namaKota[tujuan] << "\n";
            cout << "Rute Optimal  : ";
            for (int i = panjang - 1; i >= 0; i--) {
                cout << jalur[i] << (i > 0 ? " -> " : "");
            }
            cout << "\nTotal Jarak   : " << dist[tujuan] << " km\n";
            cout << "Ongkos Kirim  : Rp " << (dist[tujuan] * TARIF_PER_KM)
                 << " (Tarif Rp 4.000/km)\n";
        }
        return dist[tujuan];
    }

    // --- FITUR 7: MINIMUM SPANNING TREE (ALGORITMA PRIM) ---
    void hitungMST() const {
        int parent[JUMLAH_KOTA];
        int key[JUMLAH_KOTA];
        bool inMST[JUMLAH_KOTA];

        for (int i = 0; i < JUMLAH_KOTA; i++) {
            key[i] = INT_MAX;
            inMST[i] = false;
            parent[i] = -1;
        }
        key[0] = 0;

        for (int count = 0; count < JUMLAH_KOTA - 1; count++) {
            int minKey = INT_MAX, u = -1;
            for (int v = 0; v < JUMLAH_KOTA; v++) {
                if (!inMST[v] && key[v] < minKey) {
                    minKey = key[v];
                    u = v;
                }
            }
            inMST[u] = true;

            for (int v = 0; v < JUMLAH_KOTA; v++) {
                if (adjMatrix[u][v] > 0 && !inMST[v] && adjMatrix[u][v] < key[v]) {
                    parent[v] = u;
                    key[v] = adjMatrix[u][v];
                }
            }
        }

        int totalJarak = 0;
        cout << "\n=== PERENCANAAN JALUR DISTRIBUSI UTAMA (PRIM'S MST) ===\n";
        cout << "Koneksi Antar Cabang Minimum (Titik 0 - 9):\n";
        for (int i = 1; i < JUMLAH_KOTA; i++) {
            cout << "  Jalur " << parent[i] << " <---> " << i
                 << "  | Jarak: " << adjMatrix[i][parent[i]] << " km\n";
            totalJarak += adjMatrix[i][parent[i]];
        }
        cout << "---------------------------------------------------------\n";
        cout << "Total Jarak Minimum Jaringan : " << totalJarak << " km\n";
        cout << "Estimasi Biaya Operasional   : Rp " << (totalJarak * TARIF_PER_KM) << "\n";
    }
};

// ============================================================================
// FASE 3: MANAJEMEN MUATAN KURIR (ARRAY) & RIWAYAT TRANSAKSI (HASH TABLE)
// ============================================================================
struct Transaksi {
    string idTransaksi;
    string namaKurir;
    int kotaTujuan;
    int jumlahPaket;
    int totalBiayaPaket;
    int ongkosKirim;
    int totalKeseluruhan;
    Paket daftarPaket[50];
};

struct NodeTransaksi {
    Transaksi data;
    NodeTransaksi* next;
};

class HashTableTransaksi {
private:
    NodeTransaksi* table[HASH_SIZE];

    int hashString(const string& key) const {
        int hash = 0;
        for (size_t i = 0; i < key.length(); i++) {
            hash = (hash * 31 + key[i]) % HASH_SIZE;
        }
        return (hash < 0) ? -hash : hash;
    }

public:
    HashTableTransaksi() {
        for (int i = 0; i < HASH_SIZE; i++) table[i] = nullptr;
    }

    void simpanTransaksi(const Transaksi& trx) {
        int index = hashString(trx.idTransaksi);
        NodeTransaksi* baru = new NodeTransaksi{trx, nullptr};
        if (table[index] == nullptr) {
            table[index] = baru;
        } else {
            NodeTransaksi* temp = table[index];
            while (temp->next != nullptr) temp = temp->next;
            temp->next = baru;
        }
    }

    Transaksi* cariTransaksi(const string& idTrx) const {
        int index = hashString(idTrx);
        NodeTransaksi* temp = table[index];
        while (temp != nullptr) {
            if (temp->data.idTransaksi == idTrx) {
                return &(temp->data);
            }
            temp = temp->next;
        }
        return nullptr;
    }
};

void menuManajemenPengiriman(const HashTablePaket& hashPaket,
                             HashTableTransaksi& hashTrx,
                             const JaringanCabang& jaringan) {
    static Paket manifest[50];
    static int jumlahManifest = 0;
    static int nomorUrutTrx = 101;

    int subPilihan;
    do {
        cout << "\n--- MANAJEMEN MUATAN KURIR (ARRAY) & RIWAYAT (HASH) ---\n";
        cout << "1. Tambah Paket ke Muatan Kurir (Manifest)\n";
        cout << "2. Hapus Paket dari Muatan Kurir\n";
        cout << "3. Lihat Muatan Kurir Saat Ini\n";
        cout << "4. Proses Pengiriman (Checkout -> Simpan ke Hash Riwayat)\n";
        cout << "5. Cari Riwayat Pengiriman berdasarkan ID Transaksi\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih aksi [0-5]: ";
        cin >> subPilihan;

        if (subPilihan == 1) {
            int id;
            cout << "Masukkan ID Paket yang akan dimuat (101-120): ";
            cin >> id;
            int bucket;
            Paket* p = hashPaket.searchById(id, bucket);
            if (p != nullptr) {
                if (jumlahManifest < 50) {
                    manifest[jumlahManifest++] = *p;
                    cout << "[SUKSES] Paket \"" << p->namaBarang << "\" ditambahkan ke manifest.\n";
                } else {
                    cout << "[PENUH] Kapasitas muatan kurir sudah maksimal!\n";
                }
            } else {
                cout << "[GAGAL] ID Paket " << id << " tidak ditemukan.\n";
            }
        } else if (subPilihan == 2) {
            if (jumlahManifest == 0) {
                cout << "[INFO] Muatan kurir masih kosong.\n";
                continue;
            }
            int idHapus;
            cout << "Masukkan ID Paket yang ingin dihapus dari manifest: ";
            cin >> idHapus;
            int pos = -1;
            for (int i = 0; i < jumlahManifest; i++) {
                if (manifest[i].id == idHapus) {
                    pos = i;
                    break;
                }
            }
            if (pos != -1) {
                string namaTerhapus = manifest[pos].namaBarang;
                for (int i = pos; i < jumlahManifest - 1; i++) {
                    manifest[i] = manifest[i + 1];
                }
                jumlahManifest--;
                cout << "[SUKSES] Paket \"" << namaTerhapus << "\" dihapus dari manifest.\n";
            } else {
                cout << "[GAGAL] Paket dengan ID " << idHapus << " tidak ada di manifest.\n";
            }
        } else if (subPilihan == 3) {
            cout << "\n=== DAFTAR MUATAN KURIR SAAT INI (" << jumlahManifest << " Paket) ===";
            tampilkanTabelPaket(manifest, jumlahManifest);
        } else if (subPilihan == 4) {
            if (jumlahManifest == 0) {
                cout << "[PERINGATAN] Manifest kosong! Tambahkan minimal 1 paket dulu.\n";
                continue;
            }
            cin.ignore();
            Transaksi trxBaru;
            trxBaru.idTransaksi = "TRX" + to_string(nomorUrutTrx++);
            cout << "Masukkan Nama Kurir       : ";
            getline(cin, trxBaru.namaKurir);
            cout << "Masukkan Kota Tujuan [1-9]: ";
            cin >> trxBaru.kotaTujuan;

            if (trxBaru.kotaTujuan < 1 || trxBaru.kotaTujuan >= JUMLAH_KOTA) {
                cout << "[GAGAL] Kota tujuan harus antara 1 sampai 9.\n";
                nomorUrutTrx--;
                continue;
            }

            int totalPaket = 0;
            for (int i = 0; i < jumlahManifest; i++) {
                trxBaru.daftarPaket[i] = manifest[i];
                totalPaket += manifest[i].biayaDasar;
            }
            int jarak = jaringan.hitungRuteTerpendek(trxBaru.kotaTujuan, false);
            trxBaru.jumlahPaket = jumlahManifest;
            trxBaru.totalBiayaPaket = totalPaket;
            trxBaru.ongkosKirim = jarak * TARIF_PER_KM;
            trxBaru.totalKeseluruhan = totalPaket + trxBaru.ongkosKirim;

            hashTrx.simpanTransaksi(trxBaru);
            jumlahManifest = 0; // Kosongkan manifest setelah berangkat

            cout << "\n[PENGIRIMAN DIPROSES] Transaksi berhasil dicatat ke Hash Table!\n";
            cout << "ID Transaksi      : " << trxBaru.idTransaksi << " (Simpan ID ini untuk pelacakan!)\n";
            cout << "Kurir & Tujuan    : " << trxBaru.namaKurir << " -> " << jaringan.getNamaKota(trxBaru.kotaTujuan) << "\n";
            cout << "Total Biaya Paket : Rp " << trxBaru.totalBiayaPaket << "\n";
            cout << "Ongkos Kirim Rute : Rp " << trxBaru.ongkosKirim << " (" << jarak << " km)\n";
            cout << "TOTAL TAGIHAN     : Rp " << trxBaru.totalKeseluruhan << "\n";
        } else if (subPilihan == 5) {
            string cariId;
            cout << "Masukkan ID Transaksi (contoh: TRX101): ";
            cin >> cariId;
            Transaksi* hasil = hashTrx.cariTransaksi(cariId);
            if (hasil != nullptr) {
                cout << "\n=== DETAIL RIWAYAT TRANSAKSI (" << hasil->idTransaksi << ") ===\n";
                cout << "Nama Kurir        : " << hasil->namaKurir << "\n";
                cout << "Kota Tujuan       : " << jaringan.getNamaKota(hasil->kotaTujuan) << "\n";
                cout << "Total Biaya Paket : Rp " << hasil->totalBiayaPaket << "\n";
                cout << "Ongkos Kirim      : Rp " << hasil->ongkosKirim << "\n";
                cout << "Total Keseluruhan : Rp " << hasil->totalKeseluruhan << "\n";
                tampilkanTabelPaket(hasil->daftarPaket, hasil->jumlahPaket);
            } else {
                cout << "[TIDAK DITEMUKAN] Riwayat transaksi \"" << cariId << "\" tidak ada.\n";
            }
        }
    } while (subPilihan != 0);
}

// ============================================================================
// PROGRAM UTAMA
// ============================================================================
int main() {
    Paket masterPaket[JUMLAH_PAKET];
    inisialisasiDataPaket(masterPaket);

    HashTablePaket hashPaket;
    for (int i = 0; i < JUMLAH_PAKET; i++) {
        hashPaket.insert(masterPaket[i]);
    }

    HashTableTransaksi hashTrx;
    JaringanCabang jaringan;

    int pilihan;
    do {
        cout << "\n==========================================================\n";
        cout << "     FASTTRACK LOGISTICS - MOTION BLUR POINTER MATRIX     \n";
        cout << "==========================================================\n";
        cout << "1. Urutkan Daftar Paket (Merge Sort: Kategori / Biaya)\n";
        cout << "2. Cari Paket via ID / Resi (Hash Table Pointer)\n";
        cout << "3. Cari Paket via Nama / Rentang Biaya (Linear & Binary)\n";
        cout << "4. Manajemen Muatan Kurir & Riwayat Transaksi\n";
        cout << "5. Simulasi Penelusuran Jaringan Cabang (BFS & DFS)\n";
        cout << "6. Hitung Rute Terpendek & Ongkos Kirim (Dijkstra)\n";
        cout << "7. Perencanaan Jalur Distribusi Utama (Prim's MST)\n";
        cout << "0. Keluar\n";
        cout << "----------------------------------------------------------\n";
        cout << "Pilih menu [0-7]: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\n[PERINGATAN] Masukkan angka 0 sampai 7!\n";
            continue;
        }

        switch (pilihan) {
            case 1: {
                int modeSort;
                cout << "\n--- PILIH METODE PENGURUTAN (MERGE SORT) ---\n";
                cout << "1. Urutkan Berdasarkan Kategori (A - Z)\n";
                cout << "2. Urutkan Biaya Dasar (Termurah -> Termahal)\n";
                cout << "3. Urutkan Biaya Dasar (Termahal -> Termurah)\n";
                cout << "Pilih mode [1-3]: ";
                cin >> modeSort;

                if (modeSort >= 1 && modeSort <= 3) {
                    Paket salinan[JUMLAH_PAKET];
                    for (int i = 0; i < JUMLAH_PAKET; i++) salinan[i] = masterPaket[i];
                    mergeSortPaket(salinan, 0, JUMLAH_PAKET - 1, modeSort);
                    tampilkanTabelPaket(salinan, JUMLAH_PAKET);
                } else {
                    cout << "[PERINGATAN] Pilihan mode sorting tidak valid.\n";
                }
                break;
            }
            case 2: {
                int cariId, bucket;
                cout << "\nMasukkan ID Paket / Nomor Resi (101-120): ";
                cin >> cariId;
                Paket* ketemu = hashPaket.searchById(cariId, bucket);
                if (ketemu != nullptr) {
                    cout << "\n[HASH HIT] Ditemukan pada Bucket Index [" << bucket << "] dalam O(1)!\n";
                    tampilkanTabelPaket(ketemu, 1);
                } else {
                    cout << "\n[HASH MISS] Paket dengan ID " << cariId << " tidak terdaftar.\n";
                }
                break;
            }
            case 3: {
                int modeCari;
                cout << "\n--- PILIH ALGORITMA PENCARIAN ---\n";
                cout << "1. Linear Search (Berdasarkan Nama Barang / Kategori)\n";
                cout << "2. Binary Search (Berdasarkan Rentang Biaya Dasar)\n";
                cout << "Pilih metode [1-2]: ";
                cin >> modeCari;

                if (modeCari == 1) {
                    cin.ignore();
                    string keyword;
                    cout << "Masukkan kata kunci nama barang/kategori: ";
                    getline(cin, keyword);
                    linearSearchNama(masterPaket, JUMLAH_PAKET, keyword);
                } else if (modeCari == 2) {
                    int minB, maxB;
                    cout << "Masukkan batas biaya minimum (Rp): ";
                    cin >> minB;
                    cout << "Masukkan batas biaya maksimum (Rp): ";
                    cin >> maxB;
                    binarySearchRentangBiaya(masterPaket, JUMLAH_PAKET, minB, maxB);
                } else {
                    cout << "[PERINGATAN] Pilihan pencarian tidak valid.\n";
                }
                break;
            }
            case 4:
                menuManajemenPengiriman(hashPaket, hashTrx, jaringan);
                break;
            case 5:
                jaringan.simulasiTraversal();
                break;
            case 6: {
                int tujuan;
                cout << "\nMasukkan nomor kota cabang tujuan [1-9]: ";
                cin >> tujuan;
                if (tujuan >= 1 && tujuan < JUMLAH_KOTA) {
                    jaringan.hitungRuteTerpendek(tujuan, true);
                } else {
                    cout << "[PERINGATAN] Nomor titik tujuan harus antara 1 sampai 9.\n";
                }
                break;
            }
            case 7:
                jaringan.hitungMST();
                break;
            case 0:
                cout << "\nTerima kasih! Program FastTrack Logistics selesai dijalankan.\n";
                break;
            default:
                cout << "\n[PERINGATAN] Pilihan tidak valid. Masukkan angka 0-7.\n";
        }
    } while (pilihan != 0);

    return 0;
}