# 04 — Rujukan dan batas penerapannya

## 1. Laporan rancangan sebagai spesifikasi utama

Struktur Parent–Child, field, status kontainer, aturan TEU, operasi MLL/BST,
fitur khusus, menu, dan batas penyimpanan mengikuti laporan Tubes yang diberikan.
Implementasi tidak mengganti BST menjadi AVL atau mengubah relasi MLL-00.

## 2. Byte-Sized Algorithms — balanced trees

Rujukan yang diberikan:

https://byte-sized-algorithms.vercel.app/#/balanced-trees/1

Rute ini dipakai sebagai bacaan konseptual untuk memahami alasan pohon pencarian
perlu dianalisis ketika bentuknya terlalu miring. Integrasi kode tidak menyalin
rotasi balanced tree ke ADT utama. Program hanya menghitung tinggi dan balance
factor sebagai diagnostik, karena rancangan laporan menetapkan BST biasa tanpa jaminan self-balancing.

Catatan akses: halaman ini adalah aplikasi web berbasis JavaScript; pembaca
teks otomatis hanya dapat memastikan judul aplikasi/root, bukan menginspeksi
seluruh state interaktif pada fragment `#/balanced-trees/1`. Oleh karena itu
implementasi tidak mengklaim mereproduksi animasi atau seluruh materi privat/
interaktif dari halaman tersebut.

## 3. Tracktainer — COSCO container tracking

Rujukan yang diberikan:

https://tracktainer.com/id/cosco-container-tracking

Halaman yang dibaca menjelaskan pencarian eksternal dengan nomor kontainer,
Bill of Lading, atau nomor booking; menampilkan status milestone seperti gate-in,
loaded, departed, transshipment, discharged, dan gate-out; serta menyebut ETA,
detail kapal, posisi kapal dan peringatan keterlambatan. Halaman itu juga
mencantumkan beberapa prefiks COSCO seperti CCLU, CSNU, CBHU, CSLU, BSDU, dan
LZTU.

Yang diterapkan pada console lokal hanyalah:

- Pencarian berdasarkan nomor kontainer melalui BST lokal.
- Tampilan status internal `TERDAFTAR`, `DIMUAT`, atau `DIBONGKAR`.
- Pengecekan apakah `DIMUAT` cocok dengan Parent–Child di MLL.
- Penanda prefiks COSCO yang bersifat heuristik dan tautan ke halaman eksternal.

Yang tidak diterapkan adalah request API, autentikasi Tracktainer, pencarian BL/
booking, sinkronisasi event carrier, ETA AI, posisi GPS/AIS, peta langsung,
notifikasi, atau status depot empty return. Halaman referensi menautkan dokumentasi
API, tetapi proyek ini tidak dibekali kredensial maupun kontrak API yang
terverifikasi; karena itu tidak ada koneksi API yang dibuat-buat.

## 4. Validasi check digit ISO 6346

Rujukan standar:

- ISO 6346:2026, halaman standar ISO: https://www.iso.org/standard/6346
- Annex A ISO 6346 (metode numerical equivalent, bobot `2^0`–`2^9`, modulus 11).

Validator menerapkan alur perhitungan check digit: konversi huruf ke nilai
numerik ISO, kalikan sepuluh posisi pertama dengan bobot pangkat dua 1 sampai
512, jumlahkan, lalu gunakan sisa pembagian 11; sisa 10 dipetakan menjadi 0.
Pemeriksaan ini hanya mengecek struktur dan digit, bukan status pendaftaran
kode pemilik pada otoritas registrasi.

**Perbedaan contoh Tracktainer:** halaman menampilkan `CCLU7283610` sebagai
contoh input. Dengan perhitungan check digit ISO pada validator lokal,
sepuluh karakter pertamanya menghasilkan check digit `9`, bukan `0`. Karena
validitas aritmetis menjadi aturan registrasi lokal, contoh halaman itu tidak
lolos pemeriksaan. String `CCLU7283619` hanya contoh uji check digit; bukan
klaim bahwa nomor tersebut terdaftar atau sedang digunakan oleh COSCO.
