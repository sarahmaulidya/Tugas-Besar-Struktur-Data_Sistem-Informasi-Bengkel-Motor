// ==========================================================
// ANGGOTA 1 - Data servis (Single Linked List) dan CRUD
// Fungsi: cariAktif, tampil, daftar, lihatSemua, cari, ubah, batalkan
// ==========================================================
#pragma once
#include "model.h"

// Mencari data yang belum selesai berdasarkan plat
Servis* cariAktif(const string& plat) {
    for (Servis* p = head; p != NULL; p = p->next)
        if (p->plat == plat && p->status != "Selesai") return p;
    return NULL;
}

void tampil(Servis* p) {
    cout << p->plat << " | " << p->nama << " | " << p->motor << " | "
         << NAMA_SERVIS[p->jenis] << " | Rp" << HARGA[p->jenis] << " | " << p->status
         << " | Keluhan: " << (p->keluhan.empty() ? "-" : p->keluhan) << endl;
}

// 1. CREATE: daftar servis baru
void daftar() {
    string plat = besar(inputWajib("Plat nomor    : "));
    if (cariAktif(plat) != NULL) {
        cout << "Ditolak: plat sedang dalam proses.\n";
        return;
    }
    Servis* s = new Servis;
    s->plat = plat;
    s->nama = inputWajib("Nama pelanggan: ");
    s->motor = inputWajib("Tipe motor    : ");
    s->jenis = pilihServis();
    s->keluhan = input("Keluhan (boleh kosong): ");
    s->status = "Menunggu";
    s->next = NULL;

    // sisipkan di akhir linked list
    if (head == NULL) head = s;
    else {
        Servis* p = head;
        while (p->next != NULL) p = p->next;
        p->next = s;
    }
    enqueue(s);
    cout << "Berhasil didaftarkan dan masuk antrian.\n";
}

// 2. READ: tampilkan semua data
void lihatSemua() {
    if (head == NULL) cout << "Data kosong.\n";
    for (Servis* p = head; p != NULL; p = p->next) tampil(p);
}

// 3. SEARCH: cari berdasarkan plat, nama, atau jenis servis
void cari() {
    int cara = inputAngka("Cari berdasarkan 1.Plat 2.Nama 3.Jenis servis: ", 1, 3);
    string kunci;
    int jenis = -1;
    if (cara == 3) jenis = pilihServis();
    else kunci = besar(inputWajib("Kata kunci: "));

    int ketemu = 0;
    for (Servis* p = head; p != NULL; p = p->next) {
        bool cocok = (cara == 1 && p->plat == kunci) ||
                     (cara == 2 && besar(p->nama).find(kunci) != string::npos) ||
                     (cara == 3 && p->jenis == jenis);
        if (cocok) { tampil(p); ketemu++; }
    }
    if (ketemu == 0) cout << "Data tidak ditemukan.\n";
}

// 4. UPDATE: ubah data yang belum selesai
void ubah() {
    Servis* s = cariAktif(besar(inputWajib("Plat yang diubah: ")));
    if (s == NULL) { cout << "Data aktif tidak ditemukan.\n"; return; }
    tampil(s);
    s->nama = inputWajib("Nama baru      : ");
    s->motor = inputWajib("Tipe motor baru: ");
    s->jenis = pilihServis();
    s->keluhan = input("Keluhan baru   : ");
    cout << "Data berhasil diubah.\n";
}

// 5. DELETE: batalkan servis yang masih menunggu
void batalkan() {
    string plat = besar(inputWajib("Plat yang dibatalkan: "));
    Servis* p = head;
    Servis* sebelum = NULL;
    while (p != NULL && !(p->plat == plat && p->status == "Menunggu")) {
        sebelum = p;
        p = p->next;
    }
    if (p == NULL) { cout << "Tidak ada data Menunggu dengan plat itu.\n"; return; }
    hapusDariAntrian(p);  // hapus dari queue dulu
    if (sebelum == NULL) head = p->next;
    else sebelum->next = p->next;
    delete p;             // lalu hapus dari linked list
    cout << "Servis dibatalkan.\n";
}
