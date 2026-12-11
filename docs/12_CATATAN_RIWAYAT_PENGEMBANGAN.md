# 12 — Catatan riwayat repository dan konvensi commit

## 1. Fakta riwayat yang dapat diverifikasi

Riwayat GitHub menunjukkan bahwa repository dimulai dengan satu commit yang hanya menambahkan README ringkas. Setelah itu, sebagian besar fondasi proyek masuk sebagai satu perubahan besar. Karena itu, riwayat remote yang tersedia memang tidak merekam seluruh tahapan pengerjaan sebelum snapshot besar tersebut dipublikasikan.

| Commit | Perubahan yang tercatat | Bukti pada riwayat |
|---|---|---|
| `71816c7` | Commit awal | 1 file, README, 2 baris ditambahkan |
| `31fe6c5` | Commit berjudul `Refactor modular application structure and harden repository` | 57 file berubah, 4.318 penambahan dan 2 penghapusan; sebagian besar source, struktur proyek, dokumentasi, konfigurasi build, workflow, dan tes masuk pada commit ini |
| `4ba14b6` | Perapian spasi dokumentasi rujukan BST | 1 file, 1 penambahan dan 1 penghapusan |
| `1fbd447` | Menjaga assertion self-test aktif pada build Release | 1 file, 3 penambahan |
| `72e3b4b` | Menyamakan penjelasan pembaca input dengan implementasi | 1 file, 1 penambahan dan 1 penghapusan |
| `f1e6216` | Merge pull request #1 | Menggabungkan perubahan proyek besar; statistik merge mencakup 57 file dan tidak boleh dihitung sebagai pekerjaan tambahan yang terpisah dari commit di dalam pull request |
| `66bbded` | Menjaga presisi berat dengan `double` | 13 file, 86 penambahan dan 36 penghapusan |
| `350782f` | Menjaga sisa berat positif kecil dan toleransi agregat | 9 file, 158 penambahan dan 9 penghapusan |

Dengan demikian, deskripsi yang paling akurat adalah: commit awal hanya berisi README; fondasi aplikasi dan sebagian besar berkas masuk sekaligus pada commit besar; kemudian ada beberapa commit perbaikan dan penguatan yang lebih terfokus. Judul commit besar menyebut refactor, tetapi statistik dan daftar berkas menunjukkan bahwa commit tersebut juga merupakan snapshot utama implementasi proyek yang tersedia pada remote.


## 2. Batas klaim

- Jangan menggambarkan snapshot besar sebagai bukti bahwa seluruh source ditulis dalam satu sesi.
- Jangan mengarang tahapan, tanggal, atau commit historis yang tidak tercatat.
- Jangan memecah atau mengubah commit lama hanya untuk membuat grafik riwayat tampak lebih bertahap.
- Gunakan commit graph GitHub sebagai catatan push yang dapat diverifikasi; gunakan dokumen desain dan pengujian untuk menjelaskan hasil pekerjaan yang ada.

## 3. Pola commit untuk perubahan berikutnya

Agar perubahan selanjutnya mudah ditinjau, satu commit sebaiknya mewakili satu tujuan teknis yang jelas. Contoh pola pesan:

| Prefix | Kegunaan | Contoh |
|---|---|---|
| `feat` | Menambah perilaku baru | `feat(report): add country recap` |
| `fix` | Memperbaiki bug/perilaku | `fix(input): reject unsupported container sizes` |
| `refactor` | Mengubah struktur tanpa mengubah tujuan fitur | `refactor(mll): centralize ship deletion` |
| `test` | Menambah atau merapikan pengujian | `test(mll): cover Parent deletion cases` |
| `docs` | Memperbarui penjelasan dan dokumentasi | `docs(adt): explain MLL and BST rationale` |
| `build` | Mengubah build atau pipeline | `build(ci): add sanitizer job` |

Jika satu perubahan menyentuh kode dan pengujian yang harus selalu sejalan, keduanya boleh berada dalam satu commit. Hindari mencampur perubahan kode yang tidak berhubungan hanya demi mengurangi jumlah commit.

## 4. Alur perubahan yang disarankan

1. Buat branch untuk satu tujuan perubahan.
2. Implementasikan perubahan dan tambahkan tes regresi.
3. Jalankan build dan self-test.
4. Periksa diff, dokumentasi, dan output test.
5. Gunakan pull request untuk memeriksa perubahan terhadap `main`.
6. Gabungkan setelah pemeriksaan berhasil dan riwayat perubahan dapat dipahami.

Catatan ini menjelaskan cara menafsirkan riwayat dan menjaga kualitas commit berikutnya; dokumen ini tidak mengubah atau merekonstruksi riwayat lama.
