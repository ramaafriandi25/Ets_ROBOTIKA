# Laporan Riset Modul 4 — IMCLAB OTA Blynk: Pembaruan Firmware Over-The-Air

## 1. Ringkasan

Modul ini menggabungkan koneksi Wi-Fi, konfigurasi koneksi Blynk, dan layanan ArduinoOTA pada ESP32. Perangkat terhubung ke Wi-Fi terlebih dahulu, mengonfigurasi Blynk menggunakan token autentikasi, lalu menginisialisasi OTA dengan hostname `imclab-robot`. Pada loop utama, `Blynk.run()` dan `ArduinoOTA.handle()` dipanggil berulang.

## 2. Tujuan eksperimen

- Menghubungkan ESP32 ke jaringan Wi-Fi.
- Mengaktifkan komunikasi dengan Blynk.
- Menyiapkan layanan ArduinoOTA agar firmware dapat diperbarui melalui jaringan.
- Memahami pemrosesan layanan jaringan secara berulang di dalam loop.

## 3. Perangkat dan konfigurasi dari kode

| Komponen | Keterangan |
|---|---|
| Board | ESP32 |
| Koneksi jaringan | Wi-Fi |
| Layanan kontrol | Blynk |
| Pembaruan firmware | ArduinoOTA |
| Hostname OTA | `imclab-robot` |
| Library | `WiFi.h`, `BlynkSimpleEsp32.h`, `ArduinoOTA.h` |
| Kredensial | `secrets.h` |

Template kredensial tersedia sebagai `secrets.example.h`, berisi placeholder untuk identitas template Blynk, token autentikasi, SSID, dan password Wi-Fi.

## 4. Metode dan alur kerja

1. Serial dimulai pada 115200 baud.
2. ESP32 menjalankan `WiFi.begin(ssid, pass)`.
3. Program menunggu hingga `WiFi.status()` menunjukkan `WL_CONNECTED`, dengan jeda 500 ms di antara pemeriksaan.
4. Setelah Wi-Fi terhubung, Blynk dikonfigurasi dengan `Blynk.config(BLYNK_AUTH_TOKEN)` dan koneksi diminta melalui `Blynk.connect()`.
5. ArduinoOTA diberi hostname `imclab-robot` dan diaktifkan melalui `ArduinoOTA.begin()`.
6. Pada loop, `Blynk.run()` memproses komunikasi Blynk dan `ArduinoOTA.handle()` menangani permintaan OTA.

![Diagram arsitektur Blynk dan OTA](gambar/modul-4-alur.png)

## 5. Analisis program

### Koneksi Wi-Fi

Program menggunakan loop tunggu tanpa batas hingga Wi-Fi terhubung. Ini membuat inisialisasi berikutnya tidak dijalankan sebelum jaringan tersedia, tetapi juga berarti perangkat dapat tertahan selamanya jika SSID/password salah atau jaringan tidak tersedia.

### Koneksi Blynk

Berbeda dari `Blynk.begin()` pada modul 3, kode ini mengatur token dengan `Blynk.config()` dan memanggil `Blynk.connect()` secara terpisah. Pemisahan ini memungkinkan alur koneksi lebih eksplisit. Namun, kode tidak memeriksa nilai balik `Blynk.connect()` atau mengatur strategi retry khusus.

### Layanan OTA

`ArduinoOTA.setHostname("imclab-robot")` memberi nama jaringan untuk identifikasi perangkat. `ArduinoOTA.begin()` mengaktifkan layanan OTA. Pemanggilan `ArduinoOTA.handle()` pada setiap iterasi loop diperlukan agar proses permintaan pembaruan dapat ditangani.

### Batas cakupan

Kode ini menyiapkan infrastruktur OTA dan Blynk, tetapi tidak mendefinisikan callback kendali LED/motor seperti modul 3. Tidak ada pula log hasil unggah firmware, sehingga keberhasilan proses OTA belum dibuktikan oleh arsip.

## 6. Perilaku yang diharapkan

- ESP32 mencoba terhubung ke Wi-Fi hingga berhasil.
- Setelah tersambung, program menginisialisasi koneksi Blynk dan ArduinoOTA.
- Perangkat mengumumkan hostname OTA `imclab-robot`.
- Loop utama melayani Blynk dan permintaan OTA.

Ekspektasi ini diturunkan dari alur kode, bukan bukti pengujian aktual.

## 7. Evaluasi dan temuan

- Modul menambahkan kemampuan pembaruan firmware melalui jaringan sehingga tidak selalu perlu menghubungkan kabel USB untuk proses unggah berikutnya.
- Ketergantungan pada jaringan Wi-Fi menjadi prasyarat utama.
- Loop koneksi Wi-Fi tidak memiliki timeout atau fallback.
- Tidak ada penanganan eksplisit bila koneksi Blynk gagal.
- Keamanan OTA tidak dikonfigurasi secara eksplisit pada kode yang tersedia; pertimbangkan pengamanan autentikasi sesuai kebutuhan dan lingkungan penggunaan.

## 8. Saran pengembangan

1. Tambahkan timeout koneksi Wi-Fi dan mekanisme retry/backoff.
2. Catat status koneksi Blynk dan OTA melalui Serial.
3. Evaluasi pengaturan autentikasi OTA sebelum digunakan pada jaringan yang tidak tepercaya.
4. Uji pembaruan OTA pada jaringan lokal terisolasi terlebih dahulu.
5. Dokumentasikan versi firmware, ukuran berkas, dan hasil unggah untuk setiap percobaan.
6. Pertimbangkan penanganan koneksi ulang Blynk jika jaringan terputus.

## 9. Kesimpulan

Modul 4 menyiapkan ESP32 agar terhubung ke Wi-Fi, menjalankan layanan Blynk, dan menerima proses pembaruan firmware melalui ArduinoOTA. Implementasi dasar telah terlihat pada kode, tetapi keberhasilan OTA perlu dibuktikan melalui proses unggah aktual dan pencatatan hasil pengujian.

## 10. Sumber

`4. IMCLAB OTA Blynk/ota_blynk.ino`, `README.md`, dan `secrets.example.h` di dalam arsip `Robotika.zip`.
