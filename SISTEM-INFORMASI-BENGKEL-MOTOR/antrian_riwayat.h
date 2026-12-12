// ==========================================================
// ANGGOTA 2 - Antrian (Queue), Riwayat (Stack), proses servis
// Fungsi: enqueue, dequeue, hapusDariAntrian, push, lihatAntrian, panggil, selesaikan, riwayat
// ==========================================================
#pragma once
#include "model.h"

// ===== Operasi QUEUE (FIFO) =====
void enqueue(Servis* s) {
    Node* baru = new Node{s, NULL};
    if (depan == NULL) depan = belakang = baru;
    else { belakang->next = baru; belakang = baru; }
}

Servis* dequeue() {
    if (depan == NULL) return NULL;
    Node* hapus = depan;
    Servis* s = hapus->data;
    depan = depan->next;
    if (depan == NULL) belakang = NULL;
    delete hapus;
    return s;
}

// Mengeluarkan data tertentu dari antrian (saat dibatalkan)
void hapusDariAntrian(Servis* s) {
    Node* p = depan;
    Node* sebelum = NULL;
    while (p != NULL && p->data != s) { sebelum = p; p = p->next; }
    if (p == NULL) return;
    if (sebelum == NULL) depan = p->next;
    else sebelum->next = p->next;
    if (p == belakang) belakang = sebelum;
    delete p;
}

// ===== Operasi STACK (LIFO) =====
void push(Servis* s) {
    top = new Node{s, top};
}

// 6. Lihat antrian dari depan ke belakang
void lihatAntrian() {
    if (depan == NULL) cout << "Antrian kosong.\n";
    int no = 1;
    for (Node* p = depan; p != NULL; p = p->next) {
        cout << no++ << ". ";
        tampil(p->data);
    }
}

// 7. Panggil antrian terdepan
void panggil() {
    Servis* s = dequeue();
    if (s == NULL) { cout << "Antrian kosong.\n"; return; }
    s->status = "Dikerjakan";
    tampil(s);
}

// 8. Selesaikan servis lalu catat ke riwayat
void selesaikan() {
    Servis* s = cariAktif(besar(inputWajib("Plat yang selesai: ")));
    if (s == NULL || s->status != "Dikerjakan") {
        cout << "Tidak ada motor berstatus Dikerjakan dengan plat itu.\n";
        return;
    }
    s->status = "Selesai";
    push(s);
    cout << "Selesai. Total biaya: Rp" << HARGA[s->jenis] << endl;
}

// 9. Riwayat: yang terbaru tampil paling atas
void riwayat() {
    if (top == NULL) cout << "Riwayat kosong.\n";
    for (Node* p = top; p != NULL; p = p->next) tampil(p->data);
}
