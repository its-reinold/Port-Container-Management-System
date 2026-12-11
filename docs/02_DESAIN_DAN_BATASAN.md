# 02 — Desain struktur data dan batas implementasi

## 1. MLL-00: Kapal sebagai Parent, kontainer aktif sebagai Child

- `ListKapal.first` dan `ListKapal.last` menunjuk Parent pertama dan terakhir.
- `ElmKapal` menyimpan `InfoKapal`, pointer `next`, dan pointer `firstKontainer`.
- `ElmKontainer` menyimpan `InfoKontainer` dan pointer `next`.
- Parent disisipkan dengan `insertLastKapal`.
- Child disisipkan dengan `insertFirstKontainer`.
- Child tidak memiliki pointer `last`; penghapusan pertama/tengah/terakhir dilakukan dengan memperbarui `firstKontainer` atau `previous->next`.

## 2. BST: registri dan pelacakan nomor kontainer

Key BST adalah string `nomorKontainer`, dinormalisasi ke huruf kapital. Perbandingan leksikografis menentukan subtree kiri dan kanan. Duplikasi key selalu ditolak karena nomor kontainer merupakan identitas unik pada sistem ini.

Satu node BST tetap dipertahankan selama kontainer berstatus `DIBONGKAR`. Pemuatan ulang memperbarui status dan `kodeKapal` pada node yang sama. Penghapusan permanen adalah operasi yang menghapus registri BST.

## 3. Status

| Status | Arti | Child MLL |
|---|---|---|
| `TERDAFTAR` | Sudah masuk registri, belum dimuat | Tidak ada |
| `DIMUAT` | Sedang terhubung ke tepat satu kapal | Tepat satu |
| `DIBONGKAR` | Child sudah dilepas; kode kapal terakhir dipertahankan | Tidak ada |

## 4. Empat fitur utama sesuai spesifikasi laporan

1. `muatKontainer`: validasi kapal, registri, status, isi muatan, ukuran, relasi, dan kapasitas TEU; alokasikan Child dan update metadata setelah insert sukses.
2. `bongkarKontainer`: validasi Parent/Child/BST, detach Child, kurangi agregat, set status `DIBONGKAR`, dan dealokasi Child.
3. `lacakKontainer`: cari metadata menggunakan BST, tampilkan status dan kapal aktif/terakhir, serta periksa relasi MLL jika status `DIMUAT`.
4. `laporanKapalTerberatDanPemilikTerbanyak`: cari kapal dengan total berat aktif maksimum dan semua pemilik yang memiliki jumlah node registri tertinggi.

Fitur tambahan: transshipment, rekap negara, delete permanen, delete kapal dengan auto-unload, statistik MLL, dan audit integritas.

## 5. Peran BST biasa dan analisis balanced tree

Rancangan laporan menggunakan BST biasa dan menyebutkan bahwa implementasinya tidak menjamin self-balancing. Karena itu aplikasi tidak menjalankan rotasi AVL atau Red-Black. Menu BST menampilkan diagram pohon, tinggi, dan balance factor `tinggi(kiri) - tinggi(kanan)`. Node dengan `|BF| > 1` dihitung sebagai sinyal ketidakseimbangan lokal.

Biaya operasi search/insert/delete mengikuti tinggi pohon `h`: `O(h)`. Bila urutan input membuat rantai, `h` dapat mendekati jumlah node dan biaya terburuk menjadi `O(n)`. Diagnostik ini bukan mekanisme perbaikan otomatis.

## 6. Validasi transaksi dan invariants

Menu audit memeriksa:

- `first`/`last` pada ListKapal.
- Keunikan kode Parent.
- Keabsahan ukuran Child dan nomor kontainer.
- Setiap Child harus mempunyai satu node BST yang `DIMUAT`, dengan kode kapal, ukuran, berat, dan pemilik yang cocok.
- Setiap nomor pada MLL harus muncul tepat satu kali.
- Node BST berstatus `TERDAFTAR` atau `DIBONGKAR` tidak boleh mempunyai Child.
- Jumlah TEU dan total berat Parent harus sama dengan hasil traversal Child.
- Jumlah TEU tidak boleh melebihi kapasitas kapal.
- Urutan key BST harus tetap valid.

## 7. Defensive input dan batas aplikasi

Batas ini adalah guard teknis proyek, bukan ketentuan standar pelabuhan:

- Maksimal 500 Parent kapal dan 500 node registri kontainer. Batas tersebut juga mengendalikan kedalaman rekursi BST pada kasus input terurut.
- Kode kapal 3–20 karakter, huruf A–Z, digit, dan tanda hubung; karakter pertama huruf.
- Panjang input dibatasi; karakter kontrol terminal ASCII ditolak.
- Berat kontainer dan agregat berat kapal menggunakan `double` dari input hingga penyimpanan MLL/BST dan laporan. Berat satu kontainer harus finite, positif, dan maksimal 30,0 ton sebagai batas simulasi edukatif (bukan batas legal/operasional pelabuhan).
- Ukuran harus tepat 20 atau 40 kaki.
- Kapasitas kapal harus positif.

## 8. Batas implementasi

- Data hanya hidup selama program berjalan.
- `isiMuatan` berada pada Child, bukan pada `InfoBST`; sesudah bongkar, uraian muatan tidak disimpan untuk tracking.
- Aplikasi tidak menyimpan event historis eksternal, Bill of Lading, booking, ETA, IMO/voyage, posisi GPS/AIS, gate-in/gate-out, empty return, atau alert.
- Pengenalan prefix COSCO bersifat heuristik untuk membantu mengarahkan pengguna ke halaman eksternal; tidak membuktikan kepemilikan kontainer.
- Tidak ada autentikasi, otorisasi, database, backup, atau multi-user.

Baca `docs/08_SECURITY_AND_THREAT_MODEL.md` untuk model keamanan dan batas penggunaan.


## Pemisahan Modul Implementasi

Implementasi alur aplikasi dipisahkan ke beberapa translation unit sesuai tanggung jawab: controller/menu, operasi kapal, operasi kontainer, transshipment, pelaporan, menu BST, dan audit integritas. Helper lintas modul ditempatkan pada `src/application_internal.hpp` dan tetap bersifat internal; antarmuka publik aplikasi tetap berada pada `include/application.hpp`. Pemisahan ini mengurangi ukuran file controller tanpa mengubah model MLL-00 maupun aturan BST.
