# Laporan Riset Modul 3 — IMCLAB Blynk: Kendali LED melalui Internet

## 1. Ringkasan

Modul ini menghubungkan ESP32 ke layanan Blynk menggunakan Wi-Fi. Program mendaftarkan callback `BLYNK_WRITE(V0)` untuk menerima nilai dari virtual pin V0. Nilai tersebut dikonversi menjadi integer dan langsung digunakan untuk mengatur LED pada GPIO 2.

## 2. Tujuan eksperimen

- Menghubungkan board ESP32 ke layanan Blynk.
- Memahami konsep virtual pin dan callback Blynk.
- Mengendalikan keluaran digital melalui widget aplikasi.
- Memisahkan kredensial dari program utama melalui file `secrets.h`.

## 3. Perangkat dan konfigurasi dari kode

| Komponen | Keterangan |
|---|---|
| Board | ESP32 |
| LED | GPIO 2 |
| Komunikasi | Wi-Fi dan Blynk |
| Virtual pin | V0 |
| Baud serial | 115200 |
| Library | `WiFi.h`, `BlynkSimpleEsp32.h` |
| Konfigurasi rahasia | `secrets.h` |

Template `secrets.example.h` memuat placeholder untuk `BLYNK_TEMPLATE_ID`, `BLYNK_TEMPLATE_NAME`, `BLYNK_AUTH_TOKEN`, nama Wi-Fi, dan kata sandi Wi-Fi. Nilai sebenarnya harus diisi oleh pengguna.

## 4. Metode dan alur kerja

1. Program memulai komunikasi serial.
2. GPIO 2 dikonfigurasi sebagai output.
3. `Blynk.begin()` dipanggil dengan token autentikasi dan kredensial Wi-Fi.
4. Ketika nilai pada virtual pin V0 berubah, callback `BLYNK_WRITE(V0)` dijalankan.
5. Nilai dibaca dengan `param.asInt()`.
6. Hasilnya diterapkan ke LED menggunakan `digitalWrite(LED_PIN, value)`.
7. `Blynk.run()` dijalankan terus-menerus pada `loop()` untuk memproses komunikasi Blynk.

![Diagram arsitektur kendali Blynk](gambar/modul-3-alur.png)

## 5. Analisis program

### Virtual pin V0

V0 merupakan kanal logis Blynk, bukan nomor pin fisik ESP32. Widget aplikasi perlu dikonfigurasi agar menulis nilai ke V0. Callback mengubah nilai virtual tersebut menjadi keluaran fisik pada GPIO 2.

### Pengelolaan kredensial

Kode mengimpor `secrets.h`, sedangkan arsip hanya menyediakan `secrets.example.h`. Ini merupakan pola yang baik untuk menghindari penempatan token dan kata sandi asli di file program yang dibagikan. Pengguna perlu menyalin template menjadi `secrets.h` dan mengisi nilai yang benar.

### Cakupan kendali

Kode yang tersedia hanya mengendalikan LED. Tidak ada logika motor atau pembacaan sensor pada modul ini. Selain itu, callback menulis nilai integer langsung ke `digitalWrite`; rancangan widget sebaiknya mengirim nilai biner 0 atau 1.

## 6. Perilaku yang diharapkan

- Saat Blynk mengirim nilai `1` pada V0, LED GPIO 2 diset HIGH.
- Saat Blynk mengirim nilai `0` pada V0, LED GPIO 2 diset LOW.
- `Blynk.run()` memproses komunikasi secara berulang.

Belum ada tangkapan layar dashboard, log koneksi, atau hasil uji perangkat di dalam arsip. Karena itu, perilaku tersebut adalah ekspektasi dari kode.

## 7. Evaluasi dan temuan

- Implementasi callback ringkas dan menunjukkan alur virtual pin ke pin fisik.
- Keberhasilan bergantung pada kecocokan template, token, kredensial Wi-Fi, serta konfigurasi widget V0.
- Tidak ada pemeriksaan status koneksi atau pesan diagnostik khusus selain output serial dari library.
- Tidak ada pembatasan eksplisit nilai callback menjadi 0/1.

## 8. Saran pengembangan

1. Pastikan widget Blynk menggunakan virtual pin V0 dan tipe data yang sesuai.
2. Validasi nilai callback agar hanya 0 dan 1 yang diterapkan.
3. Tambahkan log status koneksi untuk membantu diagnosis.
4. Jangan mengunggah `secrets.h` berisi token/kata sandi ke repository publik.
5. Kembangkan modul berikutnya untuk mengendalikan motor atau memantau sensor dengan virtual pin terpisah.

## 9. Kesimpulan

Modul 3 menerapkan kendali LED GPIO 2 dari Blynk melalui virtual pin V0 pada ESP32. Arsitektur dasar sudah tampak pada kode, tetapi keberhasilan koneksi dan kendali aktual harus diverifikasi dengan kredensial dan dashboard Blynk yang valid.

## 10. Sumber

`3. IMCLAB blynk/blynk_imclab.ino`, `README.md`, dan `secrets.example.h` di dalam arsip `Robotika.zip`.
