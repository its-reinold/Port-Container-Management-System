# 12 — Catatan riwayat repository dan konvensi commit

## 1. Cara membaca riwayat yang tersedia

Riwayat GitHub mencatat commit yang benar-benar dikirim ke repository, bukan seluruh sesi pengembangan lokal. Riwayat yang tersedia memperlihatkan satu commit awal yang sangat ringkas, kemudian snapshot proyek yang lebih lengkap masuk sebagai perubahan terkonsolidasi. Sesudah itu terdapat commit terpisah untuk refactor struktur, perapian dokumentasi/pembaca input, dan perbaikan presisi berat.

Dengan demikian, riwayat remote tidak merekam setiap tahap yang mungkin dikerjakan sebelum source dipublikasikan. Riwayat tersebut juga tidak cukup untuk menyimpulkan durasi, urutan harian, atau jumlah sesi pengembangan lokal.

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
