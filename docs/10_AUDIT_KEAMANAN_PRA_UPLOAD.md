# 10 — Laporan audit keamanan pra-upload

**Tanggal audit awal:** 11 Desember 2026  
**Objek:** paket root repository `Port-Container-Management-System` hasil hardening dan refactor  
**Jenis audit:** pemeriksaan statis source/configuration, pemeriksaan pola rahasia, build, self-test, dan sanitizer. Arsip tidak dijalankan sebagai executable yang tidak dikenal.

> **Catatan versi laporan:** dokumen ini merekam pemeriksaan paket pra-upload pada 11 Desember 2026. Laporan tersebut bukan hasil audit ulang seluruh Git history yang ada sekarang. Temuan historis dan pembaruan sesudah audit awal dicatat pada bagian addendum dan dokumen 13.

## 1. Ringkasan keputusan audit awal

**Status audit awal: layak diunggah setelah perbaikan konfigurasi paket dan pemeriksaan akun/repository di GitHub.**

Source aplikasi C++ dapat dikompilasi dan self-test yang tersedia lulus pada lingkungan Linux yang diuji. Pemeriksaan file pada paket saat itu tidak menemukan pola umum API key, token, password, private key, email, nomor telepon, atau identitas pribadi. Aplikasi adalah simulasi console lokal; tidak ditemukan pemanggilan shell, proses eksternal, klien jaringan, atau penulisan file runtime pada source yang diperiksa.

Status ini bukan jaminan bebas malware atau bebas kerentanan, dan bukan jaminan repository/akun tidak dapat diambil alih. Pengamanan GitHub harus dikonfigurasi secara terpisah.

## 2. Cakupan dan metode audit awal

- Paket versi awal berisi 50 file reguler; setelah refactor modul aplikasi, paket berisi 57 file reguler. Tidak ditemukan folder `.git` dalam arsip.
- Ditinjau file `src/`, `include/`, `tests/`, `CMakeLists.txt`, skrip build/run/test, konfigurasi `.vscode`, `.gitignore`, workflow GitHub Actions, Dependabot, `SECURITY.md`, README, dan dokumentasi.
- Dilakukan pencarian pola rahasia umum, private key, token, kredensial, email, nomor telepon, serta identitas pribadi.
- Dilakukan pencarian pemanggilan command shell/proses, primitive file I/O, dan petunjuk koneksi jaringan.
- Build dilakukan dengan GCC 14.2.0 dan Clang 17.0.0, CMake 3.31.6. Self-test diuji dengan CTest; sanitizer diuji pada build GCC.

Pencarian pola rahasia bersifat heuristik. Audit awal tidak memeriksa Git history karena arsip ZIP tidak menyertakan folder `.git`.

## 3. Hasil audit awal

| Area | Hasil saat audit awal | Catatan |
|---|---|---|
| Rahasia di file yang diarsipkan | Tidak ditemukan pola umum | Bukan bukti bahwa semua kemungkinan rahasia sudah tersaring |
| File `.env` / credential lokal | Tidak ditemukan | `.gitignore` diperluas untuk pola tambahan dan folder bersarang |
| Git history | Tidak dapat diperiksa | ZIP tidak menyertakan `.git` |
| `src/` dan `include/` | Tidak ditemukan pemanggilan shell/proses atau API jaringan | Source merupakan aplikasi console lokal |
| Console/log | Output menggunakan `std::cout` / `std::cerr` | Tidak ditemukan penulisan log atau data runtime ke file |
| Input | Panjang input dibatasi; C0/DEL ditolak | Karakter Unicode format/bidi tidak difilter secara lengkap |
| Pointer MLL/BST | Ada cleanup/destructor dan batas jumlah record aplikasi | Raw pointers tetap membutuhkan review ketika fitur baru ditambahkan |
| Build dan test | Lulus | Detail pada bagian 4 |
| GitHub Actions | Dipin ke full commit SHA | Konfigurasi workflow diperiksa pada paket saat itu |
| Secret scanning / branch rules / 2FA | Belum dapat diverifikasi | Harus diperiksa pada akun dan repository GitHub |
| Lisensi | Belum diputuskan pada saat audit awal | Kebijakan lisensi kemudian diperbarui pada branch pekerjaan terpisah |

## 4. Hasil build dan pengujian lokal pada audit awal

| Pemeriksaan | Hasil |
|---|---|
| CMake configure + build GCC 14.2.0, Debug, warnings-as-errors | Lulus |
| CTest GCC | 1/1 test passed |
| CMake configure + build Clang 17.0.0, Debug, warnings-as-errors | Lulus |
| CTest Clang | 1/1 test passed |
| GCC AddressSanitizer + UndefinedBehaviorSanitizer | 1/1 test passed; tidak ada laporan sanitizer pada skenario uji |
| GCC `-fanalyzer` | Peringatan CWE-457 pada jalur internal `std::string`; dapat direproduksi pada contoh minimal library-only dan tidak dikonfirmasi sebagai defect proyek |

## 5. Temuan awal dan tindakan

### AUD-01 — Duplikasi konfigurasi timeout CodeQL

**Tingkat:** Sedang (konfigurasi CI)  
**Lokasi awal:** `.github/workflows/codeql.yml`  
**Tindakan:** Satu deklarasi timeout duplikat dihapus pada paket hasil audit.

### AUD-02 — Permission `actions: read` untuk CodeQL

**Tingkat:** Rendah (kompatibilitas/permission CI)  
**Tindakan:** Permission `actions: read` ditambahkan dengan tetap membatasi permission lain.

### AUD-03 — Filter karakter terminal belum mencakup semua Unicode format controls

**Tingkat:** Rendah  
**Lokasi:** `src/input.cpp`, fungsi `containsTerminalControl()`  
**Saran:** Bila aplikasi kelak menerima data pihak tidak tepercaya, tambahkan validasi UTF-8 dan kebijakan allowlist karakter/penolakan karakter format yang tidak diperlukan.

### AUD-04 — Riwayat Git tidak termasuk dalam ZIP

**Tingkat:** Batas cakupan penting  
**Temuan:** Tidak ada folder `.git`, sehingga commit lama, branch, tag, stash, dan remote lokal tidak dapat diperiksa.  
**Tindak lanjut:** Audit ulang riwayat Git dilakukan secara terpisah setelah repository tersedia melalui GitHub.

### AUD-05 — Pengamanan akun/repository belum dapat dibuktikan dari source

**Tingkat:** Pengaturan eksternal wajib  
**Tindak lanjut:** Periksa 2FA, sesi login, token, OAuth, collaborator, Secret scanning, Push protection, branch rules, dan pengaturan GitHub lainnya.

### AUD-06 — Lisensi belum dipilih pada audit awal

**Tingkat:** Administratif/publikasi  
**Tindak lanjut:** Kebijakan lisensi kemudian diperbarui untuk menggunakan MIT License melalui file root `LICENSE`; status pengenalan GitHub tetap harus diverifikasi setelah perubahan tersebut masuk ke `main`.

## 6. Addendum pemeriksaan repository publik — 12 Desember 2026

Pemeriksaan ulang dilakukan terhadap branch `main`, README terbaru, file proyek, branch yang tersedia, riwayat commit, Pull Request, dan GitHub Actions.

Temuan utama:

1. README terbaru menggunakan identitas pemilik repository melalui username, tetapi metadata `CITATION.cff` pada branch sebelum perbaikan ini masih mencantumkan nama lengkap pribadi.
2. Enam commit yang dapat dijangkau dari riwayat `main` menggunakan alamat email author dengan domain Gmail. Email pribadi tidak disalin ke README atau dokumen baru.
3. Draft LinkedIn telah dihapus dari tree `main`, tetapi versi historisnya masih dapat diakses melalui commit lama.
4. Audit isi file terbaru tidak menemukan pola umum NIM, alamat rumah, nomor telepon, password, API key, token, atau private key pada file yang diperiksa. Kesimpulan ini tidak mencakup semua salinan GitHub, fork, clone lokal, atau cache.
5. GitHub Actions Build and Test (Ubuntu, Windows, macOS Intel) serta CodeQL berhasil pada commit `0f68998`. Hasil ini spesifik terhadap SHA tersebut.
6. Konfigurasi VS Code sebelum perbaikan belum menyediakan debugger khusus MSVC dan Run Task Windows belum memakai wrapper `run.bat`.

### Tindak lanjut yang disiapkan

- Identitas metadata proyek diarahkan ke username `its-reinold`, bukan nama lengkap.
- MIT License disiapkan pada file `LICENSE`, `CITATION.cff`, README, dan kebijakan lisensi.
- Tasks dan debugger VS Code dipisahkan untuk MSVC dan GDB.
- Status validasi serta checklist pemeliharaan repository diperbarui.
- Prosedur history rewrite disediakan pada `docs/13_PANDUAN_REDAKSI_RIWAYAT_GIT.md`.

**Batas penting:** perubahan file terbaru tidak menghapus identitas dari commit historis. History rewrite harus dilakukan pada clone lokal dengan `git-filter-repo`, diikuti force-push seluruh branch/tag yang relevan dan permintaan bantuan GitHub Support untuk cache/PR refs bila memenuhi kebijakan GitHub.

## 7. Batas hasil audit

Audit ini tidak menjalankan CodeQL pada server GitHub, tidak memverifikasi seluruh pengaturan akun/repository, tidak memeriksa komputer tempat proyek dibuat, tidak membuktikan ketiadaan malware pada perangkat, dan tidak menjamin bahwa semua kemungkinan rahasia telah ditemukan.

Kesimpulan harus dibaca berdasarkan tanggal, SHA, cakupan, dan metode masing-masing pemeriksaan. Jangan menganggap satu laporan lama sebagai bukti bahwa repository saat ini telah bebas dari semua risiko.
