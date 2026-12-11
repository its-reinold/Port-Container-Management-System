# Port Container Management System

**Sistem Manajemen Bongkar Muat Kontainer Pelabuhan** adalah aplikasi console edukatif berbasis **C++17** untuk memodelkan pengelolaan kapal dan kontainer dengan **Multi Linked List MLL-00 (Kapal → Kontainer aktif)** serta **Binary Search Tree (BST) dengan key nomor kontainer**.

> **Batas penggunaan:** proyek ini merupakan simulasi akademik lokal, bukan sistem operasional pelabuhan. Data hanya disimpan di memori selama program berjalan. Aplikasi tidak terhubung ke internet, Tracktainer, COSCO, GPS/AIS, ataupun API carrier.

## Ringkasan

| Aspek | Implementasi |
|---|---|
| Bahasa | C++17 |
| Arsitektur | Multi-file; header dan implementasi terpisah |
| Struktur data | MLL-00 dan BST biasa (tidak self-balancing) |
| Build | CMake dengan GCC/MinGW, Clang, atau MSVC |
| IDE | Visual Studio Code dengan ekstensi Microsoft C/C++ dan CMake Tools |
| Dependensi runtime | Tidak ada dependensi pihak ketiga |
| Persistensi | Tidak ada; data dibersihkan saat aplikasi ditutup |
| Lisensi | MIT License — SPDX: `MIT` |

## Alur arsitektur

```mermaid
flowchart TD
    U[Input Console] --> V[Validasi dan Normalisasi]
    V --> A{Operasi}
    A -->|Kapal| M[MLL-00: List Kapal]
    A -->|Registrasi dan Tracking| B[BST: Registri Kontainer]
    A -->|Muat / Bongkar / Transshipment| T[Validasi Transaksi]
    T --> M
    T --> B
    M --> R[Agregat TEU dan Berat]
    B --> R
    R --> Q[Audit Konsistensi MLL-BST]
    Q --> O[Output Console]
```

## Struktur direktori

```text
Port-Container-Management-System/
├── .github/
│   ├── ISSUE_TEMPLATE/
│   ├── workflows/                 # CI dan CodeQL
│   ├── dependabot.yml
│   └── pull_request_template.md
├── .vscode/                       # Tasks, debugger, IntelliSense
├── docs/                          # Desain, workflow, uji, keamanan, publikasi
├── include/                       # Deklarasi tipe dan antarmuka modul
├── src/
│   ├── application.cpp            # Menu utama dan dispatch
│   ├── application_ships.cpp      # Operasi kapal
│   ├── application_containers.cpp # Registrasi dan operasi kontainer
│   ├── application_transactions.cpp # Transshipment
│   ├── application_reports.cpp    # Laporan dan rekap negara
│   ├── application_bst.cpp        # Menu dan diagnostik BST
│   ├── application_audit.cpp      # Data demo dan audit integritas
│   ├── application_internal.hpp   # Helper internal lintas modul
│   ├── main.cpp                   # Entry point
│   ├── bst.cpp                    # Implementasi BST
│   ├── mll.cpp                    # Implementasi MLL-00
│   ├── input.cpp                  # Input terbatas
│   └── validation.cpp             # Validasi dan normalisasi
├── tests/                         # Self-test otomatis
├── CMakeLists.txt
├── LICENSE                        # MIT License
├── README.md
├── SECURITY.md
├── CONTRIBUTING.md
├── CHANGELOG.md
├── CITATION.cff
├── LICENSE_POLICY.md
├── .editorconfig
├── .gitattributes
├── .gitignore
├── build.bat / build.sh
├── run.bat / run.sh
├── test.bat / test.sh
└── sanitizer.sh
```

Folder `build/` dan `build-sanitized/` adalah keluaran lokal dan sengaja tidak dimasukkan ke repository.

## Struktur data dan aturan bisnis

### MLL-00

- `ListKapal.first` dan `ListKapal.last` menunjuk Parent pertama dan terakhir.
- `ElmKapal` menyimpan data kapal, pointer `next`, dan `firstKontainer`.
- `ElmKontainer` menyimpan data kontainer aktif dan pointer `next`.
- Parent disisipkan di akhir melalui `insertLastKapal`; Parent kosong dilepas melalui primitif `deleteKapal`.
- Child disisipkan di awal daftar kapal melalui `insertFirstKontainer` dan dilepas melalui `detachKontainer`.
- Satu nomor kontainer hanya boleh memiliki satu relasi aktif pada satu waktu.

### BST

- Key adalah `nomorKontainer` yang dinormalisasi ke huruf kapital.
- Key harus unik; duplikasi ditolak.
- Node BST merepresentasikan registri dengan status `TERDAFTAR`, `DIMUAT`, atau `DIBONGKAR`.
- Pembongkaran melepas Child dari MLL, tetapi mempertahankan node BST.
- Penghapusan permanen menghapus Child aktif (bila ada), kemudian node BST.
- BST tidak menjalankan rotasi AVL/Red-Black. Console menampilkan tinggi dan balance factor sebagai diagnostik ketidakseimbangan.

### Status dan relasi

| Status | Makna | Child aktif dalam MLL |
|---|---|---|
| `TERDAFTAR` | Terdaftar, belum dimuat | Tidak ada |
| `DIMUAT` | Sedang berada pada satu kapal | Tepat satu |
| `DIBONGKAR` | Telah dilepas; kode kapal terakhir dipertahankan | Tidak ada |

### Pemetaan 15 menu console

| Menu | Kategori | Fungsi |
|---:|---|---|
| 1 | Input pendukung | Tambah data kapal |
| 2 | Input pendukung | Daftarkan kontainer ke BST |
| 3 | Fitur inti | Muat kontainer ke kapal |
| 4 | Fitur inti | Bongkar kontainer dari kapal |
| 5 | Fitur inti | Lacak kontainer pada registri lokal |
| 6 | Tampilan pendukung | Tampilkan kapal dan kontainer aktif |
| 7 | Fitur inti | Laporan berat aktif terbesar dan pemilik dengan registrasi terbanyak |
| 8 | Fitur tambahan | Transshipment antarkapal |
| 9 | Fitur tambahan | Rekap berat aktif per negara asal kapal |
| 10 | Eksplorasi BST | Operasi, traversal, tinggi, dan balance factor |
| 11 | Fitur tambahan | Hapus kontainer permanen |
| 12 | Fitur tambahan | Hapus kapal dengan auto-unload |
| 13 | Eksplorasi MLL | Statistik Parent, Child, TEU, dan berat |
| 14 | Audit | Audit konsistensi MLL-BST dan agregat |
| 15 | Referensi eksternal | Tampilkan tautan Tracktainer/COSCO untuk dibuka manual |
| 0 | Keluar | Bersihkan memori dan tutup program |

Kategori di atas mengelompokkan fungsi yang tersedia pada implementasi; kategori ini bukan pengganti instruksi resmi penilaian. Menu 5 melakukan tracking data lokal. Menu 15 hanya menampilkan tautan eksternal dan tidak mengulang proses tracking atau mengakses API.

Penjelasan lengkap tentang fitur inti, fungsi pendukung, saran yang belum diimplementasikan, dan bahan eksplorasi tersedia pada [docs/11_PETA_FITUR_SARAN_EKSPLORASI.md](docs/11_PETA_FITUR_SARAN_EKSPLORASI.md).

## Validasi dan batas simulasi

Batas berikut adalah guard teknis aplikasi edukatif, bukan batas kapasitas pelabuhan atau ketentuan ISO:

- Maksimal 500 Parent kapal dan 500 nomor kontainer dalam registri BST.
- Kode kapal 3–20 karakter; hanya huruf A–Z, angka, dan tanda hubung; diawali huruf.
- Nama kapal dan negara asal maksimal 80 karakter; nama pemilik maksimal 100 karakter.
- Isi muatan maksimal 120 karakter.
- Berat satu kontainer disimpan sebagai `double`, harus finite dan lebih besar dari 0, dengan batas simulasi maksimal 30,0 ton per kontainer.
- Input dibaca dengan panjang terbatas; karakter kontrol terminal ASCII ditolak.
- Kapasitas TEU kapal harus positif; ukuran kontainer hanya 20 atau 40 kaki.

Nomor kontainer diperiksa sebagai pola 11 karakter dan check digit ISO 6346. Pemeriksaan aritmetika ini tidak membuktikan bahwa kode pemilik terdaftar atau nomor tersebut merupakan kontainer aktif.

## Cara menjalankan

### Windows — MSVC (Visual Studio Build Tools)

1. Instal **Visual Studio Build Tools 2022** dengan workload **Desktop development with C++**. Pastikan MSVC v143, Windows SDK, dan CMake tools tersedia.
2. Instal CMake, Visual Studio Code, serta ekstensi **Microsoft C/C++** dan **CMake Tools** yang direkomendasikan workspace.
3. Buka **Developer PowerShell for VS 2022** (x64) dari Start Menu, pindah ke folder repository, lalu jalankan `code .` agar VS Code mewarisi environment compiler dan Windows SDK.
4. Dari terminal terintegrasi VS Code, build dan jalankan:

```powershell
.\run.bat
```

Untuk pengujian otomatis:

```powershell
.\test.bat
```

Skrip build menggunakan konfigurasi `Debug` dan mendukung lokasi executable CMake single-config maupun Visual Studio multi-config (`build\Debug\port_console.exe`).

Untuk memilih generator MSVC secara eksplisit pada konfigurasi awal (gunakan hanya saat folder `build/` belum berisi cache compiler lain):

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DPORT_WARNINGS_AS_ERRORS=ON
cmake --build build --config Debug --parallel 2
ctest --test-dir build --build-config Debug --output-on-failure
```

Jika beralih dari MinGW ke MSVC atau sebaliknya, hapus folder `build/` terlebih dahulu karena CMake menyimpan pilihan generator/compiler di cache. Folder tersebut di-ignore dan akan dibuat ulang. Pilih konfigurasi IntelliSense `Windows-MSVC` melalui **C/C++: Select IntelliSense Configuration**.

**Debug MSVC:** buka Run and Debug, pilih `Debug Port Console (MSVC)`, lalu tekan `F5`. Konfigurasi ini memakai debugger Visual Studio (`cppvsdbg`) dan output `build\Debug\port_console.exe`.

### Windows — MinGW-w64

Pastikan MinGW-w64/MSYS2 dan CMake tersedia pada PATH. Jalankan `run.bat` atau `test.bat`. Untuk debugging pilih `Debug Port Console (GDB)` dan pastikan GDB tersedia pada PATH.

### Linux / macOS

Pastikan CMake serta GCC atau Clang tersedia:

```bash
chmod +x build.sh run.sh test.sh sanitizer.sh
./run.sh
```

Jalankan self-test:

```bash
./test.sh
```

### Melalui task VS Code

- `Ctrl + Shift + B`: Build Port Console.
- `Terminal → Run Task → Run Port Console`: build lalu jalankan aplikasi.
- `Terminal → Run Task → Run Self Tests`: jalankan CMake/CTest.
- `F5`: pilih konfigurasi debugger yang sesuai dengan compiler: MSVC (`cppvsdbg`), MinGW/Linux (GDB), atau macOS (LLDB).

## Data demo

Saat startup, pilih `1` untuk memuat data demo atau `2` untuk mulai dengan data kosong.

| Kapal | Negara | Kapasitas | Kontainer aktif pada demo |
|---|---|---:|---|
| KPL-001 | Indonesia | 12 TEU | MSKU1234565 (20 kaki), CMAU1122332 (40 kaki) |
| KPL-002 | Singapore | 10 TEU | TGHU7654320 (20 kaki), TEMU9988772 (20 kaki) |
| KPL-003 | Indonesia | 10 TEU | TCKU4455668 (40 kaki), TLLU2233440 (40 kaki) |

Semua nama kapal, negara, pemilik, dan data transaksi pada demo merupakan ilustrasi akademik. Jangan menggantinya dengan data operasional nyata tanpa otorisasi dan desain perlindungan data yang tepat.

## Build dan pengujian

Perintah CMake untuk GCC/Clang single-config:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DPORT_WARNINGS_AS_ERRORS=ON
cmake --build build --parallel 2
ctest --test-dir build --output-on-failure
```

Untuk Visual Studio multi-config, sertakan konfigurasi:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DPORT_WARNINGS_AS_ERRORS=ON
cmake --build build --config Debug --parallel 2
ctest --test-dir build --build-config Debug --output-on-failure
```

AddressSanitizer dan UndefinedBehaviorSanitizer pada GCC/Clang yang mendukung:

```bash
./sanitizer.sh
```

Self-test mencakup validasi input dan check digit, batas input, penolakan berat di atas 30,0 ton, presisi agregat desimal `double` saat muat/bongkar, karakter kontrol, validasi kode kapal, operasi MLL/BST, penolakan kapasitas, duplikasi, transshipment, penghapusan permanen, auto-unload, dan audit konsistensi.

## Keamanan dan batas penggunaan

Proyek ini menerapkan baseline defensive programming untuk demonstrasi lokal, bukan sertifikasi keamanan:

- Tidak menyimpan API key, password, token, atau kredensial.
- Tidak membuka koneksi jaringan dan tidak meminta data login.
- Tidak menulis data runtime ke disk.
- Input teks dibatasi dan karakter kontrol terminal ASCII ditolak.
- Jumlah node dan rentang berat dibatasi untuk mengurangi risiko penggunaan memori dan overflow numerik.
- Transaksi memvalidasi status, relasi, kapasitas, dan agregat sebelum perubahan struktur.
- Menu audit memeriksa invariants MLL-BST dan konsistensi agregat.
- GitHub Actions CI dan CodeQL telah berhasil dijalankan pada commit `0f68998` di branch `main`. Periksa hasil untuk commit yang tepat; keberhasilan satu commit tidak otomatis membuktikan commit lain bebas masalah.

Baca [`SECURITY.md`](SECURITY.md), [`docs/08_SECURITY_AND_THREAT_MODEL.md`](docs/08_SECURITY_AND_THREAT_MODEL.md), [`docs/09_GITHUB_ACCOUNT_AND_REPOSITORY_HARDENING.md`](docs/09_GITHUB_ACCOUNT_AND_REPOSITORY_HARDENING.md), dan [`docs/10_AUDIT_KEAMANAN_PRA_UPLOAD.md`](docs/10_AUDIT_KEAMANAN_PRA_UPLOAD.md). Tidak ada jaminan aplikasi bebas bug. Jangan gunakan untuk keputusan operasional atau data rahasia.

## Referensi desain

- Byte-Sized Algorithms — Balanced Trees: <https://byte-sized-algorithms.vercel.app/#/balanced-trees/1>
- Tracktainer — COSCO Container Tracking: <https://tracktainer.com/id/cosco-container-tracking>
- Laporan rancangan yang menjadi spesifikasi MLL-00 dan BST.

Rujukan balanced trees menjadi konteks analisis bentuk BST; struktur utama tetap BST biasa sesuai rancangan. Rujukan Tracktainer digunakan sebagai konteks pelacakan eksternal, tetapi program ini tidak melakukan query ke Tracktainer/COSCO.

## Lisensi dan kepemilikan

Proyek ini menggunakan **MIT License**. Pemberitahuan copyright repository menggunakan identitas pemilik GitHub `its-reinold`; nama lengkap pribadi tidak dicantumkan pada metadata sitasi. Baca [LICENSE](LICENSE) dan [LICENSE_POLICY.md](LICENSE_POLICY.md) untuk hak penggunaan ulang dan ketentuan atribusi.

## Publikasi dan pemeliharaan repository

Repository ini sudah bersifat Public. Gunakan [`docs/06_GITHUB_PUBLICATION_CHECKLIST.md`](docs/06_GITHUB_PUBLICATION_CHECKLIST.md) sebagai checklist pemeliharaan berkelanjutan, bukan sebagai instruksi awal untuk mengubah visibility. Pemeriksaan pengaturan akun, token, collaborator, branch protection, dan fitur keamanan GitHub tetap perlu dilakukan dari Settings.

## Dokumentasi

- [`docs/01_WORKFLOW_VSCODE.md`](docs/01_WORKFLOW_VSCODE.md)
- [`docs/02_DESAIN_DAN_BATASAN.md`](docs/02_DESAIN_DAN_BATASAN.md)
- [`docs/03_RANCANGAN_PENGUJIAN.md`](docs/03_RANCANGAN_PENGUJIAN.md)
- [`docs/04_RUJUKAN_DAN_VALIDASI.md`](docs/04_RUJUKAN_DAN_VALIDASI.md)
- [`docs/05_STATUS_VALIDASI.md`](docs/05_STATUS_VALIDASI.md)
- [`docs/06_GITHUB_PUBLICATION_CHECKLIST.md`](docs/06_GITHUB_PUBLICATION_CHECKLIST.md)
- [`docs/08_SECURITY_AND_THREAT_MODEL.md`](docs/08_SECURITY_AND_THREAT_MODEL.md)
- [`docs/09_GITHUB_ACCOUNT_AND_REPOSITORY_HARDENING.md`](docs/09_GITHUB_ACCOUNT_AND_REPOSITORY_HARDENING.md)
- [`docs/10_AUDIT_KEAMANAN_PRA_UPLOAD.md`](docs/10_AUDIT_KEAMANAN_PRA_UPLOAD.md)
- [`docs/11_PETA_FITUR_SARAN_EKSPLORASI.md`](docs/11_PETA_FITUR_SARAN_EKSPLORASI.md)
- [`docs/12_CATATAN_RIWAYAT_PENGEMBANGAN.md`](docs/12_CATATAN_RIWAYAT_PENGEMBANGAN.md)
- [`docs/13_PANDUAN_REDAKSI_RIWAYAT_GIT.md`](docs/13_PANDUAN_REDAKSI_RIWAYAT_GIT.md)
- [`CHANGELOG.md`](CHANGELOG.md)
