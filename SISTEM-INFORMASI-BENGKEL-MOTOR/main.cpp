// ==========================================================
// MAIN.CPP - Menu utama (Anggota 3)
// Compile hanya file ini: g++ -std=c++11 main.cpp -o bengkel
// ==========================================================
#include "model.h"
#include "data_servis.h"
#include "antrian_riwayat.h"
#include "utilitas.h"

int main() {
    int pilih;
    do {
        cout << "\n=== SISTEM INFORMASI BENGKEL MOTOR ===\n"
             << "1. Daftar Servis Baru\n2. Lihat Semua Data\n3. Cari Data\n4. Ubah Data\n"
             << "5. Hapus / Batalkan Servis\n6. Lihat Antrian\n7. Panggil Antrian Berikutnya\n"
             << "8. Selesaikan Servis\n9. Riwayat Servis\n10. Statistik\n0. Keluar\n";
        pilih = inputAngka("Pilih menu: ", 0, 10);
        switch (pilih) {
            case 1: daftar(); break;
            case 2: lihatSemua(); break;
            case 3: cari(); break;
            case 4: ubah(); break;
            case 5: batalkan(); break;
            case 6: lihatAntrian(); break;
            case 7: panggil(); break;
            case 8: selesaikan(); break;
            case 9: riwayat(); break;
            case 10: statistik(); break;
        }
    } while (pilih != 0);
    return 0;  // memori dibebaskan sistem operasi saat program berakhir
}
