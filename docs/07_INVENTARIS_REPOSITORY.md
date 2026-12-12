# 07 — Inventaris repository pada commit referensi

## 1. Snapshot yang dihitung

Dokumen ini mencatat hitungan struktur repository pada baseline audit yang digunakan untuk remediasi:

- Repository: `its-reinold/Port-Container-Management-System`
- Branch referensi: `main`
- Commit referensi: `1fd7839e9f64a792e546e8511274cac5d183c4f4`
- Tanggal commit: 12 Desember 2026 (UTC)

Tree Git rekursif pada commit tersebut berisi **66 entri**: **58 entri blob (file reguler)** dan **8 entri tree (direktori)**. Angka 66 adalah jumlah seluruh entri Git tree, bukan jumlah file.

Hitungan ini berasal dari objek tree Git pada commit referensi, bukan dari jumlah file yang berubah dalam pull request, jumlah baris source, atau jumlah file pada arsip ZIP audit sebelumnya.

## 2. Batas hitungan

- File reguler dihitung dari entri tree bertipe `blob`.
- Direktori dihitung dari entri tree bertipe `tree`.
- Commit baseline memiliki 58 file reguler + 8 direktori = 66 entri tree.
- Dokumen ini ditambahkan setelah baseline untuk mengisi nomor dokumentasi 07. Karena itu, pada branch remediasi yang memuat dokumen ini, jumlah file reguler bertambah satu dan jumlah entri tree juga bertambah satu; hitungan aktual branch harus diperiksa pada tree SHA branch tersebut.
- Perubahan file yang sudah ada pada PR tidak menambah jumlah entri tree. Penambahan atau penghapusan file baru mengubah hitungan.

Pada pemeriksaan tree SHA branch remediasi `fix/mll-ownership-integrity-20261212` di commit `3365fcf7fcda98a6e4ece8e0b69fbbb1b4b1f90d`, hasilnya **67 entri**: **59 blob (file)** dan **8 tree (direktori)**, dengan `truncated = false`. Perbedaan dari baseline adalah satu file `docs/07_INVENTARIS_REPOSITORY.md`; tidak ada direktori baru.

## 3. Penomoran dokumentasi

Pada commit referensi, dokumentasi bernomor yang tersedia adalah:

`01`, `02`, `03`, `04`, `05`, `06`, kemudian `08`, `09`, `10`, `11`, dan `12`.

Tidak terdapat file `docs/07_*` pada baseline. Dokumen inventaris ini menggunakan nomor 07 agar indeks dokumentasi berurutan tanpa mengubah nama atau referensi dokumen 08–12 yang sudah ada.

## 4. Perbedaan dengan angka pada audit arsip terdahulu

Angka 50 dan 57 file yang disebut pada `docs/10_AUDIT_KEAMANAN_PRA_UPLOAD.md` adalah hitungan paket/arsip pada tahap audit sebelumnya. Angka pada `docs/12_CATATAN_RIWAYAT_PENGEMBANGAN.md` merujuk statistik file yang berubah pada commit historis. Keduanya bukan hitungan tree pada commit referensi di atas, sehingga tidak diganti atau dijumlahkan dengan angka 58/66.

## 5. Cara mengulang pemeriksaan

Untuk memeriksa snapshot pada commit tertentu, gunakan endpoint Git Trees API dengan parameter `recursive=1`, lalu hitung:

- jumlah item dengan `type = blob`;
- jumlah item dengan `type = tree`;
- jumlah seluruh item yang dikembalikan.

Pastikan `truncated = false`; bila tree response terpotong, hitungan tidak boleh dianggap lengkap.
