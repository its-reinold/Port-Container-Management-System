# 06 — Checklist pemeliharaan repository publik

Repository ini sudah berstatus **Public**. Dokumen ini digunakan sebagai checklist pemeliharaan berkelanjutan dan pemeriksaan sebelum setiap pembaruan, bukan sebagai panduan awal untuk mengubah visibility.

## A. Pemeriksaan setiap perubahan

- [ ] Perubahan hanya mencakup source, dokumentasi, atau konfigurasi yang memang dituju.
- [ ] Tidak ada NIM, nama lengkap yang tidak ingin dipublikasikan, alamat rumah, nomor telepon, email pribadi, kredensial, token, atau informasi login.
- [ ] Tidak ada data kontainer, kapal, pemilik, pelanggan, atau transaksi operasional nyata.
- [ ] Data demo tetap merupakan data ilustrasi.
- [ ] Tidak ada PDF laporan dosen, rubrik nilai, screenshot pribadi, atau dokumen kampus yang tidak dimaksudkan untuk publik.
- [ ] Tidak ada direktori `build/`, executable, object file, log, dump, database lokal, cache IDE, atau file workspace pribadi.
- [ ] Tidak ada `.env`, private key, token, atau file credential.
- [ ] Tidak ada URL dengan parameter token, signed URL, atau query credential.
- [ ] Jika credential pernah ter-commit, revoke/rotate credential tersebut; menghapus file pada commit berikutnya saja tidak cukup.
- [ ] Lisensi root tetap `MIT` dan copyright notice tidak terhapus.

## B. Pemeriksaan lokal sebelum commit/push

Dari root folder proyek:

```bash
git status --short
git diff --check
git diff --stat
git ls-files
```

Periksa staged changes sebelum commit:

```bash
git diff --cached --check
git diff --cached --stat
git diff --cached
```

Jalankan test:

Windows:
```powershell
.\test.bat
```

Linux/macOS:
```bash
./test.sh
```

Pastikan folder `build/` di-ignore dan tidak muncul sebagai file staged.

## C. Verifikasi GitHub Actions

1. Buka tab **Actions** dan cari workflow **Build and Test**.
2. Pastikan job Ubuntu, Windows, dan macOS untuk commit terbaru telah selesai.
3. Buka workflow **CodeQL Security Analysis** untuk SHA yang sama.
4. Periksa tab **Security → Code scanning** untuk melihat alert aktual; status workflow success saja tidak berarti daftar alert kosong.
5. Jangan mengklaim pipeline hijau berdasarkan commit lama.

## D. Pengaturan keamanan GitHub yang harus ditinjau

Pada **Settings → Code security and analysis** atau menu **Security** yang tersedia:

- Periksa Secret scanning dan Push protection.
- Aktifkan/konfirmasi Dependabot alerts dan security updates jika tersedia.
- Periksa private vulnerability reporting.
- Periksa Rulesets/branch protection untuk `main`.
- Pastikan force-push dan penghapusan branch utama dibatasi, kecuali selama prosedur pemeliharaan khusus yang disetujui.
- Tinjau collaborator, PAT, SSH/GPG keys, sesi login, dan aplikasi OAuth/GitHub Apps secara berkala.

Fitur yang tersedia dapat bergantung pada paket dan pengaturan repository. File workflow atau konfigurasi source tidak otomatis mengaktifkan pengaturan akun/repository.

## E. Privasi dan riwayat Git

- [ ] Metadata publik menggunakan identitas proyek `its-reinold`, bukan nama lengkap pribadi.
- [ ] Commit baru memakai email GitHub noreply yang telah diverifikasi.
- [ ] Riwayat lama telah diperiksa pada seluruh branch dan tag.
- [ ] Jangan menganggap menghapus file dari `main` akan menghapus salinan historis.
- [ ] Jika diperlukan history rewrite, gunakan prosedur terencana pada [docs/13_PANDUAN_REDAKSI_RIWAYAT_GIT.md](13_PANDUAN_REDAKSI_RIWAYAT_GIT.md) dan koordinasikan clone, branch, Pull Request, serta GitHub Support.

## F. Batas klaim publik

Jangan menyatakan aplikasi aman untuk produksi, terintegrasi real-time dengan COSCO/Tracktainer, atau terverifikasi pada semua komputer. Pernyataan yang didukung adalah: proyek console edukatif C++17, memiliki validasi input, audit struktur, self-test, serta workflow CI/CodeQL yang dapat diperiksa berdasarkan commit tertentu.
