# 08 — Security model dan batas perlindungan

## 1. Klasifikasi aplikasi

Aplikasi ini adalah program console C++17 yang berjalan secara lokal untuk demonstrasi akademik. Tidak ada backend, akun pengguna aplikasi, database, file data runtime, koneksi internet, API carrier, atau telemetri.

Karena tidak ada server dan tidak ada autentikasi aplikasi, istilah "secure" di sini berarti menerapkan baseline defensive programming pada input, transaksi, struktur pointer, proses build, dan publikasi source. Ini bukan sertifikasi keamanan dan bukan jaminan bebas kerentanan.

## 2. Aset yang perlu dilindungi

- Konsistensi pointer Parent–Child pada MLL-00.
- Konsistensi key dan status pada BST.
- Nilai `teuTerpakai` dan `totalBeratTon`.
- Integritas source code dan dokumentasi saat dipublikasikan.
- Privasi pemilik repository dan pihak lain: jangan memasukkan data pribadi/operasional.
- Identitas atribusi proyek: gunakan akun `its-reinold`; jangan menambahkan nama lengkap pribadi jika tidak diperlukan.

## 3. Ancaman dan kontrol

| Ancaman | Kontrol yang diterapkan | Batas kontrol |
|---|---|---|
| Input sangat panjang | Reader baris dengan batas panjang (diukur dalam byte) | Tidak menggantikan validasi semua bentuk Unicode |
| Karakter kontrol/ANSI terminal | Byte kontrol ASCII ditolak pada input teks | Tidak dimaksudkan sebagai parser Unicode lengkap |
| Angka non-finite atau ekstrem | Validasi `isfinite`, rentang berat, kapasitas positif | Batas berat adalah batas simulasi, bukan standar industri |
| Nomor kontainer malformed | Normalisasi dan check digit ISO 6346 | Tidak memeriksa pendaftaran pemilik atau status carrier |
| Kode kapal aneh | Allowlist A-Z, angka, tanda hubung, panjang tertentu | Format ini adalah aturan aplikasi edukatif |
| Duplikasi registri | Key BST unik dan penolakan insert duplikat | Tidak ada sinkronisasi multi-user |
| Relasi Child ganda | Pemeriksaan kardinalitas sebelum transaksi dan audit | Pointer memory corruption eksternal tidak ditangani sebagai kasus operasional |
| Agregat tidak konsisten | Pre-check transaksi dan audit MLL-BST | Audit tidak menggantikan code review dan test coverage penuh |
| Kedalaman BST terlalu besar | Batas registri 500 node dan diagnostik imbalance | BST tetap dapat miring; tidak self-balancing |
| Kebocoran memori pointer | Destructor, cleanup MLL/BST, ownership tunggal, sanitizer tests | Raw pointers memerlukan kehati-hatian saat fitur dikembangkan |
| Rahasia ikut terunggah | `.gitignore`, checklist publikasi, CodeQL/CI workflow | Secret scanning/push protection harus diperiksa/diaktifkan pada GitHub bila tersedia |
| Bug masuk melalui perubahan | Self-test, CI lintas OS, CodeQL workflow | Hasil hanya berlaku pada commit yang benar-benar diuji |
| Identitas pribadi di metadata | CITATION dan copyright memakai username `its-reinold` | Riwayat commit lama harus ditangani terpisah melalui history rewrite |

## 4. Aturan transaksi

Pemuatan melakukan validasi kapal, registri, status, ukuran, kardinalitas relasi, kapasitas TEU, berat, dan isi muatan sebelum Child dibuat dan pointer dimutasi.

Pembongkaran dan transshipment memastikan status/relasi serta agregat kapal dapat diterima sebelum Child dilepas. Hapus kapal memvalidasi seluruh Child sebelum auto-unload.

Menu audit memeriksa pointer first/last, kode kapal unik, validitas Child, jumlah relasi aktif, status BST, kapasitas, agregat TEU/berat, dan urutan key BST.

## 5. Data dan privasi

- Data demo dalam source merupakan data ilustrasi.
- Data runtime hanya berada dalam memori proses.
- Program tidak meminta atau menyimpan NIM, alamat, nomor telepon, password, API key, token, atau email.
- Jangan memasukkan nomor kontainer operasional, nama pelanggan, dokumen pengapalan, atau data rahasia.
- Jangan mengunggah PDF komentar/nilai dosen atau laporan akademik yang tidak dimaksudkan untuk publik.
- Metadata atribusi saat ini menggunakan akun proyek `its-reinold`, bukan nama lengkap pribadi.
- Email author yang terlanjur tercatat pada commit historis tidak dihapus hanya dengan mengubah README atau file sitasi terbaru. Periksa [panduan redaksi riwayat Git](13_PANDUAN_REDAKSI_RIWAYAT_GIT.md).

## 6. GitHub dan supply chain

Project menyiapkan:

- Workflow CI untuk build/test pada Ubuntu, Windows, dan macOS.
- Workflow CodeQL untuk analisis statis C++.
- Dependabot untuk pembaruan GitHub Actions.
- `.gitignore` untuk output build, credential umum, file lokal, log, dan database.
- `SECURITY.md` untuk pelaporan kerentanan.
- MIT License pada file root `LICENSE`.

Workflow CI dan CodeQL berhasil pada commit `0f68998` di branch `main` (11 Desember 2026 UTC). Hasil tersebut harus dibedakan dari hasil untuk commit berikutnya. Keberhasilan workflow tidak menyatakan bahwa semua alert atau kerentanan sudah tidak ada.

Pengaturan Secret Scanning, Push Protection, branch protection, private vulnerability reporting, dan Dependabot alerts harus diperiksa/diaktifkan melalui Settings GitHub bila tersedia. Hasil pengaturan akun tidak dapat disimpulkan dari source code.

## 7. Penggunaan yang tidak didukung

Jangan menggunakan aplikasi ini untuk:

- keputusan muat/bongkar operasional yang nyata;
- keselamatan pelayaran atau keselamatan pekerja;
- perhitungan bea cukai, manifest, berat legal, atau kepatuhan;
- pelacakan lokasi/ETA real-time;
- penyimpanan atau pemrosesan data pribadi/konfidensial;
- sistem multi-user atau server publik.

Untuk kebutuhan tersebut diperlukan analisis risiko, autentikasi/otorisasi, logging, database, backup, kontrol akses, enkripsi, API resmi, validasi domain, uji beban, dan audit profesional yang terpisah.
