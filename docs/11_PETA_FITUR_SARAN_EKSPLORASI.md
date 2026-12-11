# 11 — Peta fitur, saran pengembangan, dan eksplorasi

Dokumen ini memetakan menu yang benar-benar tersedia pada aplikasi agar fungsi inti, fungsi pendukung, bahan eksplorasi, serta tautan eksternal tidak tercampur. Klasifikasi ini menjelaskan rancangan proyek; penetapan fitur wajib untuk penilaian tetap mengikuti instruksi tugas resmi.

## 1. Pemetaan 15 menu

| Menu | Kategori | Fungsi yang dijalankan | Batas / catatan |
|---:|---|---|---|
| 1 | Input pendukung | Menambahkan Parent kapal ke MLL-00 | Memvalidasi kode, nama, negara, dan kapasitas |
| 2 | Input pendukung | Mendaftarkan kontainer ke BST | Memvalidasi nomor, ukuran 20/40 kaki, berat, dan pemilik |
| 3 | Fitur inti — transaksi | Memuat kontainer dari registri ke kapal | Membuat Child dan mengubah status BST menjadi `DIMUAT` |
| 4 | Fitur inti — transaksi | Membongkar kontainer dari kapal | Melepas Child dan mempertahankan node BST berstatus `DIBONGKAR` |
| 5 | Fitur inti — tracking lokal | Melacak nomor kontainer melalui BST | Menampilkan status dan memverifikasi relasi MLL jika sedang dimuat |
| 6 | Tampilan pendukung | Menampilkan kapal dan Child aktif | Menampilkan kapasitas, TEU, berat, dan data muatan aktif |
| 7 | Fitur inti — laporan | Menampilkan kapal dengan berat aktif terbesar dan pemilik dengan registrasi terbanyak | Laporan pemilik menghitung seluruh status registri BST |
| 8 | Fitur tambahan | Memindahkan kontainer antarkapal (transshipment) | Memvalidasi kapal asal/tujuan, status, TEU, dan agregat |
| 9 | Fitur tambahan — rekap | Merekap jumlah kapal dan berat aktif menurut negara asal | Pengelompokan tidak membedakan kapitalisasi ASCII |
| 10 | Eksplorasi BST | Menampilkan operasi, traversal, tinggi, dan balance factor BST | Diagnostik; tidak melakukan rotasi AVL |
| 11 | Fitur tambahan | Menghapus registri kontainer secara permanen | Jika sedang dimuat, Child dilepas lebih dahulu dengan validasi |
| 12 | Fitur tambahan | Menghapus kapal dengan kebijakan auto-unload | Metadata BST dipertahankan sebagai `DIBONGKAR` |
| 13 | Eksplorasi MLL | Menampilkan statistik Parent, Child, TEU, berat, dan jumlah node BST | Membantu memeriksa ukuran data aktif |
| 14 | Audit integritas | Memeriksa invariants MLL–BST dan agregat | Menampilkan hasil audit struktur/data |
| 15 | Referensi eksternal | Menampilkan tautan Tracktainer/COSCO untuk dibuka manual | Bukan tracking API; tidak mengambil data real-time |

## 2. Empat fitur inti yang dijelaskan dalam desain

Empat operasi inti yang dijelaskan dalam `docs/02_DESAIN_DAN_BATASAN.md` adalah:

1. Muat kontainer.
2. Bongkar kontainer.
3. Lacak kontainer melalui registri lokal.
4. Laporan kapal dengan berat muatan aktif terbesar dan pemilik dengan jumlah registrasi terbanyak.

Menu 1 dan 2 menyediakan data yang dibutuhkan untuk menjalankan transaksi. Menu 6 menampilkan hasil pengelolaan. Menu 8, 9, 11, dan 12 memperluas operasi. Menu 10, 13, dan 14 membantu eksplorasi serta pemeriksaan struktur. Menu 15 hanya menyediakan rujukan eksternal.

## 3. Saran pengembangan — belum diimplementasikan

Saran berikut merupakan kemungkinan pengembangan, bukan klaim fitur yang sudah tersedia:

| Saran | Manfaat | Hal yang harus dirancang |
|---|---|---|
| Persistensi data ke JSON/CSV | Data tidak hilang setelah program ditutup | Format skema, validasi saat load, file rusak/parsial, dan penyimpanan atomik |
| Riwayat transaksi | Perubahan muat, bongkar, dan transshipment dapat ditelusuri | ID kejadian, urutan waktu, data sebelum/sesudah, dan kebijakan retensi |
| Ekspor laporan | Hasil rekap dapat disimpan untuk pemeriksaan | Format keluaran, konsistensi angka, dan penanganan kegagalan tulis |
| Pengujian per modul | Kegagalan lebih mudah dilokalisasi | Memisahkan pengujian MLL, BST, validasi, transaksi, dan laporan |
| Integrasi carrier eksternal | Informasi dapat berasal dari penyedia pelacakan | API resmi, autentikasi, izin penggunaan, rate limit, dan penanganan data tidak tersedia |
| Penyeimbangan pohon | Search/insert/delete dapat lebih stabil untuk data besar | AVL/Red-Black hanya dipertimbangkan bila spesifikasi tugas mengizinkan perubahan dari BST biasa |

## 4. Bahan eksplorasi yang dapat didemonstrasikan

**Eksplorasi MLL-00:** tunjukkan satu Parent dengan beberapa Child, proses muat/bongkar, perubahan pointer kepala Child, serta penghapusan Parent yang hanya diizinkan setelah seluruh Child dilepas.

**Eksplorasi BST:** masukkan key dalam urutan berbeda, tampilkan traversal, tinggi, dan balance factor. Bandingkan bentuk relatif seimbang dengan bentuk miring. Jelaskan bahwa BST biasa memiliki biaya operasi `O(h)` dan dapat memburuk menjadi `O(n)` saat tinggi mendekati jumlah node.

**Eksplorasi list bantu:** daftarkan nama pemilik dan negara dengan variasi kapitalisasi atau spasi. Tunjukkan bahwa laporan mengelompokkannya sebagai satu label, sementara tampilan mempertahankan label bersih pertama yang ditemukan.

## 5. Batas antara implementasi dan rekomendasi

- Semua menu 1–15 pada tabel merupakan menu yang tersedia pada kode aplikasi.
- Saran pada bagian 3 belum menjadi fitur dan tidak boleh dipresentasikan sebagai implementasi aktif.
- Eksplorasi pada bagian 4 menggunakan diagnostik yang memang tersedia pada program.
- Menu 15 tidak menyambung ke API Tracktainer/COSCO. Pengguna membuka tautan secara manual.
