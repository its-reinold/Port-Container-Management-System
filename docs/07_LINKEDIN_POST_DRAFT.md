# 07 — Draft publikasi LinkedIn

Gunakan setelah seluruh source code dan dokumentasi sudah tersedia di repository, README diperiksa, dan run CI pertama berhasil. Repository tujuan: <https://github.com/its-reinold/Port-Container-Management-System>. Ambil screenshot console dari komputer sendiri setelah menjalankan aplikasi.

## Versi Bahasa Indonesia

Saya ingin membagikan salah satu project akademik yang saya kerjakan: **Sistem Manajemen Bongkar Muat Kontainer Pelabuhan**, sebuah aplikasi console berbasis C++17.

Project ini menerapkan:

- **Multi Linked List (MLL-00)** untuk merepresentasikan relasi satu kapal dengan banyak kontainer aktif.
- **Binary Search Tree (BST)** sebagai registri kontainer dan pencarian berdasarkan nomor kontainer.

Fitur yang dikembangkan mencakup registrasi kapal dan kontainer, proses muat dan bongkar dengan validasi kapasitas TEU, transshipment antarkapal, pelacakan status lokal, laporan muatan, serta audit konsistensi antara MLL dan BST.

Saya juga menyiapkan struktur source multi-file, konfigurasi Visual Studio Code, CMake, automated self-test, dokumentasi, GitHub Actions CI, dan workflow CodeQL.

Aplikasi ini merupakan simulasi akademik yang berjalan secara lokal dan menyimpan data selama program aktif. Aplikasi ini tidak terhubung ke COSCO/Tracktainer dan tidak menyediakan tracking pengiriman, posisi kapal, atau ETA secara real-time.

**GitHub repository:** https://github.com/its-reinold/Port-Container-Management-System

Project ini menjadi kesempatan untuk memperdalam penerapan struktur data, validasi transaksi, pengujian perangkat lunak, dan pengelolaan source code.

#Cplusplus #DataStructures #SoftwareEngineering #VisualStudioCode #GitHub #Informatics

## English version

I’m sharing one of my academic projects: **Port Container Loading and Unloading Management System**, a C++17 console application.

The project applies:

- **Multi Linked List (MLL-00)** to model the one-to-many relationship between a ship and its active containers.
- **Binary Search Tree (BST)** as a container registry with lookup by container number.

Implemented features include ship and container registration, capacity-aware loading and unloading using TEU validation, inter-ship transshipment, local status tracking, cargo reports, and an integrity audit across the MLL and BST structures.

I also organized the code into separate modules and prepared a Visual Studio Code workflow, CMake build, automated self-tests, project documentation, GitHub Actions CI, and a CodeQL workflow.

This is an educational, local in-memory simulation. It does not integrate with COSCO/Tracktainer and does not provide live shipment tracking, vessel positions, or ETA data.

**GitHub repository:** https://github.com/its-reinold/Port-Container-Management-System

This project has been a practical way to strengthen my understanding of data structures, transaction validation, software testing, and source-code organization.

#Cpp #DataStructures #SoftwareEngineering #VisualStudioCode #GitHub #ComputerScience

---

## Pemeriksaan sebelum posting

- [ ] Ganti placeholder repository dengan URL yang aktif dan benar-benar Public.
- [ ] Pastikan README tampil rapi dan CI pertama berhasil.
- [ ] Periksa tab Security/Code scanning; jangan klaim CodeQL bersih bila scan belum selesai atau masih ada alert.
- [ ] Gunakan screenshot console milik sendiri setelah menjalankan program pada komputer pribadi.
- [ ] Jangan unggah NIM, nilai, rubrik/komentar dosen, dokumen kampus internal, alamat pribadi, kredensial, atau data operasional nyata.
- [ ] Jangan menyatakan integrasi real-time, production-ready, atau bebas bug.
- [ ] Pastikan kebijakan mata kuliah/kampus mengizinkan publikasi source sebelum membagikan repository secara publik.
