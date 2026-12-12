// ==========================================================
// ANGGOTA 3 - Fungsi input, Array jenis servis, Statistik
// Fungsi: input, inputWajib, besar, inputAngka, pilihServis, statistik
// ==========================================================
#pragma once
#include "model.h"

// ===== Fungsi bantu input =====
string input(const string& label) {
    string s;
    cout << label;
    if (!getline(cin, s)) exit(0);  // berhenti jika input habis
    return s;
}

string inputWajib(const string& label) {
    string s = input(label);
    while (s.empty()) s = input("Tidak boleh kosong. " + label);
    return s;
}

// Ubah ke huruf besar agar pencarian tidak membedakan huruf besar/kecil
string besar(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = toupper((unsigned char)s[i]);
    return s;
}

// Meminta angka dalam rentang tertentu
int inputAngka(const string& label, int min, int max) {
    while (true) {
        string s = input(label);
        if (!s.empty() && s.size() < 4 && s.find_first_not_of("0123456789") == string::npos) {
            int n = atoi(s.c_str());
            if (n >= min && n <= max) return n;
        }
        cout << "Pilihan tidak valid.\n";
    }
}

int pilihServis() {
    for (int i = 0; i < JML; i++)
        cout << "  " << i + 1 << ". " << NAMA_SERVIS[i] << " (Rp" << HARGA[i] << ")\n";
    return inputAngka("Jenis servis: ", 1, JML) - 1;
}

// 10. STATISTIK: counting, total, average, min, max
void statistik() {
    int total = 0, selesai = 0, pendapatan = 0, min = 0, max = 0;
    int perJenis[JML] = {0};
    for (Servis* p = head; p != NULL; p = p->next) {
        total++;
        perJenis[p->jenis]++;
        if (p->status == "Selesai") {
            int h = HARGA[p->jenis];
            if (selesai == 0 || h < min) min = h;
            if (selesai == 0 || h > max) max = h;
            pendapatan += h;
            selesai++;
        }
    }
    cout << "Total data servis : " << total << endl;
    cout << "Servis selesai    : " << selesai << endl;
    for (int i = 0; i < JML; i++)
        cout << "  " << NAMA_SERVIS[i] << ": " << perJenis[i] << endl;
    if (selesai == 0) { cout << "Belum ada servis selesai.\n"; return; }
    cout << "Total pendapatan  : Rp" << pendapatan << endl;
    cout << "Rata-rata biaya   : Rp" << pendapatan / selesai << endl;
    cout << "Biaya termurah    : Rp" << min << endl;
    cout << "Biaya termahal    : Rp" << max << endl;
}
