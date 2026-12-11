# 01 — Workflow kerja di VS Code

## A. Alur pengembangan

```text
Ekstrak ZIP
   ↓
Open Folder di VS Code
   ↓
Periksa compiler: g++ --version
   ↓
Build (Ctrl+Shift+B / run.bat / ./build.sh)
   ↓
Program berjalan di terminal
   ↓
Pilih data demo atau data kosong
   ↓
Jalankan transaksi dari menu
   ↓
Jalankan Audit MLL-BST (menu 14)
   ↓
Lakukan self-test otomatis (CMake/CTest)
```

## B. Aliran data satu transaksi pemuatan

```text
Input kode kapal + nomor kontainer + isi muatan
                  ↓
        Normalisasi nomor kontainer
                  ↓
     Validasi format dan ISO check digit
                  ↓
       findKapal pada Parent list MLL
                  ↓
       findNodeBST pada registri BST
                  ↓
 Validasi status, ukuran, relasi aktif, kapasitas TEU
                  ↓
         Alokasi ElmKontainer (Child)
                  ↓
       insertFirstKontainer pada kapal
                  ↓
 Update teuTerpakai + totalBeratTon + status BST
                  ↓
      Tampilkan sisa kapasitas kapal
```

Semua prasyarat diperiksa sebelum perubahan pointer dan agregat. Jika validasi
atau alokasi gagal, transaksi ditolak dan struktur tidak diperbarui.

## C. Aliran data pembongkaran

```text
Input kode kapal + nomor kontainer
                  ↓
       Cari Parent dan node BST
                  ↓
 Pastikan status DIMUAT dan kode kapal cocok
                  ↓
       Cari Child pada daftar kapal
                  ↓
    Detach Child dari linked list
                  ↓
    Kurangi TEU dan total berat kapal
                  ↓
      Status BST → DIBONGKAR
                  ↓
       Dealokasi Child, BST tetap ada
```

## D. Aliran tracking lokal

```text
Nomor kontainer
      ↓
Normalisasi + validasi nomor
      ↓
findNodeBST
      ↓
Tampilkan metadata + status + kapal aktif/terakhir
      ↓
Jika DIMUAT: cocokkan record BST dengan Child di MLL
Jika DIBONGKAR: tampilkan kapal terakhir
Jika TERDAFTAR: belum mempunyai relasi kapal
```

Tracking tersebut bukan integrasi real-time. Data eksternal Tracktainer/COSCO
hanya dapat dilihat melalui tautan browser yang dicantumkan oleh aplikasi.

## E. File dan tanggung jawab

| File | Tanggung jawab |
|---|---|
| `include/models.hpp` | Deklarasi `InfoKapal`, `InfoKontainer`, `ElmKapal`, `ElmKontainer`, `ListKapal`, `InfoBST`, `NodeBST`, dan list bantu. |
| `src/mll.cpp` | Operasi MLL-00, insert Parent/Child, pencarian, detach, traversal, cleanup. |
| `src/bst.cpp` | Registri BST, insert/search/delete tiga kasus, traversal, height, balance factor, cleanup. |
| `src/validation.cpp` | Normalisasi teks, format nomor, check digit, konversi TEU. |
| `src/input.cpp` | Pembacaan baris berbatas melalui `std::cin.get` dan validasi format angka. |
| `src/application.cpp` | Menu utama, lifecycle aplikasi, dan dispatch antarfitur. |
| `src/application_ships.cpp` | Registrasi, penghapusan, dan statistik kapal. |
| `src/application_containers.cpp` | Registrasi, muat/bongkar, tracking, dan penghapusan kontainer. |
| `src/application_transactions.cpp` | Transshipment antarkapal. |
| `src/application_reports.cpp` | Laporan berat kapal, rekap pemilik, dan negara. |
| `src/application_bst.cpp` | Menu operasi serta diagnostik BST. |
| `src/application_audit.cpp` | Data demo dan audit konsistensi MLL-BST. |
| `src/application_internal.hpp` | Helper internal lintas translation unit; bukan API publik. |
| `src/main.cpp` | Entry point dan lifecycle `Application`. |
| `tests/self_test.cpp` | Pengujian otomatis ADT, validator, data demo dan audit. |

## F. Workflow debug

1. Build melalui `Ctrl+Shift+B`.
2. Buka tab **Run and Debug**.
3. Pilih `Debug Port Console (GDB)`.
4. Pasang breakpoint di `loadContainerInternal`, `unloadContainerInternal`,
   `transshipment`, atau `runIntegrityAudit`.
5. Tekan `F5`; gunakan terminal eksternal untuk memasukkan data.

Pastikan debugger GDB tersedia pada PATH. Jika tidak, jalankan melalui terminal
terlebih dahulu dan tetap gunakan breakpoint setelah konfigurasi debugger.
