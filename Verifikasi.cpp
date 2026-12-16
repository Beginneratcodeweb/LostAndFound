#include <iostream>
#include <string>
using namespace std;

// DATA BARANG YANG DIINPUT PENEMU
struct Barang {
    string nama;
    string lokasi;
    string waktu;
    string merek;
    string tandaKhusus;
    string isiBarang;
    string nomorWA;
};

// DATA KLAIM PEMILIK
struct Pemilik {
    string nama;
    string lokasi;
    string waktu;
    string merek;
    string tandaKhusus;
    string isiBarang;
    string fotoSebelumHilang;
    string buktiPembelian;
};

// FUNGSI TAHAP 1
bool verifikasiTahap1(Barang b, Pemilik p) {

    cout << "\n=== TAHAP 1: INFORMASI DASAR ===\n";

    bool lokasi = (b.lokasi == p.lokasi);
    bool waktu = (b.waktu == p.waktu);
    bool merek = (b.merek == p.merek);

    if (lokasi && waktu && merek) {
        cout << "Informasi dasar cocok!\n";
        return true;
    }

    cout << "Informasi dasar belum cocok.\n";
    return false;
}

// FUNGSI TAHAP 2
bool verifikasiTahap2(Barang b, Pemilik p) {

    cout << "\n=== TAHAP 2: IDENTITAS KHUSUS ===\n";

    bool tanda = (b.tandaKhusus == p.tandaKhusus);

    bool isi = b.isiBarang.empty() ||
               (b.isiBarang == p.isiBarang);

    if (tanda && isi) {
        cout << "Identitas khusus cocok!\n";
        return true;
    }

    cout << "Identitas khusus belum cocok.\n";
    return false;
}

// FUNGSI TAHAP 3
bool verifikasiTahap3(Pemilik p) {

    cout << "\n=== TAHAP 3: BUKTI KEPEMILIKAN ===\n";

    bool foto = !p.fotoSebelumHilang.empty();
    bool bukti = !p.buktiPembelian.empty();

    if (foto || bukti) {
        cout << "Bukti pendukung berhasil diberikan.\n";
        return true;
    }

    cout << "Belum ada bukti pendukung.\n";
    return false;
}

// PROGRAM UTAMA
int main() {

    Barang b;
    Pemilik p;

    bool tahap1, tahap2, tahap3;

    cout << "====================================\n";
    cout << "       TEMUKAN - VERIFIKASI\n";
    cout << "====================================\n";

    // INPUT PENEMU
    cout << "\n--- INPUT DATA PENEMU ---\n";

    cout << "Nama barang: ";
    getline(cin, b.nama);

    cout << "Lokasi ditemukan: ";
    getline(cin, b.lokasi);

    cout << "Waktu ditemukan: ";
    getline(cin, b.waktu);

    cout << "Merek barang: ";
    getline(cin, b.merek);

    cout << "Tanda khusus: ";
    getline(cin, b.tandaKhusus);

    cout << "Isi barang (jika ada): ";
    getline(cin, b.isiBarang);

    cout << "Nomor WhatsApp penemu: ";
    getline(cin, b.nomorWA);

    // INPUT PEMILIK
    cout << "\n--- KLAIM PEMILIK BARANG ---\n";

    cout << "Nama pemilik: ";
    getline(cin, p.nama);

    cout << "\n--- TAHAP 1 ---\n";

    cout << "Lokasi kehilangan: ";
    getline(cin, p.lokasi);

    cout << "Perkiraan waktu kehilangan: ";
    getline(cin, p.waktu);

    cout << "Merek barang: ";
    getline(cin, p.merek);

    cout << "\n--- TAHAP 2 ---\n";

    cout << "Tanda khusus barang: ";
    getline(cin, p.tandaKhusus);

    cout << "Isi barang: ";
    getline(cin, p.isiBarang);

    cout << "\n--- TAHAP 3 ---\n";

    cout << "Nama file foto sebelum hilang: ";
    getline(cin, p.fotoSebelumHilang);

    cout << "Nama file bukti pembelian: ";
    getline(cin, p.buktiPembelian);

    // PROSES VERIFIKASI
    cout << "\n====================================\n";
    cout << "       HASIL VERIFIKASI\n";
    cout << "====================================\n";

    tahap1 = verifikasiTahap1(b, p);

    if (tahap1) {

        tahap2 = verifikasiTahap2(b, p);

        if (tahap2) {

            tahap3 = verifikasiTahap3(p);

            if (tahap3) {

                cout << "\nVERIFIKASI BERHASIL!\n";
                cout << "Klaim siap disetujui penemu/admin.\n";

                cout << "\nNomor WhatsApp penemu: "
                     << b.nomorWA << endl;

                cout << "Akses WhatsApp dapat dibuka "
                     << "setelah persetujuan.\n";

            } else {
                cout << "\nVERIFIKASI BELUM LENGKAP!\n";
                cout << "Silakan berikan bukti tambahan.\n";
            }

        } else {
            cout << "\nVERIFIKASI TAHAP 2 GAGAL!\n";
        }

    } else {
        cout << "\nVERIFIKASI TAHAP 1 GAGAL!\n";
    }

    cout << "\n====================================\n";
    cout << "          PROGRAM SELESAI\n";
    cout << "====================================\n";

    return 0;
}
