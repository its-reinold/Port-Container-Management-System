# 13 — Panduan redaksi identitas pada riwayat Git

## 1. Tujuan dan batas

Panduan ini digunakan untuk mengganti nama author/committer dan email pribadi yang sudah tercatat pada commit historis repository dengan identitas publik proyek:

- Nama publik: `its-reinold`
- Email commit publik: `179746452+its-reinold@users.noreply.github.com`

Nama proyek dan username pemilik repository tetap dipertahankan. Nama lengkap pribadi dan email pribadi tidak perlu dicantumkan di file metadata baru.

**Penting:** mengubah `git config user.name`, `git config user.email`, README, atau `CITATION.cff` hanya memperbaiki commit/file berikutnya. Tindakan itu tidak menghapus metadata dari commit lama.

## 2. Dampak history rewrite

History rewrite akan:

- mengubah SHA commit yang metadata-nya direvisi dan seluruh commit turunannya;
- mengubah referensi branch/tag yang ditulis ulang;
- membuat Pull Request lama kehilangan atau berubah diff/commit reference;
- memerlukan force-push;
- mengharuskan collaborator membuang clone lama atau membersihkannya sebelum push lagi;
- tidak otomatis menghapus data dari fork, clone milik orang lain, cache GitHub, atau referensi Pull Request yang hanya dapat dibersihkan oleh GitHub Support.

Baca terlebih dahulu panduan resmi GitHub:  
[Removing sensitive data from a repository](https://docs.github.com/en/authentication/keeping-your-account-and-data-secure/removing-sensitive-data-from-a-repository).

Lakukan prosedur ini hanya saat tidak ada orang lain yang sedang melakukan push ke repository.

## 3. Atur identitas commit mendatang

Periksa email noreply yang ditampilkan pada **GitHub → Settings → Emails**. Gunakan alamat noreply akun yang benar-benar ditampilkan di sana.

Contoh dari metadata commit terbaru repository:

```powershell
git config --global user.name "its-reinold"
git config --global user.email "179746452+its-reinold@users.noreply.github.com"
git config --local user.name "its-reinold"
git config --local user.email "179746452+its-reinold@users.noreply.github.com"
git config --show-origin --get user.name
git config --show-origin --get user.email
```

Konfigurasi ini hanya berlaku untuk commit mendatang. Jangan menyalin alamat email pribadi ke file repository.

## 4. Buat salinan mirror khusus untuk pembersihan

Tutup VS Code atau semua proses Git yang sedang memakai repository lama. Buka PowerShell di lokasi kerja terpisah:

```powershell
git clone --mirror https://github.com/its-reinold/Port-Container-Management-System.git Port-Container-Management-System-redaction.git
cd Port-Container-Management-System-redaction.git
```

Mirror clone dipakai agar seluruh branch dan tag yang dapat di-clone ikut diperiksa, bukan hanya branch `main`.

Pastikan versi `git-filter-repo` minimal 2.47:

```powershell
git filter-repo --version
```

Jika belum tersedia, install versi terbaru mengikuti petunjuk resmi proyek `newren/git-filter-repo` atau package manager tepercaya.

## 5. Identifikasi metadata lama secara lokal

Jalankan:

```powershell
git log --all --format="%an <%ae>%n%cn <%ce>" | Sort-Object -Unique
```

Periksa semua pasangan nama/email author dan committer. Jangan mempublikasikan hasil ini dalam issue, README, atau dokumen repository.

Buat file mailmap di luar mirror repository, misalnya `../author.mailmap`. Isi placeholder berikut dengan nama dan email lama yang benar-benar ditemukan pada output lokal:

```text
its-reinold <179746452+its-reinold@users.noreply.github.com> Reinold <179746452+its-reinold@users.noreply.github.com>
its-reinold <179746452+its-reinold@users.noreply.github.com> Reinold <OLD-PRIVATE-EMAIL>
```

Baris pertama menormalkan nama author/committer lama yang sudah memakai GitHub noreply. Baris kedua mengganti nama dan alamat lama yang memakai email pribadi. Jika ditemukan variasi nama author atau committer lain, tambahkan satu baris mapping untuk setiap pasangan identitas yang perlu diubah. Simpan file mailmap di luar folder repository dan jangan pernah commit atau push file tersebut.

## 6. Siapkan redaksi isi file historis dan jalankan rewrite

`mailmap` hanya mengubah metadata author/committer. Ia tidak menghapus nama/email yang pernah tersimpan sebagai teks di file pada commit lama. Karena metadata sitasi versi terdahulu pernah memuat nama lengkap, siapkan juga file penggantian teks di luar mirror, misalnya `../replace-text.txt`.

Contoh isi dengan placeholder (isi nama/email lama secara lokal; jangan commit atau unggah file ini):

```text
literal:FULL_PERSONAL_NAME==>its-reinold
literal:OLD_PRIVATE_EMAIL==>its-reinold
```

Setiap baris mengganti string lama secara literal pada isi file teks dari seluruh riwayat yang diproses. Bila pemeriksaan menemukan nama/email lama di pesan commit atau annotated tag, buat file terpisah `../replace-message.txt` dengan format penggantian yang sama. File tersebut hanya diperlukan jika pesan commit/tag memang memuat identitas pribadi.

Dari folder mirror, jalankan:

```powershell
git filter-repo --sensitive-data-removal --mailmap ../author.mailmap --replace-text ../replace-text.txt --force
```

Jika pesan commit/tag juga perlu dibersihkan:

```powershell
git filter-repo --sensitive-data-removal --mailmap ../author.mailmap --replace-text ../replace-text.txt --replace-message ../replace-message.txt --force
```

Perintah ini menulis ulang metadata author/committer yang cocok dengan mapping dan mengganti teks lama pada snapshot file. Semua commit turunan yang terdampak akan memperoleh SHA baru. Pastikan output selesai tanpa error.

Periksa ulang seluruh metadata:

```powershell
git log --all --format="%an <%ae>%n%cn <%ce>" | Sort-Object -Unique
```

Pastikan tidak ada lagi email lama atau nama author pribadi yang hendak disembunyikan. Verifikasi juga bahwa seluruh branch yang diharapkan masih ada:

```powershell
git branch --all
git tag --list
```

Jangan lanjut ke force-push sebelum hasil lokal benar-benar diperiksa. Jika hasil salah, buang folder mirror ini dan mulai lagi dari clone baru; jangan push hasil yang belum diverifikasi.

## 7. Hubungkan ulang remote dan force-push ke GitHub

`git-filter-repo` dapat menghapus remote `origin` sebagai pengaman agar hasil rewrite tidak ter-push tanpa pemeriksaan. Setelah metadata hasil rewrite diverifikasi, cek remote:

```powershell
git remote -v
```

Jika `origin` tidak ada, tambahkan kembali:

```powershell
git remote add origin https://github.com/its-reinold/Port-Container-Management-System.git
git remote -v
```

Repository memiliki branch `main` yang dilindungi. Sebelum push, pemilik harus meninjau **Settings → Rules → Rulesets** atau **Settings → Branches** dan sementara mengizinkan force-push pada branch yang memang perlu diperbarui. Jangan menghapus perlindungan lebih luas daripada yang diperlukan.

Setelah hasil rewrite diverifikasi:

```powershell
git push --force --mirror origin
```

Gunakan perintah mirror hanya dari mirror clone yang memang dibuat untuk prosedur ini dan setelah seluruh ref lokal diverifikasi. Perintah tersebut memperbarui semua ref yang dapat ditulis, bukan hanya `main`.

GitHub menolak pembaruan pada `refs/pull/*` karena referensi tersebut read-only. Penolakan tersebut memang dapat muncul. Branch/tag normal lain tidak boleh gagal diperbarui; selidiki kegagalan selain `refs/pull/*` sebelum menyatakan selesai.

Segera pulihkan aturan branch protection/ruleset setelah push. Jalankan ulang CI dan CodeQL pada branch `main` yang baru.

## 8. Pembersihan cache dan Pull Request lama

Setelah rewrite dan push berhasil:

1. Catat daftar ref Pull Request yang terdampak dari output `git-filter-repo`, bila tersedia.
2. Catat first changed commit yang dilaporkan oleh tool.
3. Hubungi [GitHub Support](https://support.github.com/) untuk meminta bantuan menghapus cached views dan references yang masih menampilkan metadata pribadi, sesuai kebijakan GitHub.
4. Jangan menganggap commit lama sudah sepenuhnya hilang hanya karena halaman branch `main` sudah berubah.
5. Periksa forks yang diketahui. Pemilik fork harus membersihkan salinannya sendiri; repository pemilik tidak dapat menghapus clone milik pihak lain.

GitHub Support hanya membantu penghapusan data yang memenuhi kebijakan sensitive-data removal. Keputusan akhir berada pada GitHub Support.

## 9. Setelah pembersihan

- Clone ulang repository bersih untuk pekerjaan berikutnya; jangan push dari clone lama.
- Atur username/email Git baru sesuai bagian 3.
- Pastikan email pribadi tidak kembali dipakai oleh IDE atau Git GUI.
- Periksa metadata commit baru sebelum push.
- Pertahankan branch protection setelah proses selesai.
- Simpan mailmap lokal secara aman atau hapus setelah proses berhasil; jangan masukkan ke repository.

## 10. Batas otomatisasi

Prosedur ini memerlukan akses ke clone Git lokal, instalasi `git-filter-repo`, pengaturan branch protection, dan force-push menggunakan kredensial pemilik. Koneksi GitHub repository tidak memberi akses ke folder kerja/credential Git lokal milik pemilik akun. Karena itu history rewrite harus dijalankan dari komputer pemilik, dengan hasil diperiksa sebelum dikirim ke GitHub.
