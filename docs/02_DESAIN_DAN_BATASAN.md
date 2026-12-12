# 02 — Desain struktur data dan batas implementasi

## 1. Model Multi Linked List MLL-00

MLL-00 memodelkan hubungan Parent–Child: satu Parent menyimpan satu kapal dan setiap Child mewakili kontainer yang sedang aktif dimuat pada kapal tersebut.

| Elemen | Data dan pointer | Tanggung jawab |
|---|---|---|
| `ListKapal` | `first`, `last` | Mengelola awal dan akhir daftar Parent. |
| `ElmKapal` | `InfoKapal`, `next`, `firstKontainer`, `ownerList` | Menyimpan satu Parent, kepala daftar Child, dan penanda non-owning ke ListKapal pemilik. |
| `ElmKontainer` | `InfoKontainer`, `next`, `ownerShip` | Menyimpan satu kontainer aktif dan penanda non-owning ke Parent pemilik. |

Child hanya berada pada daftar kapal ketika status registrinya `DIMUAT`. Setelah pembongkaran, node Child dilepas dari MLL, sedangkan data registri tetap berada di BST.

## 2. Alasan pemilihan MLL-00

MLL-00 sesuai dengan hubungan data yang dimodelkan karena satu kapal dapat memiliki nol atau banyak kontainer aktif. Jumlah Child per Parent berubah selama operasi muat, bongkar, dan transshipment, sehingga daftar berantai memungkinkan penambahan atau pelepasan node tanpa menggeser elemen lain seperti pada array berindeks.

Pointer `first` dan `last` pada `ListKapal` menjaga operasi penyisipan Parent di akhir daftar tetap sederhana. Setiap Parent mempunyai `firstKontainer` sendiri, sehingga daftar Child kapal berbeda tidak tercampur.

Konsekuensi pilihan ini juga perlu dipahami: pencarian Parent dan Child tetap memerlukan traversal; pointer harus dijaga agar tidak menggantung; dan node yang dilepas harus dikelola memorinya secara eksplisit. ADT menolak penyisipan node yang sudah memiliki penanda ownership, serta memeriksa siklus Parent/Child dengan Floyd cycle detection sebelum traversal struktural yang relevan. Penanda `ownerList` dan `ownerShip` bersifat non-owning: relasi utama MLL-00 tetap `ListKapal → ElmKapal → ElmKontainer`.

## 3. BST sebagai registri kontainer

Key BST adalah `nomorKontainer` yang dinormalisasi ke huruf kapital. Perbandingan leksikografis menentukan subtree kiri dan kanan. Key harus unik, sehingga nomor kontainer duplikat ditolak.

Satu node BST menyimpan metadata registri serta status `TERDAFTAR`, `DIMUAT`, atau `DIBONGKAR`. Node tetap dipertahankan setelah pembongkaran agar kontainer masih dapat dilacak dan dimuat kembali. Penghapusan permanen menghapus node registri tersebut.

## 4. Alasan pemilihan BST

BST menyediakan pencarian berdasarkan satu key yang unik dan mempertahankan susunan key untuk operasi traversal. Dalam proyek ini, key nomor kontainer cocok untuk pencarian registri dan pemeriksaan duplikasi.

Biaya operasi pencarian, penyisipan, dan penghapusan mengikuti tinggi pohon, yaitu `O(h)`. BST yang relatif seimbang dapat mendekati `O(log n)`, tetapi BST biasa tidak menjamin keseimbangan. Jika urutan input membentuk rantai, tinggi dapat mendekati jumlah node dan biaya terburuk menjadi `O(n)`.

Implementasi sengaja tetap menggunakan BST biasa. Tidak ada rotasi AVL atau Red-Black. Tinggi dan balance factor hanya ditampilkan sebagai bahan analisis bentuk pohon, bukan sebagai mekanisme penyeimbangan otomatis.

## 5. Status dan relasi MLL–BST

| Status BST | Arti | Relasi Child pada MLL |
|---|---|---|
| `TERDAFTAR` | Kontainer sudah masuk registri, belum dimuat | Tidak ada |
| `DIMUAT` | Kontainer aktif berada pada satu kapal | Tepat satu Child |
| `DIBONGKAR` | Kontainer sudah dilepas dari kapal | Tidak ada |

Invariant yang diperiksa menu audit meliputi konsistensi `first/last`, keunikan Parent, keunikan relasi kontainer, kecocokan metadata Child dengan node BST, status BST terhadap keberadaan Child, urutan key BST, kapasitas TEU, serta kesesuaian agregat TEU dan berat dengan hasil traversal Child.

### Aturan perbandingan berat

- **Metadata Child vs BST:** `sameContainerData()` membandingkan `beratTon` dengan exact equality (`child.beratTon == registry.beratTon`). Child dibuat dengan menyalin record registri, sehingga toleransi absolut tidak diperlukan dan dapat menyamarkan metadata yang berbeda.
- **Agregat Child vs Parent:** nilai tersimpan harus finite dan tidak negatif. Perbandingan hasil penjumlahan `double` menggunakan toleransi relatif `epsilon = 1e-12`: dua nilai dianggap sepadan bila `|a - b| <= max(|a|, |b|) × 1e-12`; nilai yang persis sama juga diterima. Nilai non-finite ditolak sebelum perbandingan.
- **Laporan kapal terberat:** memakai toleransi relatif yang sama (`1e-12`) untuk menyatakan seri, bukan toleransi absolut `0.0001`. Data agregat non-finite/negatif tidak masuk peringkat dan berat aktual tiap kapal yang seri tetap ditampilkan.

Toleransi relatif tersebut hanya untuk hasil agregasi/perhitungan `double`; toleransi itu tidak digunakan untuk menyamakan metadata Child dengan registri BST.

Sebelum operasi yang mengubah relasi aktif, lapisan aplikasi menjalankan preflight ownership MLL-00 sebelum lookup/traversal yang bergantung pada pointer Parent/Child. Load dan unload memvalidasi ulang agregat kapal yang terdampak dengan menelusuri seluruh Child; penghapusan permanen melakukan pemeriksaan yang sama untuk status DIMUAT dan memastikan tidak ada Child orphan/ghost untuk status TERDAFTAR/DIBONGKAR. Operasi ditolak sebelum mutasi bila ownership, relasi, TEU, atau berat agregat tidak konsisten.

Setelah Child dilepas melalui unload atau penghapusan permanen, agregat Parent dihitung ulang dari Child yang tersisa. Bila tidak ada Child lagi, TEU diatur tepat 0 dan berat tepat 0.0 untuk mencegah residu floating-point pada kapal kosong. Transshipment memvalidasi agregat seluruh Child pada kapal asal dan tujuan sebelum memindahkan pointer.

Laporan kapal terberat, rekap berat per negara, dan statistik MLL juga memeriksa ownership serta agregat setiap kapal. Kapal yang gagal pemeriksaan dikecualikan dari hasil agregasi dan menghasilkan peringatan eksplisit. Laporan pemilik tetap menghitung seluruh registri BST, termasuk TERDAFTAR dan DIBONGKAR.

Empat operasi utama yang dijelaskan dalam desain proyek:

1. **Muat kontainer** — validasi ownership MLL lebih dahulu, lalu validasi kapal, registri, dan agregat seluruh Child pada Parent tujuan; periksa status, ukuran, berat, isi muatan, relasi, dan kapasitas; buat Child dan ubah status BST setelah penyisipan berhasil.
2. **Bongkar kontainer** — validasi ownership MLL dan agregat seluruh Child pada Parent sebelum detach; lepaskan Child dari linked list, ubah status record BST menjadi `DIBONGKAR`, hitung ulang TEU dan total berat dari Child yang tersisa melalui `recomputeShipAggregates(*ship)` (atau snap tepat ke nol bila kosong), lalu bebaskan node Child yang dilepas.
3. **Lacak kontainer** — cari registri melalui BST, tampilkan status dan referensi kapal, serta verifikasi relasi MLL ketika status `DIMUAT`.
4. **Laporan kapal dan pemilik** — hitung kapal dengan berat muatan aktif terbesar dan pemilik dengan jumlah registrasi BST terbanyak.

Transshipment, rekap negara, penghapusan permanen, penghapusan kapal, statistik, dan audit merupakan fungsi pendukung/lanjutan yang dijelaskan pada peta menu di `docs/11_PETA_FITUR_SARAN_EKSPLORASI.md`. Penghapusan permanen memvalidasi agregat Parent sebelum melepas Child jika status BST `DIMUAT`; untuk status lain, traversal MLL memastikan tidak ada Child aktif yang tertinggal.

## 6. List bantu untuk laporan pemilik dan negara

Dua list berikut merupakan struktur bantu sementara untuk agregasi laporan. Keduanya bukan pengganti MLL-00 utama atau BST registri.

| Struktur | Elemen | Sumber data | Informasi yang dihitung |
|---|---|---|---|
| `ListPemilik` | `ElmPemilik` | Traversal seluruh node BST | Jumlah kontainer terdaftar untuk setiap pemilik |
| `ListNegara` | `ElmNegara` | Traversal Parent pada MLL | Jumlah kapal dan total berat muatan aktif per negara |

`ListPemilik` menghitung seluruh registri BST, termasuk status `TERDAFTAR` dan `DIBONGKAR`; laporan ini bukan jumlah kontainer yang sedang dimuat. `ListNegara` menjumlahkan berat aktif kapal menurut negara asal, sehingga nilai beratnya berasal dari agregat Parent dan bukan dari seluruh riwayat kontainer.

Untuk menghindari baris laporan terpecah karena variasi penulisan, kunci pengelompokan pemilik dan negara membandingkan huruf ASCII tanpa membedakan kapitalisasi serta merapatkan rangkaian spasi ASCII menjadi satu spasi. Label yang ditampilkan tetap mengikuti penulisan bersih dari data pertama yang ditemukan. Normalisasi ini ditujukan untuk pengelompokan laporan, bukan untuk mengubah identitas asli pada data registri.

List bantu dibuat ketika laporan dijalankan dan dibersihkan kembali setelah agregasi. Fungsi pengelolanya berada pada `src/application_internal.hpp`.

## 7. Primitif ADT MLL

Operasi pointer daftar kapal ditempatkan pada modul `mll.cpp`; lapisan aplikasi mengatur validasi bisnis dan urutan transaksi.

| Primitif | Fungsi | Ketentuan penting |
|---|---|---|
| `createListKapal` | Menginisialisasi list kosong | `first` dan `last` menjadi null |
| `createElmKapal` / `createElmKontainer` | Membuat node Parent / Child | Mengembalikan null bila alokasi gagal |
| `insertLastKapal` | Menambah Parent di akhir list | Node harus belum dimiliki list lain, terlepas, tanpa Child; list tujuan harus konsisten dan bebas siklus |
| `insertFirstKontainer` | Menambah Child di awal daftar Parent | List dan Parent tujuan harus cocok; Child harus terlepas dan belum dimiliki Parent lain; struktur diperiksa bebas siklus |
| `findKapal` / `findKontainer` | Mencari Parent / Child berdasarkan key | Mengembalikan pointer atau null |
| `detachKontainer` | Melepas Child tanpa menghapusnya | Node yang dilepas dikembalikan kepada pemanggil |
| `deleteKapal` | Melepas dan menghapus satu Parent | Hanya berhasil jika Parent ditemukan dan tidak memiliki Child |
| `mllHasParentCycle` / `mllHasChildCycle` | Mendeteksi siklus pointer dengan Floyd | Berjalan sebelum traversal yang dapat terjebak pada siklus |
| `clearListKapal` | Membersihkan seluruh MLL | Memutus siklus Parent/Child yang ditemukan sebelum cleanup akhir |

Kebijakan penghapusan kapal dijalankan berurutan: lapisan aplikasi memeriksa seluruh Child dan metadata BST, mengubah status registri menjadi `DIBONGKAR`, menghapus node Child, lalu memanggil primitif `deleteKapal`. Primitif ADT sendiri menolak menghapus Parent yang masih memiliki Child, sehingga node anak tidak terhapus diam-diam.

## 8. Kompleksitas operasi

| Operasi | Perkiraan biaya | Keterangan |
|---|---|---|
| `mllHasParentCycle` | `O(P)` | Floyd slow/fast pointer pada daftar Parent |
| `mllHasChildCycle` | `O(Cp)` | Floyd slow/fast pointer pada daftar Child satu Parent |
| `insertLastKapal` | `O(P + CΣ)` | Validasi ownership, siklus, dan konsistensi semua node sebelum memakai pointer `last` |
| `insertFirstKontainer` | `O(P + CΣ)` | Validasi list/Parent pemilik, ownership Child, dan siklus pada seluruh list sebelum menyisipkan |
| `findKapal` | `O(P)` | P adalah jumlah Parent |
| `findKontainer` / `detachKontainer` | `O(Cp)` | Cp adalah jumlah Child pada satu Parent |
| `deleteKapal` | `O(P + CΣ)` | Memvalidasi ownership dan siklus seluruh list sebelum mencari Parent dan melepas node |
| Search/insert/delete BST | `O(h)` | h adalah tinggi BST; terburuk `O(n)`; BST tetap tidak self-balancing |

Keterangan: `P` adalah jumlah Parent, `Cp` adalah jumlah Child pada satu Parent, dan `CΣ` adalah jumlah seluruh Child pada semua Parent di dalam satu `ListKapal`.

## 9. Validasi input dan batas simulasi

Batas ini adalah guard teknis proyek edukatif, bukan ketentuan standar atau kapasitas operasional pelabuhan:

- Maksimal 500 Parent kapal dan 500 node registri kontainer.
- Kode kapal 3–20 karakter, huruf A–Z, digit, dan tanda hubung; karakter pertama harus huruf dan karakter terakhir tidak boleh tanda hubung.
- Kode kapal yang masih direferensikan oleh field `InfoBST::kodeKapal` pada satu atau lebih record BST (sebagai kapal aktif atau kapal terakhir) tidak boleh digunakan ulang setelah Parent dihapus. Kode baru dapat digunakan kembali setelah seluruh record BST yang menyimpan referensi tersebut dihapus permanen.
- Nama kapal dan negara asal maksimal 80 karakter; nama pemilik maksimal 100 karakter.
- Isi muatan maksimal 120 karakter.
- Berat satu kontainer harus finite, positif, dan maksimal 30,0 ton.
- Ukuran kontainer hanya 20 atau 40 kaki; masing-masing setara 1 atau 2 TEU.
- Kapasitas kapal harus positif.
- Input teks dibatasi panjangnya dan karakter kontrol terminal ASCII ditolak.

Ukuran kontainer divalidasi sebelum program meminta berat dan nama pemilik. Nilai seperti 30 kaki ditolak pada tahap ukuran; data lain tidak diminta sebelum ukuran yang didukung dipilih.

## 10. Batas implementasi

- Data hanya hidup selama program berjalan dan dibersihkan ketika aplikasi ditutup.
- Belum ada penyimpanan permanen ke file atau database.
- `isiMuatan` berada pada Child, bukan pada registri BST; setelah bongkar, uraian muatan tidak disimpan untuk tracking.
- Aplikasi tidak menyimpan event historis eksternal, Bill of Lading, booking, ETA, posisi GPS/AIS, gate-in/gate-out, empty return, atau alert.
- Menu referensi Tracktainer/COSCO hanya menampilkan tautan eksternal; tidak ada request API atau status real-time.
- BST tidak self-balancing.
- Tidak ada autentikasi, otorisasi, database, backup, atau multi-user.

Baca `docs/08_SECURITY_AND_THREAT_MODEL.md` untuk model keamanan dan batas penggunaan.

## 11. Pemisahan modul implementasi

Implementasi alur aplikasi dipisahkan ke translation unit sesuai tanggung jawab: controller/menu, operasi kapal, operasi kontainer, transshipment, pelaporan, menu BST, dan audit integritas. Helper lintas modul ditempatkan pada `src/application_internal.hpp`; antarmuka publik aplikasi berada pada `include/application.hpp`. Pemisahan modul menjaga tanggung jawab ADT MLL/BST tetap berbeda dari koordinasi transaksi pada lapisan aplikasi.
