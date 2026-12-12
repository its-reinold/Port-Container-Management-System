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
| IDE | Visual Studio Code dengan ekstensi Microsoft C/C++ |
| Dependensi runtime | Tidak ada dependensi pihak ketiga |
| Persistensi | Tidak ada; data dibersihkan saat aplikasi ditutup |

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
- `ElmKapal` menyimpan data kapal, pointer relasi `next`/`firstKontainer`, serta penanda non-owning `ownerList`.
- `ElmKontainer` menyimpan data kontainer aktif, pointer relasi `next`, dan penanda non-owning `ownerShip`.
- Parent disisipkan di akhir melalui `insertLastKapal`; ADT menolak node yang sudah dimiliki list lain atau yang membentuk siklus.
- Child disisipkan melalui `insertFirstKontainer(daftarKapal, kapal, child)`; ADT memeriksa konteks list, Parent pemilik, ownership Child, dan siklus sebelum mutasi. Child dilepas melalui `detachKontainer`.
- Penanda ownership tidak menggantikan pointer MLL-00 dan tidak mengubah relasi Parent–Child; keduanya dipakai untuk validasi kepemilikan node.
- Satu nomor kontainer hanya boleh memiliki satu relasi aktif pada satu waktu.

### BST

- Key adalah `nomorKontainer` yang dinormalisasi ke huruf kapital.
- Key harus unik; duplikasi ditolak.
- Node BST merepresentasikan registri dengan status `TERDAFTAR`, `DIMUAT`, atau `DIBONGKAR`.
- Pembongkaran melepas Child dari MLL, tetapi mempertahankan node BST.
- Penghapusan permanen menghapus Child aktif (bila ada), kemudian node BST.
- BST tidak menjalankan rotasi AVL/Red-Black. Console menampilkan tinggi dan balance factor sebagai diagnostik; metrik pohon dihitung melalui satu post-order traversal per pemanggilan dan cache tinggi subtree digunakan untuk diagram sideways.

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

### Windows

1. Instal CMake dan compiler C++17 (MinGW-w64/MSYS2 atau Visual Studio Build Tools).
2. Ekstrak repository dan buka folder root di VS Code.
3. Jalankan di terminal PowerShell:

```powershell
.\run.bat
```

Untuk pengujian otomatis:

```powershell
.\test.bat
```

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
- `Terminal → Run Task → Run Port Console`: build lalu jalankan aplikasi; task mencari executable di `build/Debug/` lalu fallback ke `build/`.
- `Terminal → Run Task → Run Self Tests`: jalankan CMake/CTest.
- `F5`: pilih konfigurasi GDB single-config, GDB/LLDB multi-config, atau MSVC multi-config sesuai compiler/generator yang digunakan.

## Data demo

Saat startup, pilih `1` untuk memuat data demo atau `2` untuk mulai dengan data kosong.

| Kapal | Negara | Kapasitas | Kontainer aktif pada demo |
|---|---|---:|---|
| KPL-001 | Indonesia | 12 TEU | MSKU1234565 (20 kaki), CMAU1122332 (40 kaki) |
| KPL-002 | Singapore | 10 TEU | TGHU7654320 (20 kaki), TEMU9988772 (20 kaki) |
| KPL-003 | Indonesia | 10 TEU | TCKU4455668 (40 kaki), TLLU2233440 (40 kaki) |

Semua nama kapal, negara, pemilik, dan data transaksi pada demo merupakan ilustrasi akademik. Jangan menggantinya dengan data operasional nyata tanpa otorisasi dan desain perlindungan data yang tepat.

## Build dan pengujian

Perintah CMake yang setara:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DPORT_WARNINGS_AS_ERRORS=ON
cmake --build build --parallel 2
ctest --test-dir build --output-on-failure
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
- GitHub Actions CI dan CodeQL dijalankan melalui push/pull request. Periksa hasil untuk commit yang tepat pada tab Actions; keberhasilan satu commit tidak otomatis membuktikan commit lain bebas masalah.

Baca [`SECURITY.md`](SECURITY.md), [`docs/08_SECURITY_AND_THREAT_MODEL.md`](docs/08_SECURITY_AND_THREAT_MODEL.md), [`docs/09_GITHUB_ACCOUNT_AND_REPOSITORY_HARDENING.md`](docs/09_GITHUB_ACCOUNT_AND_REPOSITORY_HARDENING.md), dan [`docs/10_AUDIT_KEAMANAN_PRA_UPLOAD.md`](docs/10_AUDIT_KEAMANAN_PRA_UPLOAD.md). Tidak ada jaminan aplikasi bebas bug. Jangan gunakan untuk keputusan operasional atau data rahasia.

## Referensi desain

- Byte-Sized Algorithms — Balanced Trees: <https://byte-sized-algorithms.vercel.app/#/balanced-trees/1>
- Tracktainer — COSCO Container Tracking: <https://tracktainer.com/id/cosco-container-tracking>
- Laporan rancangan yang menjadi spesifikasi MLL-00 dan BST.

Rujukan balanced trees menjadi konteks analisis bentuk BST; struktur utama tetap BST biasa sesuai rancangan. Rujukan Tracktainer digunakan sebagai konteks pelacakan eksternal, tetapi program ini tidak melakukan query ke Tracktainer/COSCO.

## Persiapan publikasi GitHub

Ikuti [`docs/06_GITHUB_PUBLICATION_CHECKLIST.md`](docs/06_GITHUB_PUBLICATION_CHECKLIST.md) untuk memeriksa pengaturan publikasi. GitHub Actions CI dan CodeQL berjalan melalui workflow repository; status harus diperiksa pada commit yang tepat. Keberadaan workflow tidak otomatis membuktikan seluruh pengaturan keamanan akun/repository telah diaktifkan.

**Lisensi:** belum ada lisensi open-source yang dipilih. Baca [`LICENSE_POLICY.md`](LICENSE_POLICY.md); jangan menganggap kode di repository publik otomatis bebas digunakan ulang.

## Dokumentasi

- [`docs/01_WORKFLOW_VSCODE.md`](docs/01_WORKFLOW_VSCODE.md)
- [`docs/02_DESAIN_DAN_BATASAN.md`](docs/02_DESAIN_DAN_BATASAN.md)
- [`docs/03_RANCANGAN_PENGUJIAN.md`](docs/03_RANCANGAN_PENGUJIAN.md)
- [`docs/04_RUJUKAN_DAN_VALIDASI.md`](docs/04_RUJUKAN_DAN_VALIDASI.md)
- [`docs/05_STATUS_VALIDASI.md`](docs/05_STATUS_VALIDASI.md)
- [`docs/06_GITHUB_PUBLICATION_CHECKLIST.md`](docs/06_GITHUB_PUBLICATION_CHECKLIST.md)
- [`docs/07_INVENTARIS_REPOSITORY.md`](docs/07_INVENTARIS_REPOSITORY.md)
- [`docs/08_SECURITY_AND_THREAT_MODEL.md`](docs/08_SECURITY_AND_THREAT_MODEL.md)
- [`docs/09_GITHUB_ACCOUNT_AND_REPOSITORY_HARDENING.md`](docs/09_GITHUB_ACCOUNT_AND_REPOSITORY_HARDENING.md)
- [`docs/10_AUDIT_KEAMANAN_PRA_UPLOAD.md`](docs/10_AUDIT_KEAMANAN_PRA_UPLOAD.md)
- [`docs/11_PETA_FITUR_SARAN_EKSPLORASI.md`](docs/11_PETA_FITUR_SARAN_EKSPLORASI.md)
- [`docs/12_CATATAN_RIWAYAT_PENGEMBANGAN.md`](docs/12_CATATAN_RIWAYAT_PENGEMBANGAN.md)
- [`CHANGELOG.md`](CHANGELOG.md)
