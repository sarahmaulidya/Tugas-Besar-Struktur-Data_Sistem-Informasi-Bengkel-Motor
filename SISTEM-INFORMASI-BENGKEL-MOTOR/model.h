#pragma once
#include <iostream>
#include <string>
#include <cstdlib>
#include <cctype>
using namespace std;

const int JML = 5;
const string NAMA_SERVIS[JML] = {"Ganti Oli", "Servis Ringan", "Tune Up", "Servis Rem", "Servis Besar"};
const int HARGA[JML] = {50000, 60000, 85000, 40000, 150000};

struct Servis {
    string plat, nama, motor, keluhan, status;
    int jenis;      
    Servis* next;   
    int jenis;   
    Servis* next;  
};
Servis* head = NULL;

struct Node {
    Servis* data;
    Node* next;
};
Node* depan = NULL;    
Node* belakang = NULL;  
Node* top = NULL;    
Node* depan = NULL;   
Node* belakang = NULL;  
Node* top = NULL;     

string input(const string& label);
string inputWajib(const string& label);
string besar(string s);
int inputAngka(const string& label, int min, int max);
int pilihServis();
Servis* cariAktif(const string& plat);
void tampil(Servis* p);
void enqueue(Servis* s);
Servis* dequeue();
void hapusDariAntrian(Servis* s);
void push(Servis* s);
void daftar();
void lihatSemua();
void cari();
void ubah();
void batalkan();
void lihatAntrian();
void panggil();
void selesaikan();
void riwayat();
void statistik();
