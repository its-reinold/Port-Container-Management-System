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

## Validasi pascarefactor modul aplikasi (11 Desember 2026)

| Pemeriksaan | Hasil |
|---|---|
| Build modularisasi dengan GCC 14.2.0, warnings-as-errors | Lulus |
| CTest pascarefactor (GCC) | 1/1 test passed |
| Build modularisasi dengan Clang 17.0.0, warnings-as-errors | Lulus |
| CTest pascarefactor (Clang) | 1/1 test passed |
| GCC AddressSanitizer + UndefinedBehaviorSanitizer pascarefactor | 1/1 test passed; tidak ada laporan sanitizer pada skenario uji |

Pemisahan modul hanya memindahkan implementasi metode ke file yang lebih spesifik; public API `Application`, aturan bisnis, MLL-00, dan BST dipertahankan.

## Batas verifikasi

Build dan pengujian lokal di atas dijalankan pada Linux dengan GCC 14.2.0 serta Clang 17.0.0. Konfigurasi Windows/MinGW/MSVC dan macOS/Clang disertakan pada workflow GitHub Actions, tetapi belum dijalankan pada mesin Windows atau macOS. Workflow tersebut baru menghasilkan bukti lintas-OS setelah diunggah dan dieksekusi oleh GitHub.

Workflow CI dan CodeQL baru akan menghasilkan hasil setelah project diunggah ke repository GitHub dan Actions berjalan. Jangan mengklaim badge CI/CodeQL aktif sebelum hasil tersebut benar-benar muncul.

Self-test dan sanitizer memberikan bukti terhadap skenario yang dijalankan, bukan bukti bahwa semua kombinasi input bebas dari bug atau kerentanan. Jalankan ulang test pada komputer sendiri sebelum demo atau pengumpulan.

## Perubahan presisi berat

- Seluruh field berat pada model kapal, kontainer, registri BST, dan rekap negara menggunakan `double`.
- Input berat dipertahankan sebagai `double` tanpa narrowing cast ke `float`.
- Batas simulasi per kontainer ditetapkan 30,0 ton; nilai di atasnya ditolak saat input.
- Regresi presisi desimal menguji agregat 0.1 + 0.2 = 0.30 ton dan sisa 0.20 ton setelah pembongkaran 0.1 ton. Status hasil build/CI untuk perubahan ini dicatat setelah workflow branch selesai.

## Validasi sisa berat positif kecil

- Toleransi audit agregat disesuaikan dengan skala nilai `double`, bukan toleransi absolut `0.0001` yang dapat menutupi selisih kecil.
- Pembongkaran, penghapusan permanen, dan transshipment hanya menormalkan residu negatif kecil akibat pembulatan; residu positif kecil tetap disimpan.
- Regression tests mencakup sisa 0.00003 ton pada tiga jalur transaksi, input positif `1e-50`, dan akumulasi 500 kontainer × 0.1 ton.
- Hasil CI untuk perubahan ini akan dicatat setelah workflow branch selesai.
