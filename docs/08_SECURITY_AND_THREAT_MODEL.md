# 08 — Security model dan batas perlindungan

## 1. Klasifikasi aplikasi

Aplikasi ini adalah program console C++17 yang berjalan secara lokal untuk demonstrasi akademik. Tidak ada backend, akun pengguna, database, file data runtime, koneksi internet, API carrier, atau telemetri.

Karena tidak ada server dan tidak ada autentikasi, istilah "secure" di sini berarti menerapkan baseline defensive programming pada input, transaksi, struktur pointer, proses build, dan publikasi source. Ini bukan sertifikasi keamanan dan bukan jaminan bebas kerentanan.

## 2. Aset yang perlu dilindungi

- Konsistensi pointer Parent–Child pada MLL-00.
- Konsistensi key dan status pada BST.
- Nilai `teuTerpakai` dan `totalBeratTon`.
- Integritas source code dan dokumentasi saat dipublikasikan.
- Privasi pemilik repository dan pihak lain: jangan memasukkan data pribadi/operasional.

## 3. Ancaman dan kontrol

| Ancaman | Kontrol yang diterapkan | Batas kontrol |
|---|---|---|
| Input sangat panjang | Reader baris dengan batas panjang (diukur dalam byte) | Tidak menggantikan validasi semua bentuk Unicode |
| Karakter kontrol/ANSI terminal | Byte kontrol ASCII ditolak pada input teks | Tidak dimaksudkan sebagai parser Unicode lengkap |
| Angka non-finite atau ekstrem | Validasi `isfinite`, rentang berat, kapasitas positif | Batas berat adalah batas simulasi, bukan standar industri |
| Nomor kontainer malformed | Normalisasi dan check digit ISO 6346 | Tidak memeriksa pendaftaran pemilik atau status carrier |
| Kode kapal aneh | Allowlist A-Z, angka, tanda hubung, panjang tertentu | Format ini adalah aturan aplikasi edukatif |
| Duplikasi registri | Key BST unik dan penolakan insert duplikat | Tidak ada sinkronisasi multi-user |
| Ownership Child/Parent ganda atau siklus pointer | Marker non-owning `ownerShip`/`ownerList`, penolakan insert node yang sudah dimiliki, pemeriksaan kardinalitas, dan Floyd cycle detection sebelum audit/traversal terkait | Penulisan pointer liar di luar ADT tetap dapat merusak memori; guard aplikasi bukan pemulihan umum dari memory corruption |
| Agregat tidak konsisten | Pre-check muat/bongkar, hitung ulang seluruh Child kapal asal dan tujuan sebelum transshipment, pre-validasi auto-unload, serta audit MLL-BST | Perbandingan berat agregat memakai toleransi relatif kecil untuk perhitungan `double`; audit dan test tidak menggantikan code review penuh |
| Kedalaman BST terlalu besar | Batas registri 500 node, diagnostik imbalance, dan satu post-order traversal untuk menghitung metrik tree | BST tetap dapat miring; tidak self-balancing dan biaya operasi key tetap mengikuti tinggi pohon |
| Kebocoran memori pointer | Destructor, cleanup MLL/BST, ownership tunggal, sanitizer tests | Raw pointers memerlukan kehati-hatian saat fitur dikembangkan |
| Rahasia ikut terunggah | `.gitignore`, checklist publikasi, CodeQL/CI workflow | Secret scanning/push protection harus diaktifkan pada GitHub bila tersedia |
| Bug masuk melalui perubahan | Self-test, CI lintas OS, CodeQL workflow | Workflow baru memberikan hasil setelah dijalankan di repository GitHub |

## 4. Aturan transaksi

Pemuatan melakukan validasi kapal, registri, status, ukuran, kardinalitas relasi, kapasitas TEU, berat, dan isi muatan sebelum Child dibuat dan pointer dimutasi.

Pembongkaran memastikan status/relasi serta agregat kapal dapat diterima sebelum Child dilepas. Transshipment menghitung ulang seluruh TEU dan berat Child pada kapal asal serta tujuan dan menolak transaksi bila salah satu agregat tidak sinkron sebelum melakukan detach. Hapus kapal memvalidasi ownership, kapasitas, dan agregat seluruh Child sebelum auto-unload.

Menu audit memeriksa pointer first/last, kode kapal unik, validitas Child, jumlah relasi aktif, status BST, kapasitas, agregat TEU/berat, dan urutan key BST.

## 5. Data dan privasi

- Data demo dalam source merupakan data ilustrasi.
- Data runtime hanya berada dalam memori proses.
- Program tidak meminta atau menyimpan NIM, alamat, nomor telepon, password, API key, token, atau email.
- Jangan memasukkan nomor kontainer operasional, nama pelanggan, dokumen pengapalan, atau data rahasia.
- Jangan mengunggah PDF komentar/nilai dosen atau laporan akademik yang tidak dimaksudkan untuk publik ke repository.

## 6. GitHub dan supply chain

Project menyiapkan:

- Workflow CI untuk build/test pada Ubuntu, Windows, dan macOS.
- Workflow CodeQL untuk analisis statis C++.
- Dependabot untuk pembaruan GitHub Actions.
- `.gitignore` untuk output build, credential umum, file lokal, log, dan database.
- `SECURITY.md` untuk pelaporan kerentanan.

Hasil CI dan CodeQL bersifat spesifik terhadap commit SHA yang memicu workflow. Setelah push atau pull request, periksa tab Actions dan pastikan SHA pada run sama dengan SHA yang sedang direview; keberhasilan commit sebelumnya tidak membuktikan commit baru lulus. Keberadaan file workflow saja juga bukan bukti bahwa job telah berhasil. Pengaturan Secret Scanning, push protection, branch protection, dan Dependabot alerts harus diaktifkan melalui pengaturan GitHub apabila tersedia.

## 7. Penggunaan yang tidak didukung

Jangan menggunakan aplikasi ini untuk:

- keputusan muat/bongkar operasional yang nyata;
- keselamatan pelayaran atau keselamatan pekerja;
- perhitungan bea cukai, manifest, berat legal, atau kepatuhan;
- pelacakan lokasi/ETA real-time;
- penyimpanan atau pemrosesan data pribadi/konfidensial;
- sistem multi-user atau server publik.

Untuk kebutuhan tersebut diperlukan analisis risiko, autentikasi/otorisasi, logging, database, backup, kontrol akses, enkripsi, API resmi, validasi domain, uji beban, dan audit profesional yang terpisah.
