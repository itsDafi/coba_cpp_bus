#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <algorithm>

using namespace std;

// --- Structs ---
struct Admin {
    string username;
    string password;
};

struct Pengguna {
    string username;
    string password;
    string namaLengkap;
};

struct Bus {
    string idBus;
    string namaBus;
    string kelas;
};

struct Rute {
    string idRute;
    string kotaAsal;
    string kotaTujuan;
    double hargaDasar;
};

struct Jadwal {
    string idJadwal;
    string idBus;
    string idRute;
    string hari;
    string tanggal;
    string jam;
    string statusKursi;
};

struct Tiket {
    string idTiket;
    string username;
    string idJadwal;
    int noKursi;
    double totalBayar;
    string status; // "Aktif", "Dibatalkan"
};

// --- Global Vectors ---
vector<Admin> adminList;
vector<Pengguna> penggunaList;
vector<Bus> busList;
vector<Rute> ruteList;
vector<Jadwal> jadwalList;
vector<Tiket> tiketList;

string loggedInUser = "";
bool isAdminLoggedIn = false;
bool isPenggunaLoggedIn = false;

// --- Helper Functions ---
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    cout << "\nTekan Enter untuk melanjutkan...";
    cin.ignore(10000, '\n');
    cin.get();
}

vector<string> split(const string &s, char delimiter) {
    vector<string> tokens;
    string token;
    istringstream tokenStream(s);
    while (getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

// --- File I/O Functions ---
void loadData() {
    string line;
    
    // Load Admin
    ifstream fa("admin.txt");
    if (fa.is_open()) {
        while (getline(fa, line)) {
            if (line.empty()) continue;
            vector<string> data = split(line, '|');
            if (data.size() >= 2) adminList.push_back({data[0], data[1]});
        }
        fa.close();
    }
    
    // Load Pengguna
    ifstream fp("pengguna.txt");
    if (fp.is_open()) {
        while (getline(fp, line)) {
            if (line.empty()) continue;
            vector<string> data = split(line, '|');
            if (data.size() >= 3) penggunaList.push_back({data[0], data[1], data[2]});
        }
        fp.close();
    }
    
    // Load Bus
    ifstream fb("bus.txt");
    if (fb.is_open()) {
        while (getline(fb, line)) {
            if (line.empty()) continue;
            vector<string> data = split(line, '|');
            if (data.size() >= 3) busList.push_back({data[0], data[1], data[2]});
        }
        fb.close();
    }
    
    // Load Rute
    ifstream fr("rute.txt");
    if (fr.is_open()) {
        while (getline(fr, line)) {
            if (line.empty()) continue;
            vector<string> data = split(line, '|');
            if (data.size() >= 4) {
                try { ruteList.push_back({data[0], data[1], data[2], stod(data[3])}); }
                catch(...) {}
            }
        }
        fr.close();
    }
    
    // Load Jadwal
    ifstream fj("jadwal.txt");
    if (fj.is_open()) {
        while (getline(fj, line)) {
            if (line.empty()) continue;
            vector<string> data = split(line, '|');
            if (data.size() >= 7) jadwalList.push_back({data[0], data[1], data[2], data[3], data[4], data[5], data[6]});
        }
        fj.close();
    }
    
    // Load Tiket
    ifstream ft("tiket.txt");
    if (ft.is_open()) {
        while (getline(ft, line)) {
            if (line.empty()) continue;
            vector<string> data = split(line, '|');
            if (data.size() >= 6) {
                try { tiketList.push_back({data[0], data[1], data[2], stoi(data[3]), stod(data[4]), data[5]}); }
                catch(...) {}
            }
        }
        ft.close();
    }
}

void saveAdmin() {
    ofstream f("admin.txt");
    for (const auto& a : adminList) f << a.username << "|" << a.password << "\n";
}

void savePengguna() {
    ofstream f("pengguna.txt");
    for (const auto& p : penggunaList) f << p.username << "|" << p.password << "|" << p.namaLengkap << "\n";
}

void saveBus() {
    ofstream f("bus.txt");
    for (const auto& b : busList) f << b.idBus << "|" << b.namaBus << "|" << b.kelas << "\n";
}

void saveRute() {
    ofstream f("rute.txt");
    for (const auto& r : ruteList) f << r.idRute << "|" << r.kotaAsal << "|" << r.kotaTujuan << "|" << fixed << setprecision(0) << r.hargaDasar << "\n";
}

void saveJadwal() {
    ofstream f("jadwal.txt");
    for (const auto& j : jadwalList) f << j.idJadwal << "|" << j.idBus << "|" << j.idRute << "|" << j.hari << "|" << j.tanggal << "|" << j.jam << "|" << j.statusKursi << "\n";
}

void saveTiket() {
    ofstream f("tiket.txt");
    for (const auto& t : tiketList) f << t.idTiket << "|" << t.username << "|" << t.idJadwal << "|" << t.noKursi << "|" << fixed << setprecision(0) << t.totalBayar << "|" << t.status << "\n";
}

// --- ID Generators ---
string generateId(string prefix, int count) {
    stringstream ss;
    if (prefix == "BUS" || prefix == "RTE") {
        ss << prefix << setfill('0') << setw(2) << (count + 1);
    } else if (prefix == "JDW") {
        ss << prefix << setfill('0') << setw(3) << (count + 1);
    } else if (prefix == "TKT-") {
        ss << prefix << setfill('0') << setw(3) << (count + 1);
    }
    return ss.str();
}

// --- Feature Helpers ---
Bus* getBusById(string id) {
    for (auto& b : busList) if (b.idBus == id) return &b;
    return nullptr;
}
Rute* getRuteById(string id) {
    for (auto& r : ruteList) if (r.idRute == id) return &r;
    return nullptr;
}
Jadwal* getJadwalById(string id) {
    for (auto& j : jadwalList) if (j.idJadwal == id) return &j;
    return nullptr;
}

// --- Feature Helpers (Validasi & Tampilan Tambahan) ---
bool isValidHari(const string& hari) {
    return (hari == "Senin" || hari == "Selasa" || hari == "Rabu" || hari == "Kamis" || hari == "Jumat" || hari == "Sabtu" || hari == "Minggu");
}

bool isValidTanggal(const string& tanggal) {
    if (tanggal.length() != 10) return false;
    if (tanggal[4] != '-' || tanggal[7] != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (!isdigit(tanggal[i])) return false;
    }
    return true;
}

bool isValidJam(const string& jam) {
    if (jam.length() != 5) return false;
    if (jam[2] != ':') return false;
    for (int i = 0; i < 5; i++) {
        if (i == 2) continue;
        if (!isdigit(jam[i])) return false;
    }
    return true;
}

void tampilkanBusTerdaftar() {
    cout << "\n=== Bus Terdaftar ===\n";
    for (const auto& b : busList) cout << b.idBus << " - " << b.namaBus << " (" << b.kelas << ")\n";
}

void tampilkanRuteTerdaftar() {
    cout << "\n=== Rute Terdaftar ===\n";
    for (const auto& r : ruteList) cout << r.idRute << " - " << r.kotaAsal << " > " << r.kotaTujuan << "\n";
}

// --- Admin Features ---
void menuAdmin_KelolaBus() {
    int pil;
    do {
        clearScreen();
        cout << "===== KELOLA BUS =====\n";
        cout << "1. Lihat Bus\n2. Tambah Bus\n3. Edit Bus\n4. Hapus Bus\n5. Kembali\nPilih: ";
        cin >> pil;
        if (pil == 1) {
            cout << "\n--- Daftar Bus ---\n";
            for (const auto& b : busList) cout << b.idBus << " | " << b.namaBus << " | " << b.kelas << "\n";
            pauseScreen();
        } else if (pil == 2) {
            string nama, kelas;
            cout << "Nama Bus: "; cin.ignore(); getline(cin, nama);
            cout << "Kelas (Ekonomi/Eksekutif): "; cin >> kelas;
            if (kelas == "Ekonomi" || kelas == "Eksekutif") {
                string id = generateId("BUS", busList.size());
                busList.push_back({id, nama, kelas});
                saveBus();
                cout << "Bus ditambahkan dengan ID " << id << "\n";
            } else {
                cout << "Kelas tidak valid!\n";
            }
            pauseScreen();
        } else if (pil == 3) {
            string id; cout << "ID Bus yang akan diedit: "; cin >> id;
            Bus* b = getBusById(id);
            if (b) {
                // Check if used in jadwal
                bool used = false;
                for (const auto& j : jadwalList) if (j.idBus == id) used = true;
                if (used) {
                    cout << "Bus sedang digunakan di jadwal, tidak bisa diedit!\n";
                } else {
                    cout << "Nama Bus Baru (" << b->namaBus << "): "; cin.ignore(); getline(cin, b->namaBus);
                    cout << "Kelas Baru (" << b->kelas << ") (Ekonomi/Eksekutif): "; cin >> b->kelas;
                    saveBus();
                    cout << "Bus berhasil diedit.\n";
                }
            } else {
                cout << "Bus tidak ditemukan.\n";
            }
            pauseScreen();
        } else if (pil == 4) {
            string id; cout << "ID Bus yang akan dihapus: "; cin >> id;
            bool used = false;
            for (const auto& j : jadwalList) if (j.idBus == id) used = true;
            if (used) {
                cout << "Bus sedang digunakan di jadwal, tidak bisa dihapus!\n";
            } else {
                auto it = remove_if(busList.begin(), busList.end(), [&](const Bus& b){ return b.idBus == id; });
                if (it != busList.end()) {
                    busList.erase(it, busList.end());
                    saveBus();
                    cout << "Bus dihapus.\n";
                } else {
                    cout << "Bus tidak ditemukan.\n";
                }
            }
            pauseScreen();
        }
    } while (pil != 5);
}

void menuAdmin_KelolaRute() {
    int pil;
    do {
        clearScreen();
        cout << "===== KELOLA RUTE =====\n";
        cout << "1. Lihat Rute\n2. Tambah Rute\n3. Edit Rute\n4. Hapus Rute\n5. Kembali\nPilih: ";
        cin >> pil;
        if (pil == 1) {
            cout << "\n--- Daftar Rute ---\n";
            for (const auto& r : ruteList) cout << r.idRute << " | " << r.kotaAsal << " -> " << r.kotaTujuan << " | Rp" << fixed << setprecision(0) << r.hargaDasar << "\n";
            pauseScreen();
        } else if (pil == 2) {
            string asal, tujuan; double harga;
            cout << "Kota Asal: "; cin.ignore(); getline(cin, asal);
            cout << "Kota Tujuan: "; getline(cin, tujuan);
            cout << "Harga Dasar: "; cin >> harga;
            if (harga > 0 && asal != tujuan) {
                string id = generateId("RTE", ruteList.size());
                ruteList.push_back({id, asal, tujuan, harga});
                saveRute();
                cout << "Rute ditambahkan dengan ID " << id << "\n";
            } else {
                cout << "Harga harus > 0 dan Kota Asal tidak boleh sama dengan Kota Tujuan.\n";
            }
            pauseScreen();
        } else if (pil == 3) {
            string id; cout << "ID Rute yang akan diedit: "; cin >> id;
            Rute* r = getRuteById(id);
            if (r) {
                cout << "Kota Asal Baru: "; cin.ignore(); getline(cin, r->kotaAsal);
                cout << "Kota Tujuan Baru: "; getline(cin, r->kotaTujuan);
                cout << "Harga Baru: "; cin >> r->hargaDasar;
                saveRute();
                cout << "Rute berhasil diedit.\n";
            } else {
                cout << "Rute tidak ditemukan.\n";
            }
            pauseScreen();
        } else if (pil == 4) {
            string id; cout << "ID Rute yang akan dihapus: "; cin >> id;
            bool used = false;
            for (const auto& j : jadwalList) if (j.idRute == id) used = true;
            if (used) {
                cout << "Rute sedang digunakan di jadwal, tidak bisa dihapus!\n";
            } else {
                auto it = remove_if(ruteList.begin(), ruteList.end(), [&](const Rute& r){ return r.idRute == id; });
                if (it != ruteList.end()) {
                    ruteList.erase(it, ruteList.end());
                    saveRute();
                    cout << "Rute dihapus.\n";
                } else {
                    cout << "Rute tidak ditemukan.\n";
                }
            }
            pauseScreen();
        }
    } while (pil != 5);
}

void menuAdmin_KelolaJadwal() {
    int pil;
    do {
        clearScreen();
        cout << "===== KELOLA JADWAL =====\n";
        cout << "1. Lihat Jadwal\n2. Tambah Jadwal\n3. Hapus Jadwal\n4. Kembali\nPilih: ";
        cin >> pil;
        if (pil == 1) {
            cout << "\n--- Daftar Jadwal ---\n";
            for (const auto& j : jadwalList) {
                Bus* b = getBusById(j.idBus);
                Rute* r = getRuteById(j.idRute);
                if (b && r) {
                    cout << j.idJadwal << " | " << b->namaBus << " (" << b->kelas << ") | " 
                         << r->kotaAsal << "->" << r->kotaTujuan << " | " 
                         << j.hari << " " << j.tanggal << " " << j.jam << "\n";
                }
            }
            pauseScreen();
        } else if (pil == 2) {
            tampilkanBusTerdaftar();
            tampilkanRuteTerdaftar();
            
            cout << "\n";
            string idBus, idRute, hari, tgl, jam;
            cout << "Masukkan ID Bus   : "; cin >> idBus;
            cout << "Masukkan ID Rute  : "; cin >> idRute;
            Bus* b = getBusById(idBus);
            Rute* r = getRuteById(idRute);
            if (b && r) {
                do {
                    cout << "Masukkan Hari : "; cin >> hari;
                    if (!isValidHari(hari)) {
                        cout << "\nMasukkan Hari yang valid!\nContoh: Senin, Selasa, Rabu, Kamis, Jumat, Sabtu, atau Minggu.\n\n";
                    }
                } while (!isValidHari(hari));
                
                do {
                    cout << "Masukkan Tanggal (YYYY-MM-DD): "; cin >> tgl;
                    if (!isValidTanggal(tgl)) {
                        cout << "\nMasukkan Tanggal sesuai dengan format (YYYY-MM-DD)!\nContoh: 2026-07-01\n\n";
                    }
                } while (!isValidTanggal(tgl));
                
                do {
                    cout << "Masukkan Jam (HH:MM): "; cin >> jam;
                    if (!isValidJam(jam)) {
                        cout << "\nMasukkan Jam sesuai dengan format (HH:MM)!\nContoh: 08:00 atau 14:30\n\n";
                    }
                } while (!isValidJam(jam));
                
                string statusKursi = "";
                if (b->kelas == "Eksekutif") statusKursi = string(45, '0');
                else if (b->kelas == "Ekonomi") statusKursi = string(59, '0');
                
                string id = generateId("JDW", jadwalList.size());
                jadwalList.push_back({id, idBus, idRute, hari, tgl, jam, statusKursi});
                saveJadwal();
                cout << "Jadwal ditambahkan dengan ID " << id << "\n";
            } else {
                cout << "ID Bus atau ID Rute tidak valid!\n";
            }
            pauseScreen();
        } else if (pil == 3) {
            cout << "\n--- Daftar Jadwal ---\n";
            for (const auto& j : jadwalList) {
                Bus* b = getBusById(j.idBus);
                Rute* r = getRuteById(j.idRute);
                if (b && r) {
                    cout << j.idJadwal << " | " << b->namaBus << " (" << b->kelas << ") | " 
                         << r->kotaAsal << "->" << r->kotaTujuan << " | " 
                         << j.hari << " " << j.tanggal << " " << j.jam << "\n";
                }
            }
            string id; cout << "\nMasukkan ID Jadwal yang akan dihapus: "; cin >> id;
            auto it = remove_if(jadwalList.begin(), jadwalList.end(), [&](const Jadwal& j){ return j.idJadwal == id; });
            if (it != jadwalList.end()) {
                jadwalList.erase(it, jadwalList.end());
                saveJadwal();
                cout << "Jadwal berhasil dihapus.\n";
            } else {
                cout << "ID Jadwal tidak ditemukan!\n";
            }
            pauseScreen();
        }
    } while (pil != 4);
}

void menuAdmin_Laporan() {
    clearScreen();
    cout << "===== LAPORAN PENDAPATAN =====\n";
    double total = 0;
    for (const auto& t : tiketList) {
        if (t.status == "Aktif") total += t.totalBayar;
    }
    cout << "Total Pendapatan : Rp " << fixed << setprecision(0) << total << "\n";
    pauseScreen();
}

void menuAdmin() {
    int pil;
    do {
        clearScreen();
        cout << "===== MENU ADMIN =====\n";
        cout << "1. Kelola Bus\n2. Kelola Rute\n3. Kelola Jadwal\n4. Laporan Pendapatan\n5. Logout\nPilih: ";
        cin >> pil;
        if (pil == 1) menuAdmin_KelolaBus();
        else if (pil == 2) menuAdmin_KelolaRute();
        else if (pil == 3) menuAdmin_KelolaJadwal();
        else if (pil == 4) menuAdmin_Laporan();
    } while (pil != 5);
    isAdminLoggedIn = false;
}

// --- Pengguna Features ---
void printVisualisasiKursi(string statusKursi) {
    cout << "\nVisualisasi Kursi:\n";
    for (size_t i = 0; i < statusKursi.length(); i++) {
        if (statusKursi[i] == '1') cout << "[X]\t";
        else cout << "[" << i+1 << "]\t";
        if ((i + 1) % 4 == 0) cout << "\n";
    }
    cout << "\n";
}

void menuPengguna_LihatJadwal() {
    clearScreen();
    cout << "===== DAFTAR JADWAL =====\n";
    for (const auto& j : jadwalList) {
        Bus* b = getBusById(j.idBus);
        Rute* r = getRuteById(j.idRute);
        if (b && r) {
            int kosong = count(j.statusKursi.begin(), j.statusKursi.end(), '0');
            cout << "ID: " << j.idJadwal << "\n"
                 << "Rute: " << r->kotaAsal << " -> " << r->kotaTujuan << "\n"
                 << "Bus: " << b->namaBus << " (" << b->kelas << ")\n"
                 << "Waktu: " << j.hari << " " << j.tanggal << " " << j.jam << "\n"
                 << "Harga: Rp" << fixed << setprecision(0) << r->hargaDasar << "\n"
                 << "Kursi Kosong: " << kosong << "\n----------------------\n";
        }
    }
    pauseScreen();
}

void menuPengguna_PesanTiket() {
    clearScreen();
    cout << "===== PESAN TIKET =====\n";
    string idJadwal;
    cout << "Masukkan ID Jadwal: "; cin >> idJadwal;
    Jadwal* j = getJadwalById(idJadwal);
    if (j) {
        Bus* b = getBusById(j->idBus);
        Rute* r = getRuteById(j->idRute);
        if (b && r) {
            printVisualisasiKursi(j->statusKursi);
            int noKursi;
            cout << "Pilih Nomor Kursi: "; cin >> noKursi;
            if (noKursi > 0 && noKursi <= j->statusKursi.length()) {
                if (j->statusKursi[noKursi - 1] == '0') {
                    j->statusKursi[noKursi - 1] = '1';
                    string idTiket = generateId("TKT-", tiketList.size());
                    tiketList.push_back({idTiket, loggedInUser, j->idJadwal, noKursi, r->hargaDasar, "Aktif"});
                    saveJadwal();
                    saveTiket();
                    cout << "Pemesanan berhasil! ID Tiket: " << idTiket << "\n";
                } else {
                    cout << "Kursi sudah terisi!\n";
                }
            } else {
                cout << "Nomor kursi tidak valid!\n";
            }
        }
    } else {
        cout << "Jadwal tidak ditemukan!\n";
    }
    pauseScreen();
}

void menuPengguna_LihatTiket() {
    clearScreen();
    cout << "===== TIKET SAYA =====\n";
    bool found = false;
    for (const auto& t : tiketList) {
        if (t.username == loggedInUser) {
            Jadwal* j = getJadwalById(t.idJadwal);
            if (j) {
                Rute* r = getRuteById(j->idRute);
                if (r) {
                    cout << "ID Tiket: " << t.idTiket << "\n"
                         << "Rute: " << r->kotaAsal << " -> " << r->kotaTujuan << "\n"
                         << "Waktu: " << j->tanggal << " " << j->jam << "\n"
                         << "No Kursi: " << t.noKursi << "\n"
                         << "Harga: Rp" << fixed << setprecision(0) << t.totalBayar << "\n"
                         << "Status: " << t.status << "\n----------------------\n";
                    found = true;
                }
            }
        }
    }
    if (!found) cout << "Anda belum memiliki tiket.\n";
    pauseScreen();
}

void menuPengguna_BatalkanTiket() {
    clearScreen();
    cout << "===== BATALKAN TIKET =====\n";
    string idTiket;
    cout << "Masukkan ID Tiket: "; cin >> idTiket;
    bool found = false;
    for (auto& t : tiketList) {
        if (t.idTiket == idTiket && t.username == loggedInUser) {
            found = true;
            if (t.status == "Aktif") {
                t.status = "Dibatalkan";
                Jadwal* j = getJadwalById(t.idJadwal);
                if (j && t.noKursi > 0 && t.noKursi <= j->statusKursi.length()) {
                    j->statusKursi[t.noKursi - 1] = '0';
                }
                saveTiket();
                saveJadwal();
                cout << "Tiket berhasil dibatalkan.\n";
            } else {
                cout << "Tiket sudah dibatalkan sebelumnya.\n";
            }
            break;
        }
    }
    if (!found) cout << "Tiket tidak ditemukan atau bukan milik Anda.\n";
    pauseScreen();
}

void menuPengguna() {
    int pil;
    do {
        clearScreen();
        cout << "===== MENU PENGGUNA =====\n";
        cout << "1. Lihat Jadwal\n2. Pesan Tiket\n3. Lihat Tiket Saya\n4. Batalkan Tiket\n5. Logout\nPilih: ";
        cin >> pil;
        if (pil == 1) menuPengguna_LihatJadwal();
        else if (pil == 2) menuPengguna_PesanTiket();
        else if (pil == 3) menuPengguna_LihatTiket();
        else if (pil == 4) menuPengguna_BatalkanTiket();
    } while (pil != 5);
    isPenggunaLoggedIn = false;
    loggedInUser = "";
}

// --- Auth Features ---
void loginAdmin() {
    string user, pass;
    cout << "\n===== LOGIN ADMIN =====\n";
    cout << "Username: "; cin >> user;
    cout << "Password: "; cin >> pass;
    bool valid = false;
    for (const auto& a : adminList) {
        if (a.username == user && a.password == pass) {
            valid = true;
            isAdminLoggedIn = true;
            break;
        }
    }
    if (valid) {
        cout << "Login berhasil.\n";
        pauseScreen();
        menuAdmin();
    } else {
        cout << "Username atau password salah.\n";
        pauseScreen();
    }
}

void loginPengguna() {
    string user, pass;
    cout << "\n===== LOGIN PENGGUNA =====\n";
    cout << "Username: "; cin >> user;
    cout << "Password: "; cin >> pass;
    bool valid = false;
    for (const auto& p : penggunaList) {
        if (p.username == user && p.password == pass) {
            valid = true;
            isPenggunaLoggedIn = true;
            loggedInUser = user;
            break;
        }
    }
    if (valid) {
        cout << "Login berhasil.\n";
        pauseScreen();
        menuPengguna();
    } else {
        cout << "Username atau password salah.\n";
        pauseScreen();
    }
}

void registrasiPengguna() {
    string user, pass, nama;
    cout << "\n===== REGISTRASI PENGGUNA =====\n";
    cout << "Username: "; cin >> user;
    cout << "Password: "; cin >> pass;
    cout << "Nama Lengkap: "; cin.ignore(); getline(cin, nama);
    
    bool valid = true;
    for (const auto& p : penggunaList) {
        if (p.username == user) {
            valid = false;
            break;
        }
    }
    
    if (valid) {
        penggunaList.push_back({user, pass, nama});
        savePengguna();
        cout << "Registrasi berhasil.\n";
    } else {
        cout << "Username sudah digunakan!\n";
    }
    pauseScreen();
}

int main() {
    loadData();
    int pil;
    do {
        clearScreen();
        cout << "===== SISTEM PEMESANAN TIKET BUS =====\n\n";
        cout << "1. Login Admin\n";
        cout << "2. Login Pengguna\n";
        cout << "3. Daftar Akun Pengguna\n";
        cout << "4. Keluar\n\n";
        cout << "Pilih: ";
        cin >> pil;
        
        if (pil == 1) loginAdmin();
        else if (pil == 2) loginPengguna();
        else if (pil == 3) registrasiPengguna();
        
    } while (pil != 4);
    
    return 0;
}
