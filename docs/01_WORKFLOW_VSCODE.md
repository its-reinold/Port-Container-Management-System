# 01 — Workflow kerja di VS Code

## A. Persiapan compiler dan workspace

Repository mendukung C++17 melalui GCC/MinGW, Clang, atau MSVC. Pilih satu compiler untuk satu folder build; jangan mencampur cache CMake dari compiler berbeda.

### Windows dengan MSVC

1. Install Visual Studio Build Tools 2022.
2. Pada installer pilih workload **Desktop development with C++**.
3. Pastikan komponen MSVC v143, Windows 10/11 SDK, dan CMake tools tersedia.
4. Install CMake dan Visual Studio Code, lalu pasang ekstensi Microsoft C/C++ dan CMake Tools.
5. Buka **Developer PowerShell for VS 2022** (x64) dari Start Menu.
6. Pindah ke folder root repository, lalu jalankan `code .` untuk membuka VS Code dengan environment compiler dan SDK yang benar.

Untuk mengunci generator Visual Studio 2022 pada konfigurasi pertama:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DPORT_WARNINGS_AS_ERRORS=ON
cmake --build build --config Debug --parallel 2
ctest --test-dir build --build-config Debug --output-on-failure
```

Skrip `build.bat`, `run.bat`, dan `test.bat` juga mendukung output CMake multi-config. Untuk berpindah dari MinGW ke MSVC atau sebaliknya, hapus folder `build/` terlebih dahulu agar cache generator lama tidak dipakai kembali.

### Windows dengan MinGW-w64

Pastikan `g++`, `gdb`, dan `cmake` tersedia pada PATH. Jalankan `run.bat` untuk build dan menjalankan console, atau `test.bat` untuk self-test.

### Linux / macOS

Pastikan GCC atau Clang serta CMake tersedia pada PATH. Skrip `build.sh`, `run.sh`, `test.sh`, dan `sanitizer.sh` dapat digunakan langsung dari terminal.

## B. Alur pengembangan

```text
Open Folder di VS Code
   ↓
Pastikan compiler dan CMake tersedia
   ↓
Build (Ctrl+Shift+B / build.bat / ./build.sh)
   ↓
Run Console (Run Task / run.bat / ./run.sh)
   ↓
Pilih data demo atau data kosong
   ↓
Jalankan transaksi dari menu
   ↓
Jalankan Audit MLL-BST (menu 14)
   ↓
Lakukan self-test otomatis (CMake/CTest)
```

## C. Aliran data satu transaksi pemuatan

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

Semua prasyarat diperiksa sebelum perubahan pointer dan agregat. Jika validasi atau alokasi gagal, transaksi ditolak dan struktur tidak diperbarui.

## D. Aliran data pembongkaran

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

## E. Aliran tracking lokal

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

Tracking tersebut bukan integrasi real-time. Data eksternal Tracktainer/COSCO hanya dapat dilihat melalui tautan browser yang dicantumkan oleh aplikasi.

## F. File dan tanggung jawab

| File | Tanggung jawab |
|---|---|
| `include/models.hpp` | Deklarasi model Parent, Child, BST, dan list bantu. |
| `src/mll.cpp` | Operasi MLL-00, insert Parent/Child, pencarian, detach, delete Parent, traversal, cleanup. |
| `src/bst.cpp` | Registri BST, insert/search/delete tiga kasus, traversal, height, balance factor, cleanup. |
| `src/validation.cpp` | Normalisasi teks, format nomor, check digit, konversi TEU. |
| `src/input.cpp` | Pembacaan baris berbatas dan validasi format angka. |
| `src/application.cpp` | Menu utama, lifecycle aplikasi, dan dispatch antarfitur. |
| `src/application_ships.cpp` | Registrasi, penghapusan, dan statistik kapal. |
| `src/application_containers.cpp` | Registrasi, muat/bongkar, tracking, dan penghapusan kontainer. |
| `src/application_transactions.cpp` | Transshipment antarkapal. |
| `src/application_reports.cpp` | Laporan berat kapal, rekap pemilik, dan negara. |
| `src/application_bst.cpp` | Menu operasi serta diagnostik BST. |
| `src/application_audit.cpp` | Data demo dan audit konsistensi MLL-BST. |
| `src/application_internal.hpp` | Helper internal lintas translation unit; bukan API publik. |
| `src/main.cpp` | Entry point dan lifecycle `Application`. |
| `tests/self_test.cpp` | Pengujian otomatis ADT, validator, data demo, dan audit. |

## G. Task VS Code

Konfigurasi workspace menyediakan tiga task:

- **Build Port Console** — menjalankan `build.sh` atau `build.bat`.
- **Run Port Console** — menjalankan `run.sh` atau `run.bat` setelah build.
- **Run Self Tests** — menjalankan `test.sh` atau `test.bat`.

Pada Windows, task Run memanggil `run.bat`; skrip tersebut mendeteksi executable di `build\port_console.exe` atau `build\Debug\port_console.exe`.

## H. Debugger VS Code

Buka tab **Run and Debug**.

| Compiler | Konfigurasi | Debugger |
|---|---|---|
| Visual Studio / MSVC | `Debug Port Console (MSVC)` | `cppvsdbg` |
| MinGW-w64 / Linux GCC | `Debug Port Console (GDB)` | GDB |
| macOS Clang | `Debug Port Console (GDB)` | LLDB melalui konfigurasi macOS |

Untuk MSVC, executable yang digunakan adalah `build\Debug\port_console.exe`. Untuk MinGW single-config, executable berada di `build\port_console.exe`.

Pasang breakpoint pada `loadContainerInternal`, `unloadContainerInternal`, `transshipment`, atau `runIntegrityAudit`, kemudian tekan `F5`. Pastikan compiler dan debugger yang sesuai sudah terpasang.
