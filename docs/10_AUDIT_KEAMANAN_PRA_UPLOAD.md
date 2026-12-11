# 10 — Laporan audit keamanan pra-upload

**Tanggal audit:** 11 Desember 2026
**Objek:** paket root repository `Port-Container-Management-System` hasil hardening dan refactor
**Jenis audit:** pemeriksaan statis source/configuration, pemeriksaan pola rahasia, build, self-test, dan sanitizer. Arsip tidak dijalankan sebagai executable yang tidak dikenal.

## 1. Ringkasan keputusan

**Status: LAYAK DIUNGGAH SETELAH PERBAIKAN KONFIGURASI YANG SUDAH DITERAPKAN PADA PAKET INI DAN PEMERIKSAAN AKUN/REPOSITORY DI GITHUB.**

Source aplikasi C++ dapat dikompilasi dan seluruh self-test yang tersedia lulus pada lingkungan Linux yang diuji. Pemeriksaan file tidak menemukan pola umum API key, token, password, private key, email, nomor telepon, atau identitas pribadi. Aplikasi adalah simulasi console lokal; tidak ditemukan pemanggilan shell, proses eksternal, klien jaringan, atau penulisan file runtime pada source yang diperiksa.

Status ini bukan jaminan bebas malware atau bebas kerentanan, dan bukan jaminan repository/akun tidak dapat diambil alih. Pengamanan GitHub harus dikonfigurasi secara terpisah.

## 2. Cakupan dan metode

- Paket versi awal berisi 50 file reguler; setelah refactor modul aplikasi, paket berisi 57 file reguler. Tidak ditemukan folder `.git` dalam arsip.
- Ditinjau seluruh file `src/`, `include/`, `tests/`, `CMakeLists.txt`, skrip build/run/test, konfigurasi `.vscode`, `.gitignore`, workflow GitHub Actions, Dependabot, `SECURITY.md`, README, dan dokumentasi.
- Dilakukan pencarian pola rahasia umum, private key, token, kredensial, email, nomor telepon, serta identitas pribadi.
- Dilakukan pencarian pemanggilan command shell/proses, primitive file I/O, dan petunjuk koneksi jaringan.
- Build dilakukan dengan GCC 14.2.0 dan Clang 17.0.0, CMake 3.31.6. Self-test diuji dengan CTest; sanitizer diuji pada build GCC. Pemeriksaan tambahan GCC `-fanalyzer` menghasilkan peringatan CWE-457 di jalur internal `std::string`; peringatan yang sama dapat direproduksi dengan contoh minimal yang hanya menggunakan `std::string::substr`, sehingga tidak diklasifikasikan sebagai temuan proyek yang terkonfirmasi.

Pencarian pola rahasia bersifat heuristik. Pola yang tidak dikenal, rahasia yang disamarkan, nilai yang hanya ada pada Git history, atau credential yang sudah di-encode dapat tidak terdeteksi.

## 3. Hasil pemeriksaan

| Area | Hasil | Catatan |
|---|---|---|
| Rahasia di file yang diarsipkan | Tidak ditemukan pola umum | Bukan bukti bahwa semua kemungkinan rahasia sudah tersaring |
| File `.env` / credential lokal | Tidak ditemukan | `.gitignore` diperluas untuk pola tambahan dan folder bersarang |
| Git history | Tidak dapat diperiksa | ZIP tidak menyertakan `.git` |
| `src/` dan `include/` | Tidak ditemukan pemanggilan shell/proses atau API jaringan | Source merupakan aplikasi console lokal |
| Console/log | Output menggunakan `std::cout` / `std::cerr` | Tidak ditemukan penulisan log atau data runtime ke file |
| Input | Panjang input dibatasi; C0/DEL ditolak | Karakter Unicode format/bidi tidak difilter secara lengkap |
| Pointer MLL/BST | Ada cleanup/destructor dan batas jumlah record aplikasi | Raw pointer tetap membutuhkan review ketika fitur baru ditambahkan |
| Build dan test | Lulus | Detail pada bagian 4 |
| GitHub Actions | Dipin ke full commit SHA | Konfigurasi CodeQL diperbaiki pada paket hasil audit |
| Secret scanning / branch rules / 2FA | Belum dapat diverifikasi | Harus diaktifkan/diperiksa pada akun dan repository GitHub |
| Lisensi | Belum ada file lisensi | Tentukan izin distribusi sebelum mengklaim proyek open-source |

## 4. Hasil build dan pengujian lokal

| Pemeriksaan | Hasil |
|---|---|
| CMake configure + build GCC 14.2.0, Debug, warnings-as-errors | Lulus |
| CTest GCC | 1/1 test passed |
| CMake configure + build Clang 17.0.0, Debug, warnings-as-errors | Lulus |
| CTest Clang | 1/1 test passed |
| GCC AddressSanitizer + UndefinedBehaviorSanitizer | 1/1 test passed; tidak ada laporan sanitizer pada skenario uji |
| GCC `-fanalyzer` | Peringatan CWE-457 pada jalur internal `std::string`; dapat direproduksi pada contoh minimal library-only dan tidak dikonfirmasi sebagai defect proyek |
| Jalankan data demo dan menu audit integritas | Lulus; seluruh invariant yang dilaporkan OK |

Self-test mencakup validasi nomor kontainer/check digit, kode kapal, input terlalu panjang dan karakter kontrol ASCII, input angka non-finite, operasi dasar BST/MLL, pemuatan/pembongkaran, pembatasan kapasitas, duplikasi, transshipment, penghapusan, auto-unload, serta audit integritas. Hasil tersebut berlaku untuk skenario uji yang tersedia, bukan seluruh kemungkinan input.

## 5. Temuan dan tindakan

### AUD-01 — Duplikasi konfigurasi timeout CodeQL

**Tingkat:** Sedang (konfigurasi CI)
**Lokasi awal:** `.github/workflows/codeql.yml`
**Temuan:** `timeout-minutes: 30` ditulis dua kali pada job `analyze`. Kunci YAML duplikat bersifat ambigu dan dapat menimbulkan masalah validasi/pemeliharaan workflow.
**Tindakan:** Satu deklarasi dihapus pada paket hasil audit.

### AUD-02 — Permission `actions: read` untuk CodeQL

**Tingkat:** Rendah (kompatibilitas/permission CI)
**Lokasi awal:** `.github/workflows/codeql.yml`
**Temuan:** Workflow hanya menyebut `contents: read` dan `security-events: write`. Dokumentasi GitHub menggunakan `actions: read` untuk CodeQL mengambil detail workflow, terutama untuk kebutuhan repository privat.
**Tindakan:** `actions: read` ditambahkan dengan tetap membatasi permission lain.

### AUD-03 — Filter karakter terminal belum mencakup semua Unicode format controls

**Tingkat:** Rendah
**Lokasi:** `src/input.cpp`, fungsi `containsTerminalControl()`
**Temuan:** Fungsi menolak karakter kontrol ASCII C0 dan DEL, termasuk ESC, tetapi bukan parser Unicode lengkap. Karakter format/bidi tertentu dapat membuat tampilan teks ambigu pada terminal yang memproses karakter tersebut. Ini bukan bukti eksekusi perintah atau kompromi sistem.
**Saran:** Bila aplikasi kelak menerima data dari pihak tidak tepercaya, tambahkan validasi UTF-8 dan kebijakan allowlist karakter/penolakan karakter format yang tidak diperlukan. Saat ini aplikasi tetap membatasi panjang teks dan digunakan sebagai simulasi lokal.

### AUD-04 — Riwayat Git tidak termasuk dalam ZIP

**Tingkat:** Batas cakupan penting
**Temuan:** Tidak ada folder `.git`, sehingga commit lama, branch, tag, stash, dan remote lokal tidak dapat diperiksa. Credential yang pernah masuk commit lama mungkin tetap ada dalam riwayat walaupun file sudah dihapus dari working tree.
**Tindakan:** Periksa repository Git lokal sebelum push. Jika rahasia pernah ter-commit, revoke/rotate rahasia terlebih dahulu lalu bersihkan riwayat.

### AUD-05 — Pengamanan akun/repository belum dapat dibuktikan dari source

**Tingkat:** Pengaturan eksternal wajib
**Temuan:** Source tidak dapat mengaktifkan 2FA, melindungi email, meninjau sesi, mencabut OAuth/PAT, membatasi collaborator, mengaktifkan push protection, atau mengunci branch `main`.
**Tindakan:** Ikuti `docs/09_GITHUB_ACCOUNT_AND_REPOSITORY_HARDENING.md` setelah repository dibuat.

### AUD-06 — Lisensi belum dipilih

**Tingkat:** Administratif/publikasi
**Temuan:** Tidak ditemukan file `LICENSE`; `LICENSE_POLICY.md` telah menjelaskan bahwa visibilitas publik tidak otomatis memberikan lisensi open-source.
**Tindakan:** Tentukan apakah source ingin dibuka untuk penggunaan ulang dan pilih lisensi hanya jika pemilik memang memberikan izin tersebut.

## 6. Struktur proyek yang disarankan

Struktur proyek mengikuti pembagian tanggung jawab aplikasi C++17. Paket hasil audit memisahkan controller, operasi bisnis, struktur data, validasi, pengujian, dokumentasi, dan workflow:

```text
Manajemen_Bongkar_Muat_Kontainer_VSCode/
├── .github/
│   ├── ISSUE_TEMPLATE/
│   ├── workflows/
│   │   ├── ci.yml
│   │   └── codeql.yml
│   └── dependabot.yml
├── .vscode/                 # konfigurasi editor; tanpa kredensial
├── docs/                    # spesifikasi, validasi, keamanan, checklist publikasi
├── include/                 # deklarasi header C++
├── src/
│   ├── application.cpp
│   ├── application_ships.cpp
│   ├── application_containers.cpp
│   ├── application_transactions.cpp
│   ├── application_reports.cpp
│   ├── application_bst.cpp
│   ├── application_audit.cpp
│   ├── application_internal.hpp
│   ├── bst.cpp
│   ├── mll.cpp
│   ├── input.cpp
│   └── validation.cpp
├── tests/                   # self-test
├── .gitignore
├── CMakeLists.txt
├── README.md
├── SECURITY.md
├── LICENSE_POLICY.md
└── skrip build/test/run
```

Tidak perlu membuat file `.env` karena aplikasi tidak menggunakan API key, password, database, atau koneksi jaringan. Jika kelak ada integrasi eksternal, rahasia harus diberikan melalui secret manager/secret GitHub yang sesuai dan tidak dimasukkan ke source.

## 7. Batas hasil audit

Audit ini tidak menjalankan CodeQL pada server GitHub, tidak mengakses pengaturan akun/repository, tidak memeriksa komputer tempat proyek dibuat, tidak memindai riwayat Git yang tidak disertakan, dan tidak membuktikan ketiadaan malware di seluruh perangkat. Tidak ada tool dedicated seperti Gitleaks, Semgrep, Cppcheck, atau actionlint yang tersedia di lingkungan audit ini.

Kesimpulan akhir: source dan paket file saat ini layak dipublikasikan sebagai proyek edukasi setelah pemilik memeriksa Git history dan menerapkan pengamanan akun/repository. Jangan menganggap aplikasi atau akun kebal terhadap pengambilalihan.

## 8. Verifikasi setelah pemisahan modul aplikasi

`src/application.cpp` diperkecil menjadi controller/menu/dispatch. Operasi kapal, operasi kontainer, transshipment, laporan, menu BST, dan audit integritas dipisah ke translation unit masing-masing. Helper internal lintas modul dipusatkan di `src/application_internal.hpp`; antarmuka publik `include/application.hpp` dan model MLL-00/BST tidak diubah.

Setelah refactor, build ulang dengan GCC 14.2.0 dan Clang 17.0.0 berhasil dengan warnings-as-errors. CTest lulus 1/1 pada kedua compiler. Build GCC dengan AddressSanitizer dan UndefinedBehaviorSanitizer juga lulus 1/1 tanpa laporan sanitizer pada skenario uji. Pemeriksaan whitespace kode menggunakan `git diff --check` perlu memperhitungkan hard line break Markdown pada beberapa baris dokumentasi.
