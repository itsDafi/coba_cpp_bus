# Product Requirements Document (PRD)
# Sistem Pemesanan Tiket Bus Berbasis Terminal (CLI)

---

# 1. Informasi Proyek

**Nama Proyek:** Sistem Pemesanan Tiket Bus
**Platform:** Command Line Interface (CLI)  
**Bahasa Pemrograman:** C++  
**Penyimpanan Data:** File Teks (`.txt`) dengan delimiter pipe (`|`)  
**Paradigma:** Prosedural dengan pemanfaatan `struct`, `std::vector`, dan operasi File I/O.

---

# 2. Tujuan Sistem

Membangun aplikasi terminal (CLI) untuk:

1. Mengelola data bus, rute, dan jadwal perjalanan oleh Admin.
2. Memungkinkan pengguna melakukan registrasi, login, pemesanan, dan pembatalan tiket.
3. Menyimpan seluruh data secara persisten menggunakan file teks.
4. Menampilkan ketersediaan kursi secara real-time.
5. Menerapkan mekanisme **auto-save**, yaitu setiap perubahan data di memori langsung disimpan ke file.

---

# 3. Ruang Lingkup Sistem

## Modul Admin
- Login Admin
- Manajemen Bus
- Manajemen Rute
- Manajemen Jadwal
- Laporan Pendapatan

## Modul Pengguna
- Registrasi
- Login
- Melihat Jadwal
- Pemesanan Tiket
- Melihat Riwayat Tiket
- Pembatalan Tiket

---

# 4. Arsitektur Penyimpanan Data

Seluruh data disimpan dalam file `.txt`.

## 4.1 admin.txt

### Format
```text
Username|Password
```

### Contoh
```text
admin01|passwordAdmin
```

---

## 4.2 pengguna.txt

### Format
```text
Username|Password|NamaLengkap
```

### Contoh
```text
budi123|rahasia123|Budi Santoso
```

---

## 4.3 bus.txt

### Format
```text
ID_Bus|NamaBus|Kelas
```

### Kelas Bus
- Ekonomi
- Eksekutif

### Contoh
```text
BUS01|PO Haryanto|Eksekutif
```

---

## 4.4 rute.txt

### Format
```text
ID_Rute|KotaAsal|KotaTujuan|HargaDasar
```

### Contoh
```text
RTE01|Jakarta|Surabaya|350000
```

---

## 4.5 jadwal.txt

Merepresentasikan satu perjalanan tertentu yang menghubungkan bus dan rute.

### Format
```text
ID_Jadwal|ID_Bus|ID_Rute|Hari|Tanggal|Jam|StatusKursi
```

### Contoh
```text
JDW001|BUS01|RTE01|Senin|2026-07-01|08:00|000000000000000000000000000000000000000000000
```

---

### Aturan StatusKursi

Status kursi direpresentasikan sebagai string biner:

- `0` = kursi kosong
- `1` = kursi terisi

Panjang string bergantung pada kelas bus.

| Kelas | Kapasitas |
|-------|------------|
| Eksekutif | 45 kursi |
| Ekonomi | 59 kursi |

Contoh:

Bus Eksekutif:

```text
000000000000000000000000000000000000000000000
```

Bus Ekonomi:

```text
00000000000000000000000000000000000000000000000000000000000
```

---

## 4.6 tiket.txt

### Format
```text
ID_Tiket|Username|ID_Jadwal|NoKursi|TotalBayar|Status
```

### Status Tiket
- Aktif
- Dibatalkan

### Contoh
```text
TKT-001|budi123|JDW001|12|350000|Aktif
```

---

# 5. Aturan ID Otomatis

## ID Bus
Format:

```text
BUS01
BUS02
BUS03
```

---

## ID Rute
Format:

```text
RTE01
RTE02
RTE03
```

---

## ID Jadwal
Format:

```text
JDW001
JDW002
JDW003
```

---

## ID Tiket
Format:

```text
TKT-001
TKT-002
TKT-003
```

---

# 6. Arsitektur Data di Memori

Data dari file dibaca ke dalam `std::vector`.

```cpp
vector<Bus> busList;
vector<Rute> ruteList;
vector<Jadwal> jadwalList;
vector<Tiket> tiketList;
vector<Pengguna> penggunaList;
vector<Admin> adminList;
```

Setiap perubahan pada vector wajib langsung disimpan kembali ke file terkait.

---

# 7. Struktur Data (Struct)

## Admin

```cpp
struct Admin {
    std::string username;
    std::string password;
};
```

---

## Pengguna

```cpp
struct Pengguna {
    std::string username;
    std::string password;
    std::string namaLengkap;
};
```

---

## Bus

```cpp
struct Bus {
    std::string idBus;
    std::string namaBus;
    std::string kelas;
};
```

---

## Rute

```cpp
struct Rute {
    std::string idRute;
    std::string kotaAsal;
    std::string kotaTujuan;
    double hargaDasar;
};
```

---

## Jadwal

```cpp
struct Jadwal {
    std::string idJadwal;
    std::string idBus;
    std::string idRute;
    std::string hari;
    std::string tanggal;
    std::string jam;
    std::string statusKursi;
};
```

---

## Tiket

```cpp
struct Tiket {
    std::string idTiket;
    std::string username;
    std::string idJadwal;
    int noKursi;
    double totalBayar;
    std::string status;
};
```

---

# 8. Menu Sistem

# 8.1 Menu Awal

```text
===== SISTEM PEMESANAN TIKET BUS =====

1. Login Admin
2. Login Pengguna
3. Daftar Akun Pengguna
4. Keluar

Pilih:
```

---

# 8.2 Menu Admin

```text
===== MENU ADMIN =====

1. Kelola Bus
2. Kelola Rute
3. Kelola Jadwal
4. Laporan Pendapatan
5. Logout
```

---

# 8.3 Menu Pengguna

```text
===== MENU PENGGUNA =====

1. Lihat Jadwal
2. Pesan Tiket
3. Lihat Tiket Saya
4. Batalkan Tiket
5. Logout
```

---

# 9. Kebutuhan Fungsional

# FR-01 Registrasi Pengguna

### Input
- Username
- Password
- Nama Lengkap

### Validasi
- Username tidak boleh kosong.
- Password tidak boleh kosong.
- Username harus unik.

### Proses
Tambah data ke:

```text
pengguna.txt
```

### Output
```text
Registrasi berhasil.
```

---

# FR-02 Login Admin

### Input
- Username
- Password

### Validasi
Cocok dengan:

```text
admin.txt
```

### Output
```text
Login berhasil.
```

atau

```text
Username atau password salah.
```

---

# FR-03 Login Pengguna

### Input
- Username
- Password

### Validasi
Cocok dengan:

```text
pengguna.txt
```

---

# FR-04 Tambah Bus

### Input
- Nama Bus
- Kelas Bus

### Validasi
Kelas hanya boleh:

- Ekonomi
- Eksekutif

### Proses
1. Generate ID Bus.
2. Tambah ke `bus.txt`.
3. Auto-save.

---

# FR-05 Edit Bus

Admin dapat mengubah:

- Nama Bus
- Kelas Bus

### Validasi
Bus tidak boleh diubah jika masih digunakan oleh jadwal aktif.

---

# FR-06 Hapus Bus

### Validasi
Bus tidak boleh dihapus apabila:

```text
ID_Bus digunakan oleh jadwal.
```

---

# FR-07 Tambah Rute

### Input
- Kota Asal
- Kota Tujuan
- Harga Dasar

### Validasi
- Harga > 0
- Kota asal dan tujuan tidak boleh sama.

---

# FR-08 Edit Rute

Admin dapat mengubah:

- Kota Asal
- Kota Tujuan
- Harga Dasar

---

# FR-09 Hapus Rute

### Validasi
Rute tidak boleh dihapus apabila masih dipakai jadwal.

---

# FR-10 Tambah Jadwal

### Input
- ID Bus
- ID Rute
- Hari
- Tanggal
- Jam

### Validasi
- ID Bus harus ada.
- ID Rute harus ada.
- Tanggal valid.
- Jam valid.

### Proses

Cari kelas bus:

Jika:

```text
Eksekutif
```

maka:

```text
StatusKursi = string(45, '0');
```

Jika:

```text
Ekonomi
```

maka:

```text
StatusKursi = string(59, '0');
```

Lalu simpan ke:

```text
jadwal.txt
```

---

# FR-11 Lihat Jadwal

Informasi yang ditampilkan:

- ID Jadwal
- Kota Asal
- Kota Tujuan
- Nama Bus
- Kelas
- Tanggal
- Jam
- Harga
- Jumlah kursi kosong

Jumlah kursi kosong:

```cpp
count(statusKursi.begin(),
      statusKursi.end(),
      '0');
```

---

# FR-12 Visualisasi Kursi

Kursi ditampilkan dalam bentuk matriks.

Contoh:

```text
[1] [2] [3] [4]
[5] [X] [7] [8]
[9] [10] [X] [12]
```

Keterangan:

```text
[X] = Terisi
[nomor] = Kosong
```

---

# FR-13 Pemesanan Tiket

### Input
- ID Jadwal
- Nomor Kursi

### Validasi

1. Jadwal harus ada.
2. Nomor kursi valid.
3. Kursi masih kosong.

### Proses

#### Update Jadwal

Sebelum:

```text
000100000
```

Setelah pesan kursi ke-5:

```text
000110000
```

#### Tambah Tiket

```text
TKT-001|budi123|JDW001|5|350000|Aktif
```

### Auto-Save
- Simpan `jadwal.txt`
- Simpan `tiket.txt`

---

# FR-14 Lihat Tiket Saya

Menampilkan:

- ID Tiket
- Kota Asal
- Kota Tujuan
- Tanggal
- Jam
- Nomor Kursi
- Harga
- Status

Hanya tiket milik user yang sedang login.

---

# FR-15 Batalkan Tiket

### Input
- ID Tiket

### Validasi

1. Tiket milik user yang login.
2. Status tiket masih Aktif.

### Proses

Ubah:

```text
Aktif
```

menjadi:

```text
Dibatalkan
```

Kemudian:

```cpp
statusKursi[noKursi - 1] = '0';
```

### Auto-Save
- Simpan `tiket.txt`
- Simpan `jadwal.txt`

---

# FR-16 Laporan Pendapatan

Pendapatan dihitung dari:

```text
tiket.status == "Aktif"
```

Formula:

```cpp
total += tiket.totalBayar;
```

Output:

```text
===== LAPORAN PENDAPATAN =====
Total Pendapatan : Rp 12.500.000
```

---

# 10. Non-Functional Requirements

## NFR-01 Performa
- Data dimuat saat program dimulai.
- Operasi pencarian menggunakan iterasi vector.
- Sistem tetap responsif untuk ratusan data.

## NFR-02 Persistensi
Semua perubahan data wajib langsung ditulis ke file.

## NFR-03 Portabilitas
Program dapat dijalankan menggunakan:

- g++
- MinGW
- Visual Studio
- Code::Blocks

## NFR-04 Keandalan
Program tidak boleh crash ketika:

- File kosong
- Data tidak ditemukan
- Input salah
- Nomor kursi tidak valid

---

# 11. Aturan Parsing File

Gunakan delimiter:

```cpp
'|'
```

Contoh:

```cpp
Rute r;
getline(ss, r.idRute, '|');
getline(ss, r.kotaAsal, '|');
getline(ss, r.kotaTujuan, '|');
ss >> r.hargaDasar;
```

---

# 12. Alur Startup Program

```text
Program Start
      |
      v
Load seluruh file .txt
      |
      v
Tampilkan Menu Utama
      |
      v
Login / Registrasi
      |
      v
Masuk Menu Admin atau Pengguna
      |
      v
Operasi CRUD dan Pemesanan
      |
      v
Auto-Save ke File
      |
      v
Logout / Keluar
```

---

# 13. Aturan Bisnis (Business Rules)

BR-01 : Username pengguna harus unik.

BR-02 : ID seluruh entitas digenerate otomatis.

BR-03 : Kursi tidak boleh dipesan lebih dari satu pengguna.

BR-04 : Tiket yang dibatalkan tidak dihitung sebagai pendapatan.

BR-05 : Pembatalan tiket harus mengembalikan status kursi menjadi kosong.

BR-06 : Bus dan rute yang masih dipakai jadwal tidak boleh dihapus.

BR-07 : Kapasitas kursi:
- Eksekutif = 45 kursi
- Ekonomi = 59 kursi

BR-08 : Sistem menggunakan model penyimpanan berbasis file dan tidak menggunakan database SQL.

BR-09 : Setiap perubahan data wajib menggunakan mekanisme auto-save.