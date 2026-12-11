# 06 — Checklist publikasi GitHub

Dokumen ini adalah pemeriksaan sebelum repository diubah menjadi **Public**. Repository publik dapat disalin atau di-clone oleh siapa saja, sehingga pemeriksaan dilakukan sebelum push dan sebelum mengubah visibility.

## A. Pemeriksaan isi repository

- [ ] `README.md` menjelaskan tujuan, struktur, cara build, pengujian, dan batas aplikasi.
- [ ] Tidak ada NIM, alamat rumah, nomor telepon, email pribadi, credential, token, API key, atau informasi login.
- [ ] Tidak ada data kontainer, kapal, pemilik, pelanggan, atau transaksi operasional nyata.
- [ ] Data demo hanya menggunakan data ilustrasi pada laporan.
- [ ] Tidak ada PDF laporan dosen, rubrik nilai, screenshot pribadi, atau dokumen kampus yang tidak dimaksudkan untuk publik.
- [ ] Tidak ada direktori `build/`, executable, object file, log, dump, database lokal, maupun cache IDE.
- [ ] Tidak ada `.env`, `.envrc`, file konfigurasi lokal, private key, token, atau file credential.
- [ ] Tidak ada URL dengan parameter token, signed URL, atau query credential.
- [ ] Jika pernah ada credential di commit sebelumnya, credential sudah dicabut/dirotasi; menghapus file pada commit berikutnya saja tidak cukup.
- [ ] URL eksternal di README dan docs hanya menjadi referensi; tidak ada token/query credential di URL.
- [ ] Lisensi sudah diputuskan. Jika belum, baca `LICENSE_POLICY.md` dan jangan klaim bahwa proyek berlisensi open-source.

## B. Pemeriksaan lokal

Dari root folder proyek:

```bash
./test.sh
```

Pada Windows:

```powershell
.\test.bat
```

Lanjutkan dengan:

```bash
git diff --check
git status --short
```

Jika menggunakan Git sebelum initial commit:

```bash
git status --ignored --short
```

Pastikan `build/` ter-ignore dan tidak muncul sebagai file staged.

## C. Membuat repository lokal dan commit awal

Jalankan dari root proyek. Ganti URL remote dengan URL repository milik sendiri setelah repository kosong dibuat di GitHub.

```bash
git init
git branch -M main
git add .
git diff --cached --check
git status --short
git commit -m "Initial public release: port container management console"
```

Tambahkan remote dan push:

```bash
git remote add origin https://github.com/USERNAME/REPOSITORY.git
git push -u origin main
```

Jangan menyalin perintah tersebut sebelum mengganti `USERNAME/REPOSITORY` dengan URL milik sendiri.

## D. Pengaturan repository di GitHub

Setelah push pertama:

1. Periksa file yang tampil pada halaman repository dan buka `README.md`.
2. Pastikan branch default adalah `main`.
3. Aktifkan Actions dan pastikan workflow **Build and Test** berjalan.
4. Buka **Settings → Code security and analysis**. Untuk repository publik, periksa dan aktifkan Secret scanning, Push protection, serta Dependabot alerts. Push protection memblokir secret yang dikenali sebelum masuk melalui push; jangan mengandalkan fitur ini sebagai pengganti pemeriksaan manual.
5. Workflow `.github/workflows/codeql.yml` adalah **advanced setup** yang dikelola sebagai file. Biarkan workflow ini tetap ada dan periksa hasilnya pada tab **Security → Code scanning**. Jangan mengaktifkan CodeQL **default setup** di atas workflow advanced ini tanpa sengaja; GitHub menyatakan default setup dapat menonaktifkan konfigurasi advanced yang telah ada.
6. Aktifkan Dependabot alerts dan security updates jika tersedia. File `dependabot.yml` pada paket ini hanya meminta pembaruan GitHub Actions; Dependabot alerts adalah pengaturan repository yang terpisah.
7. Aktifkan private vulnerability reporting jika tersedia, agar laporan kerentanan dapat dikirim secara privat.
8. Pertimbangkan branch protection untuk `main`: pull request, status checks, dan larangan force-push. Untuk tugas individu ini sifatnya pilihan, tetapi membantu menjaga riwayat perubahan.
9. Jangan menonaktifkan pemeriksaan CI hanya agar workflow terlihat hijau.
10. Tentukan lisensi sebelum meminta orang lain menggunakan atau mengembangkan ulang kode.

Pengaturan repository tidak bisa diaktifkan hanya dengan menambahkan file konfigurasi. Secret scanning, Push protection, Dependabot alerts, private vulnerability reporting, dan branch protection harus diperiksa/diaktifkan dari pengaturan GitHub dengan hak admin. Dependabot untuk GitHub Actions membantu mengusulkan pembaruan action yang dipin; perubahan SHA tetap harus direview sebelum digabungkan. Referensi: [quickstart keamanan repository](https://docs.github.com/en/code-security/getting-started/quickstart-for-securing-your-repository), [push protection](https://docs.github.com/en/code-security/how-tos/secure-your-secrets/prevent-future-leaks/enable-push-protection), dan [CodeQL setup](https://docs.github.com/en/code-security/how-tos/find-and-fix-code-vulnerabilities/configure-code-scanning/configure-code-scanning).

## E. Setelah perubahan

Setiap perubahan kode sebaiknya melalui urutan:

```text
Edit source
   ↓
Run self-test
   ↓
Run sanitizer (jika GCC/Clang mendukung)
   ↓
Review diff dan file staged
   ↓
Commit kecil dengan pesan yang jelas
   ↓
Push branch
   ↓
Periksa CI dan CodeQL
   ↓
Merge ke main setelah lolos review
```

## F. Batas klaim publik

Jangan menyatakan aplikasi ini aman untuk produksi, terintegrasi real-time dengan COSCO/Tracktainer, atau telah diverifikasi di semua komputer. Pernyataan yang didukung adalah: proyek console edukatif C++17, memiliki validasi input, audit struktur, self-test, serta workflow CI/CodeQL yang dikonfigurasi dan menunggu hasil aktual dari GitHub setelah push. Jangan menyebut pipeline hijau sebelum run benar-benar berhasil.
