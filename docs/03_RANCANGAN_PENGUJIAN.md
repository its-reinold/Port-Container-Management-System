# 03 — Rancangan dan hasil pengujian

## A. Self-test otomatis

Jalankan:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

Self-test yang disediakan memeriksa:

- Nomor demo laporan lolos format dan check digit.
- Nomor dengan panjang, kategori, atau check digit yang salah ditolak.
- Contoh `CCLU7283610` dari halaman Tracktainer ditolak oleh validator karena
  check digit tidak cocok; `CCLU7283619` dipakai hanya untuk uji aritmetika.
- Konversi 20 kaki → 1 TEU dan 40 kaki → 2 TEU.
- Insert, penolakan duplikasi, search, delete, height/count dan urutan BST.
- Metrik BST pada tree kosong, seimbang, dan tidak seimbang; jumlah node, tinggi, balance factor, serta jumlah node tidak seimbang dihitung konsisten.
- Insert Parent, insert Child, detach Child, delete Parent kosong (awal/tengah/akhir), penolakan delete Parent yang masih memiliki Child, dan cleanup MLL.
- Penolakan penyisipan ulang Parent/Child yang sudah dimiliki struktur lain, pemeriksaan penanda ownership, serta deteksi siklus Parent/Child dengan Floyd cycle detection.
- Validasi ulang agregat seluruh Child pada kapal asal dan tujuan sebelum transshipment; kedua kapal diuji dengan agregat TEU/berat yang sesuai maupun yang sengaja dibuat tidak sesuai pada unit test.
- Preflight ownership MLL sebelum load, unload, dan permanent delete; ownerShip salah, ownerList salah, serta Child cycle harus ditolak sebelum mutasi.
- Load, unload, dan permanent delete melalui application flow harus menolak mismatch TEU/berat Parent dengan Child serta mempertahankan pointer, agregat, status BST, dan node registri.
- Setelah seluruh Child dibongkar/dihapus, TEU dan berat Parent harus tepat 0/0.0; load ulang pada Parent kosong harus berhasil dan audit tetap OK.
- Laporan kapal terberat, rekap negara, dan statistik mengecualikan kapal dengan agregat tidak valid, sedangkan laporan pemilik tetap menghitung seluruh BST.
- Input berat `nan`, `inf`, negatif, trailing text, dan nilai di atas 30,0 ton ditolak; nilai tepat 30,0 ton diterima.
- Akumulasi `0.1 + 0.2` ditampilkan sebagai 0.30 ton; setelah membongkar 0.1 ton, agregat yang tersisa ditampilkan sebagai 0.20 ton dan audit tetap lolos.
- Berat positif sangat kecil (`1e-50`) tetap dipertahankan sebagai `double` dan tidak disempitkan ke `float`.
- Sisa positif `0.00003` ton tetap tercatat dan audit lolos setelah bongkar, transshipment, maupun penghapusan permanen terhadap kontainer lain.
- Akumulasi 500 kontainer berbobot 0.1 ton menghasilkan agregat 50.0 ton dan audit lolos dengan toleransi relatif `double`.
- Variasi kapitalisasi dan spasi pada pemilik/negara dikelompokkan sebagai satu label laporan.
- Ukuran 30 kaki ditolak sebelum prompt berat dan pemilik ditampilkan; ukuran 20 atau 40 kaki baru melanjutkan registrasi.
- Menu 15 menampilkan tautan eksternal tanpa meminta nomor kontainer atau mengklaim tracking real-time.
- Laporan kapal menampilkan pesan khusus saat belum ada muatan aktif.
- Berat positif kecil tidak tercetak menjadi 0.00; perbandingan relatif tidak mengikutsertakan kapal yang lebih ringan sebagai false tie.
- Perbandingan metadata berat Child/BST memakai exact equality karena Child disalin dari record registri.
- Load data demo dan audit konsistensi awal.
- \`testAddShipRejectsHistoricalBstShipCodeReuse()\` menghapus kapal yang masih dirujuk BST, lalu memastikan kode historis ditolak saat pendaftaran ulang.
- \`testMenu5TrackContainer()\` menguji tracking kontainer yang ditemukan dan nomor valid yang tidak ada melalui menu 5.
- \`testMenu10BstOperations()\` menjalankan traversal, minimum/maksimum, diagram/diagnostik, pencarian berhasil/gagal, dan keluar dari sub-menu 10.
- \`testTransshipmentRejectsFullDestinationCapacity()\` memastikan kapasitas tujuan penuh menolak transaksi tanpa mengubah Child, agregat, status/kode BST, dan audit.

## B. Skenario uji manual dari menu

| ID | Langkah | Hasil yang diharapkan |
|---|---|---|
| M-01 | Startup → pilih demo → menu 6 | Tampil 3 kapal dan 6 Child aktif. |
| M-02 | Menu 14 | Audit menunjukkan seluruh invariants OK. |
| M-03 | Menu 5 → `MSKU1234565` | Status `DIMUAT`, kapal `KPL-001`, relasi MLL OK. |
| M-04 | Menu 3 → `KPL-001`, `MSKU1234565` | Ditolak karena sudah DIMUAT; data tidak berubah. |
| M-05 | Menu 4 → `KPL-001`, `MSKU1234565` | Child dilepas, TEU turun 1, berat turun 12.5 ton, BST tetap `DIBONGKAR`. |
| M-06 | Menu 5 → `MSKU1234565` | Status `DIBONGKAR`, kapal terakhir `KPL-001`. |
| M-07 | Menu 8 → `KPL-001` ke `KPL-002` untuk `CMAU1122332` | Kapal tujuan menerima 2 TEU; status tetap `DIMUAT`; audit tetap OK. |
| M-08 | Menu 8 dengan kapal tujuan berkapasitas kurang | Ditolak tanpa perubahan pointer/agregat. |
| M-09 | Menu 7 | Semua kapal/pemilik yang seri maksimum ditampilkan. |
| M-10 | Menu 9 | Berat aktif direkap menurut negara asal kapal. |
| M-11 | Menu 10 → diagram BST | Tree, tinggi, balance factor, dan peringatan imbalance tampil. |
| M-12 | Menu 11 untuk kontainer aktif, lalu konfirmasi | Child dilepas, agregat turun, node BST terhapus permanen. |
| M-13 | Menu 12 untuk kapal ber-Child | Child menjadi `DIBONGKAR`, Parent dihapus, BST dipertahankan. |
| M-14 | Menu 14 setelah transaksi | Tidak ada mismatch MLL–BST maupun agregat. |
| M-15 | Masukkan ukuran selain 20/40 | Ditolak. |
| M-16 | Masukkan nomor dengan check digit salah | Registrasi/pencarian ditolak sebelum mutasi struktur. |
| M-17 | Masukkan berat `30.1` atau `999999.9` ton | Ditolak; batas simulasi adalah 30,0 ton per kontainer. |
| M-18 | Muat kontainer 0.1 dan 0.2 ton, audit, lalu bongkar 0.1 ton | Agregat tampil 0.30 ton lalu 0.20 ton; audit tetap OK. |
| M-19 | Muat kontainer 0.00002 dan 0.00003 ton, lalu bongkar kontainer pertama | Sisa 0.00003 ton tidak dihapus; audit tetap OK. |
| M-20 | Muat dua kontainer kecil, lalu transshipment atau delete permanen salah satunya | Berat positif sisa tetap terpelihara dan audit tetap OK. |
| M-21 | Muat 500 kontainer berbobot 0.1 ton | Agregat hasil traversal 50.0 ton sesuai metadata kapal; audit OK. |
| M-22 | Tambah kapal dengan negara `Indonesia`, `indonesia`, dan `INDONESIA`, lalu menu 9 | Ketiganya masuk satu baris rekap negara. |
| M-23 | Daftarkan kontainer dengan variasi `PT Samudra`, `pt samudra`, dan spasi ganda, lalu menu 7 | Variasi penulisan dihitung sebagai satu entitas pemilik; label bersih pertama ditampilkan. |
| M-24 | Menu 15 | Tautan Tracktainer/COSCO ditampilkan; tidak ada prompt nomor kontainer atau request API. |
| RT-E2E-01 | Load dengan total berat Parent mismatch | Ditolak sebelum insert; pointer Child, TEU, berat tersimpan, dan status BST tetap. |
| RT-E2E-02 | Load dengan TEU Parent mismatch | Ditolak sebelum insert; semua snapshot tetap. |
| RT-E2E-03 | Unload dengan total berat Parent mismatch | Ditolak sebelum detach; Child dan registri tetap. |
| RT-E2E-04 | Unload dengan TEU Parent mismatch | Ditolak sebelum detach; semua snapshot tetap. |
| RT-E2E-05 | Permanent delete dengan berat Parent mismatch | Ditolak; Child dan node BST tetap ada. |
| RT-E2E-06 | Permanent delete dengan TEU Parent mismatch | Ditolak; Child dan node BST tetap ada. |
| RT-E2E-07 | Load, unload, lalu load ulang pada keadaan konsisten | Operasi berhasil dan audit menu 14 OK. |
| RT-E2E-08 | Permanent delete pada keadaan konsisten | Child/registri terhapus sesuai status dan audit menu 14 OK. |
| RT-RECOVERY | Agregat rusak, transaksi ditolak, agregat dipulihkan, transaksi diulang | Penolakan atomik, operasi ulang berhasil, audit OK. |
| RT-ZERO-SNAP | Load seluruh Child, unload sampai Parent kosong, lalu load ulang | TEU = 0 dan berat = 0.0 secara eksak sebelum load ulang; audit OK. |
| RT-OWNERSHIP | Uji ownerShip, ownerList, dan Child cycle untuk load/unload/permanent delete | Ketiganya ditolak sebelum mutasi; pointer dipulihkan sebelum cleanup. |
| M-25 | Self-test `deleteKapal` | Parent kosong pertama/tengah/terakhir dapat dihapus; Parent dengan Child ditolak. |

## C. Smoke test yang dijalankan saat pembuatan

Skenario terminal otomatis yang dieksekusi:

1. Startup dengan data demo.
2. Jalankan audit awal.
3. Lacak `MSKU1234565` dan verifikasi relasi MLL.
4. Pindahkan `CMAU1122332` dari `KPL-001` ke `KPL-002`.
5. Jalankan audit ulang.
6. Tampilkan seluruh Parent/Child.
7. Tampilkan dua laporan wajib.
8. Tampilkan menu analisis BST.
9. Keluar dan bersihkan memori.

Hasil smoke test: data demo berhasil dimuat, audit awal dan akhir lolos,
tracking relasi MLL berhasil, transshipment berhasil, dua laporan dapat
ditampilkan, dan program keluar melalui cleanup.

## D. Catatan untuk bukti Tahap 2

Untuk bukti pengujian laporan, jalankan setiap ID manual, screenshot input,
output dan hasil audit, lalu masukkan ke tabel hasil uji aktual. Jangan mengubah
kolom hasil yang diharapkan menjadi hasil aktual sebelum skenario benar-benar
dijalankan di komputer sendiri.
