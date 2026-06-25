# Perubahan Fitur - Menu Kelola Jadwal (Admin)

## Tujuan
Meningkatkan kemudahan penggunaan dan kelengkapan fitur pada **Menu Admin → Kelola Jadwal**, khususnya pada proses **Tambah Jadwal** dan **Hapus Jadwal**.

---

## 1. Menampilkan Data Referensi Sebelum Input Jadwal

Sebelum admin memasukkan `ID Bus` dan `ID Rute`, program harus menampilkan daftar bus dan rute yang sudah terdaftar agar admin tidak perlu mengingat ID secara manual.

### Contoh Tampilan

```text
=== Bus Terdaftar ===
BUS01 - PO Haryanto (Eksekutif)
BUS02 - Sinar Jaya (Ekonomi)

=== Rute Terdaftar ===
RTE01 - Banyuwangi > Surabaya
RTE02 - Jakarta > Bandung
```

Setelah daftar ditampilkan:

```text
Masukkan ID Bus   :
Masukkan ID Rute  :
```

---

## 2. Validasi Input Hari

Field `Hari` hanya boleh menerima salah satu nilai berikut:

- Senin
- Selasa
- Rabu
- Kamis
- Jumat
- Sabtu
- Minggu

### Jika Input Tidak Valid

Tampilkan pesan:

```text
Masukkan Hari yang valid!
Contoh: Senin, Selasa, Rabu, Kamis, Jumat, Sabtu, atau Minggu.
```

### Ketentuan

- Program hanya mengulang input **Hari**.
- Proses tambah jadwal tidak diulang dari awal.
- Nilai input sebelumnya tetap dipertahankan.

### Contoh

```text
Masukkan Hari : ABC

Masukkan Hari yang valid!
Contoh: Senin, Selasa, Rabu, Kamis, Jumat, Sabtu, atau Minggu.

Masukkan Hari :
```

---

## 3. Validasi Format Tanggal

Field `Tanggal` wajib menggunakan format:

```text
YYYY-MM-DD
```

Contoh:

```text
2026-07-01
```

### Validasi Minimal

- Panjang string = 10 karakter
- Karakter ke-5 dan ke-8 harus `-`
- Tahun, bulan, dan tanggal berupa angka

### Jika Format Salah

Tampilkan pesan:

```text
Masukkan Tanggal sesuai dengan format (YYYY-MM-DD)!
Contoh: 2026-07-01
```

### Ketentuan

- Program hanya mengulang input **Tanggal**.
- Proses tambah jadwal tidak diulang dari awal.
- Nilai input sebelumnya tetap dipertahankan.

---

## 4. Validasi Format Jam

Field `Jam` wajib menggunakan format:

```text
HH:MM
```

Contoh:

```text
08:00
14:30
21:45
```

### Validasi Minimal

- Panjang string = 5 karakter
- Karakter ke-3 harus `:`
- Jam dan menit berupa angka

### Jika Format Salah

Tampilkan pesan:

```text
Masukkan Jam sesuai dengan format (HH:MM)!
Contoh: 08:00 atau 14:30
```

### Ketentuan

- Program hanya mengulang input **Jam**.
- Proses tambah jadwal tidak diulang dari awal.
- Nilai input sebelumnya tetap dipertahankan.

---

## 5. Tambahkan Fitur Hapus Jadwal

Sistem saat ini dapat menambah jadwal tetapi belum dapat menghapus jadwal. Untuk memenuhi kebutuhan CRUD, tambahkan fitur **Hapus Jadwal**.

### Struktur Menu

```text
===== Kelola Jadwal =====
1. Lihat Jadwal
2. Tambah Jadwal
3. Hapus Jadwal
4. Kembali
```

### Alur Hapus Jadwal

1. Tampilkan seluruh jadwal yang tersedia.
2. Minta admin memasukkan `ID Jadwal`.
3. Validasi bahwa `ID Jadwal` benar-benar ada.
4. Jika ditemukan:
   - Hapus data jadwal dari `jadwal.txt`.
   - Perbarui `vector<Jadwal>`.
   - Simpan perubahan ke file (auto-save).

### Jika ID Tidak Ditemukan

```text
ID Jadwal tidak ditemukan!
```

### Jika Berhasil

```text
Jadwal berhasil dihapus.
```

---

## Ketentuan Implementasi

- Pertahankan arsitektur program yang sudah ada.
- Gunakan `std::vector` sebagai penyimpanan data di memori.
- Gunakan mekanisme **auto-save** setelah data berubah.
- Hindari penggunaan `goto`.
- Gunakan perulangan (`while` atau `do-while`) agar pengguna hanya mengulang input yang salah.

### Rekomendasi Fungsi

```cpp
bool isValidHari(const string& hari);
bool isValidTanggal(const string& tanggal);
bool isValidJam(const string& jam);

void tampilkanBusTerdaftar();
void tampilkanRuteTerdaftar();
void hapusJadwal();
```
