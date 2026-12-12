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
    Hitung ulang TEU/berat dari Child
    melalui recomputeShipAggregates(*ship)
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
| `include/models.hpp` | Deklarasi tipe data MLL/BST; `ElmKapal::ownerList` dan `ElmKontainer::ownerShip` adalah penanda ownership non-owning untuk guard ADT. |
| `src/mll.cpp` | Operasi MLL-00, guard ownership saat insert, deteksi siklus Floyd, pencarian, detach, traversal, cleanup. |
| `src/bst.cpp` | Registri BST, insert/search/delete tiga kasus, traversal, metrik height/count satu post-order pass, balance factor, cleanup. |
| `src/validation.cpp` | Normalisasi teks, format nomor, check digit, konversi TEU. |
| `src/input.cpp` | Pembacaan baris berbatas melalui `std::cin.get` dan validasi format angka. |
| `src/application.cpp` | Menu utama, lifecycle aplikasi, dan dispatch antarfitur. |
| `src/application_ships.cpp` | Registrasi, penghapusan, dan statistik kapal. |
| `src/application_containers.cpp` | Registrasi, muat/bongkar, tracking, dan penghapusan kontainer. |
| `src/application_transactions.cpp` | Transshipment antarkapal; hitung ulang agregat Child seluruh kapal asal dan tujuan sebelum detach/mutasi. |
| `src/application_reports.cpp` | Laporan berat kapal, rekap pemilik, dan negara. |
| `src/application_bst.cpp` | Menu operasi serta diagnostik BST. |
| `src/application_audit.cpp` | Data demo dan audit konsistensi MLL-BST. |
| `src/application_internal.hpp` | Helper internal lintas translation unit; bukan API publik. |
| `src/main.cpp` | Entry point dan lifecycle `Application`. |
| `tests/self_test.cpp` | Pengujian otomatis ADT, validator, data demo dan audit. |

## F. Workflow debug

1. Build melalui `Ctrl+Shift+B`.
2. Buka tab **Run and Debug**.
3. Pilih konfigurasi sesuai generator:
   - `Debug Port Console (GDB)` untuk single-config di `build/`;
   - `Debug Port Console (GDB, Multi-Config)` untuk GDB/MinGW atau LLDB dengan output `build/Debug/`;
   - `Debug Port Console (MSVC Multi-Config)` untuk Visual Studio/MSVC dengan output `build/Debug/port_console.exe`.
4. Pasang breakpoint di `loadContainerInternal`, `unloadContainerInternal`,
   `transshipment`, atau `runIntegrityAudit`.
5. Tekan `F5`; gunakan terminal eksternal untuk memasukkan data.

Task `Run Port Console` memilih executable yang ada di `build/Debug/` terlebih
dahulu, kemudian fallback ke `build/`. Task `Build Port Console (Debug Config)`
menjalankan `cmake --build --config Debug`, yang dapat dipakai pada generator
single-config maupun multi-config. Pastikan debugger yang dipilih tersedia pada
PATH; GDB/LLDB dan MSVC debugger memakai konfigurasi launch yang berbeda.
