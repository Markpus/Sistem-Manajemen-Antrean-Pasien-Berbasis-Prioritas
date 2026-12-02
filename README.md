# Sistem-Manajemen-Antrean-Pasien-Berbasis-Prioritas
Hasil pengerjaan projek akhir pemrograman kelas PRG 3 oleh kelompok Mr. Iyus.

## Anggota
1. Muhammad Akbar Putra (26/585925/PA/24644)
2. Satria Bintang Pradana (26/577474/PA/24158)
3. Rezvandiar Chevalier Al-Ahza (26/581863/PA/24418)
4. Daffa Pandu Darmawan (26/588727/PA/24826)
5. Muhammad Rafif Ahdan Hilmi (26/576941/PA/24116)

## Penjelasan
Program ini merupakan simulasi sistem antrean pasien klinik yang mengutamakan tingkat darurat pasien dalam proses pemanggilan.

Program menggunakan algoritma **Quick Sort** untuk mengurutkan antrean berdasarkan tingkat darurat, dengan prioritas 3 (kritis), 2 (sedang), dan 1 (ringan). Jika tingkat darurat sama, pasien dengan ID lebih kecil (datang lebih dahulu) akan diprioritaskan.

Pencarian pasien dilakukan menggunakan **Linear Search** berdasarkan ID atau nama. Data pasien disimpan dalam `data_pasien.txt`, sedangkan `id_terakhir.txt` digunakan untuk menyimpan ID terakhir yang telah diberikan agar tidak terjadi penggunaan ulang ID setelah pasien dipanggil dan dihapus.

### Fitur
- Menambahkan data pasien ke dalam antrean.
- Mengurutkan antrean berdasarkan tingkat darurat menggunakan Quick Sort.
- Memprioritaskan pasien dengan ID lebih kecil jika tingkat darurat sama.
- Mencari pasien berdasarkan ID atau nama menggunakan Linear Search.
- Memanggil pasien berdasarkan urutan prioritas.
- Menyimpan dan memperbarui data pasien melalui file teks.
- Mempertahankan ID terakhir agar tidak terjadi duplikasi setelah program dijalankan kembali.

### Subprogram
| Fungsi | Kegunaan |
|---|---|
| `muatData()` | Membaca data pasien dari file dan memuatnya ke dalam antrean. |
| `simpanKeFile()` | Menambahkan data pasien baru ke file. |
| `perbaruiFile()` | Memperbarui isi file setelah ada perubahan antrean. |
| `cekPrioritas()` | Membandingkan prioritas dua pasien berdasarkan tingkat darurat dan ID. |
| `partition()` | Membagi elemen antrean untuk proses Quick Sort. |
| `quickSort()` | Mengurutkan antrean berdasarkan prioritas pasien. |
| `cariPasien()` | Mencari pasien berdasarkan ID atau nama menggunakan Linear Search. |
| `tambahPasien()` | Menerima dan menambahkan data pasien baru. |
| `panggilPasien()` | Memanggil dan menghapus pasien dengan prioritas tertinggi dari antrean. |
