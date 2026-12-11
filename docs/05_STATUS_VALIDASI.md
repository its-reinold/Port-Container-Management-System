# 05 — Status validasi paket

## Lingkungan verifikasi lokal

- Compiler utama: GCC 14.2.0
- Compiler tambahan: Clang 17.0.0
- Bahasa: C++17
- Build system: CMake 3.31.6
- Compiler flags GCC/Clang: `-Wall -Wextra -Wpedantic -Wshadow -Werror`
- Pengujian: CTest + self-test alur console
- Sanitizer: AddressSanitizer dan UndefinedBehaviorSanitizer pada build GCC terpisah

## Hasil uji saat paket dipersiapkan

| Pemeriksaan | Hasil |
|---|---|
| Build source console GCC 14.2.0 dengan warnings-as-errors | Lulus |
| Build self-test GCC 14.2.0 dengan warnings-as-errors | Lulus |
| CTest GCC 14.2.0 | 1/1 test passed |
| Build source dan self-test Clang 17.0.0 dengan warnings-as-errors | Lulus |
| CTest Clang 17.0.0 | 1/1 test passed |
| Build dan CTest dengan AddressSanitizer + UndefinedBehaviorSanitizer (GCC) | 1/1 test passed; tidak ada laporan sanitizer pada skenario uji |
| Validasi nomor kontainer dan check digit | Lulus |
| Contoh `CCLU7283610` yang check digit-nya tidak cocok | Ditolak sesuai validator |
| Kode kapal valid dan tidak valid | Lulus |
| Input teks terlalu panjang | Ditolak dan sisa baris dibuang |
| Input berisi karakter kontrol terminal | Ditolak |
| Input double non-finite, negatif, memiliki trailing text, atau melebihi 30,0 ton | Ditolak |
| Insert/search/duplicate/delete BST | Lulus |
| Diagnostik pohon miring | Lulus |
| Insert/detach/cleanup MLL | Lulus |
| Load demo dan audit awal | Lulus |
| Alur tambah kapal → registrasi → muat → audit → bongkar → audit | Lulus |
| Kapasitas tidak cukup dan registrasi duplikat | Ditolak; audit tetap lulus |
| Transshipment → bongkar → delete kontainer → delete kapal | Lulus; audit setelah transaksi lolos |

## Validasi pascarefactor modul aplikasi

| Pemeriksaan | Hasil |
|---|---|
| Build modularisasi dengan GCC 14.2.0, warnings-as-errors | Lulus |
| CTest pascarefactor (GCC) | 1/1 test passed |
| Build modularisasi dengan Clang 17.0.0, warnings-as-errors | Lulus |
| CTest pascarefactor (Clang) | 1/1 test passed |
| GCC AddressSanitizer + UndefinedBehaviorSanitizer pascarefactor | 1/1 test passed; tidak ada laporan sanitizer pada skenario uji |

Pemisahan modul hanya memindahkan implementasi metode ke file yang lebih spesifik; public API `Application`, aturan bisnis, MLL-00, dan BST dipertahankan.

## Verifikasi GitHub Actions pada commit terbaru yang telah diperiksa

**Commit:** `0f68998` — branch `main` — 11 Desember 2026 UTC.

| Workflow/job | Hasil |
|---|---|
| Build and Test — Ubuntu | Success |
| Build and Test — Windows | Success |
| Build and Test — macOS Intel | Success |
| CodeQL Security Analysis — Analyze C++ | Success |

Tautan run:
- [Build and Test](https://github.com/its-reinold/Port-Container-Management-System/actions/runs/48842150929)
- [CodeQL Security Analysis](https://github.com/its-reinold/Port-Container-Management-System/actions/runs/48842151001)

Status di atas hanya berlaku untuk commit `0f68998`. Setelah perubahan berikutnya digabungkan, periksa run baru yang menggunakan SHA terbaru. Keberhasilan proses CodeQL tidak dengan sendirinya menyatakan bahwa tidak ada alert atau seluruh kemungkinan kerentanan telah ditemukan.

## Batas verifikasi

Build dan pengujian lokal yang tercantum di atas merupakan hasil pada lingkungan Linux dengan GCC 14.2.0 serta Clang 17.0.0. Hasil build Windows dan macOS harus dibaca dari job GitHub Actions, bukan disimpulkan dari build Linux.

Self-test dan sanitizer memberikan bukti terhadap skenario yang dijalankan, bukan bukti bahwa semua kombinasi input bebas dari bug atau kerentanan. Jalankan ulang test pada komputer sendiri sebelum demo atau pengumpulan.

## Perubahan presisi berat

- Seluruh field berat pada model kapal, kontainer, registri BST, dan rekap negara menggunakan `double`.
- Input berat dipertahankan sebagai `double` tanpa narrowing cast ke `float`.
- Batas simulasi per kontainer ditetapkan 30,0 ton; nilai di atasnya ditolak saat input.
- Regresi presisi desimal menguji agregat 0.1 + 0.2 = 0.30 ton dan sisa 0.20 ton setelah pembongkaran 0.1 ton.

## Validasi sisa berat positif kecil

- Toleransi audit agregat disesuaikan dengan skala nilai `double`, bukan toleransi absolut `0.0001` yang dapat menutupi selisih kecil.
- Pembongkaran, penghapusan permanen, dan transshipment hanya menormalkan residu negatif kecil akibat pembulatan; residu positif kecil tetap disimpan.
- Regression tests mencakup sisa 0.00003 ton pada tiga jalur transaksi, input positif `1e-50`, dan akumulasi 500 kontainer × 0.1 ton.
- Self-test tambahan memeriksa pengelompokan pemilik/negara yang mengabaikan kapitalisasi ASCII dan spasi berlebih, urutan validasi ukuran kontainer, primitif penghapusan Parent, dan pemisahan menu referensi eksternal.
