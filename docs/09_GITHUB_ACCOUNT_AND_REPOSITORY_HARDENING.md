# 09 — Pengamanan akun dan repository GitHub

Panduan ini melengkapi hardening kode aplikasi. Pengamanan akun GitHub dan hak akses repository tidak dapat dilakukan hanya dengan mengubah source C++.

## 1. Lindungi akun pemilik

1. Gunakan password unik dan kuat yang disimpan pada password manager. Jangan memakai password yang sama dengan email, kampus, atau layanan lain.
2. Aktifkan autentikasi dua faktor (2FA). Gunakan aplikasi TOTP sebagai metode utama, lalu tambahkan passkey atau security key sebagai metode cadangan bila tersedia.
3. Simpan recovery codes secara offline atau di password manager. Jangan pernah menyimpan recovery codes, password, private key, atau token di repository.
4. Periksa sesi/perangkat yang masih login, SSH keys, GPG keys, personal access tokens (PAT), serta aplikasi OAuth/GitHub Apps yang telah diberi akses. Cabut yang tidak dikenal atau tidak lagi digunakan.
5. Untuk PAT yang memang diperlukan, pilih fine-grained token, batasi ke repository dan izin minimum, beri masa berlaku, dan cabut token setelah selesai. Jangan pernah menaruh token di URL remote, file konfigurasi proyek, skrip, issue, atau chat publik.
6. Waspadai halaman login palsu, email undangan repository, permintaan re-authorization, aplikasi GitHub yang tidak dikenal, dan file proyek yang meminta menjalankan perintah istimewa. Jangan menyetujui permintaan OAuth hanya karena tampilannya menyerupai GitHub.

## 2. Identitas publik proyek

- Username pemilik repository adalah identitas atribusi publik yang dipertahankan: `its-reinold`.
- Metadata sitasi dan copyright menggunakan username tersebut, bukan nama lengkap pribadi.
- Commit baru sebaiknya menggunakan email GitHub noreply yang ditampilkan pada pengaturan email akun.
- Email noreply melindungi alamat pribadi pada metadata commit baru, tetapi tidak menghapus email dari commit lama.
- Penggantian metadata historis memerlukan history rewrite. Ikuti dokumen `docs/13_PANDUAN_REDAKSI_RIWAYAT_GIT.md`; jangan mencoba membersihkannya dengan sekadar mengubah `git config`.

## 3. Batasi akses repository

Buka **Settings → Collaborators and teams**. Berikan akses hanya kepada akun yang benar-benar diperlukan. Gunakan izin paling rendah; jangan memberikan Admin atau Maintain bila Write sudah cukup. Hapus collaborator yang tidak lagi bekerja pada proyek.

Untuk repository publik, siapa pun dapat membaca dan mengunduh source. Pengaturan akses tidak menjadikan source publik menjadi privat. Jangan unggah data manifest nyata, nomor kontainer operasional, data pelanggan, dokumen kampus yang bersifat privat, atau informasi identitas.

## 4. Kunci perubahan branch utama

Buka **Settings → Rules → Rulesets** (atau pengaturan branch protection yang tersedia), lalu buat aturan untuk branch default `main`:

- wajib melalui Pull Request untuk perubahan ke `main`;
- wajib lulus status check CI sebelum merge;
- wajibkan review dari orang tepercaya selain pembuat perubahan bila ada reviewer kedua;
- dismiss approval lama ketika commit baru ditambahkan;
- wajibkan semua percakapan review diselesaikan;
- blokir force push dan penghapusan branch;
- batasi bypass ruleset, termasuk oleh administrator, kecuali benar-benar dibutuhkan.

Nama status check yang harus dipilih mengikuti nama job/run yang benar-benar muncul setelah workflow berjalan. Untuk repository individu, aturan yang mewajibkan reviewer kedua dapat menghalangi merge; gunakan status check wajib dan jangan memberi akses tulis kepada orang yang tidak dipercaya.

## 5. Atur GitHub Actions dan perlindungan kode

Pada **Settings → Actions → General**:

- batasi penggunaan Actions ke GitHub-owned dan Actions terverifikasi/terpilih yang dibutuhkan proyek;
- bila opsi tersedia, wajibkan action memakai full-length commit SHA;
- pertahankan izin `GITHUB_TOKEN` seminimal mungkin;
- jangan memberikan secrets atau token tulis ke workflow yang menjalankan kode dari Pull Request fork;
- jangan mengganti trigger `pull_request` menjadi `pull_request_target` untuk menjalankan build/test atas source dari fork.

Workflow proyek ini menggunakan `actions/checkout` dan `github/codeql-action` yang dipin ke full commit SHA, `persist-credentials: false`, serta permission eksplisit seminimal mungkin. Pin SHA mengurangi risiko tag action dipindahkan, tetapi tidak menghilangkan seluruh risiko supply chain; periksa dan perbarui SHA melalui Dependabot serta review perubahan sebelum merge.

Pada **Settings → Code security and analysis** atau **Security → Code security**, aktifkan bila tersedia:

- Secret scanning dan Push protection;
- Code scanning / CodeQL;
- Dependabot alerts;
- Dependabot security updates;
- private vulnerability reporting.

Fitur yang tersedia dapat bergantung pada jenis repository, akun, organisasi, dan paket GitHub. Setelah konfigurasi, periksa tab **Security** dan **Actions** untuk memastikan scan benar-benar berjalan dan tidak hanya memiliki file konfigurasi.

## 6. Pemeriksaan sebelum push

Dari folder repository lokal:

```bash
git status --short
git diff --cached --stat
git ls-files
```

Pastikan hanya source, dokumentasi publik, konfigurasi build, dan workflow yang memang ingin dipublikasikan yang masuk ke staging. Periksa juga file tersembunyi, `.vscode`, folder hasil build, arsip, dokumen tugas, hasil tangkapan layar, dan file lokal.

## 7. Batas jaminan

Tidak ada susunan folder, `.gitignore`, atau source C++ yang dapat menjamin akun/repository tidak akan pernah diambil alih. Risiko tersebut juga bergantung pada keamanan email pemulihan, perangkat, browser, sesi login, token, aplikasi OAuth, collaborator, pengaturan GitHub, dan kebiasaan pemilik repository. Gunakan pengamanan berlapis dan periksa aktivitas akun secara berkala.
