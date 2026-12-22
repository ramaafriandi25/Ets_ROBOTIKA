# Laporan Riset Modul 2 — IMCLAB Python Arduino: Pengiriman Perintah Serial

## 1. Ringkasan

Modul ini menggunakan Python dan pustaka `pyserial` untuk mengirim perintah teks dari komputer ke board melalui port serial. Program meminta pengguna memasukkan perintah `MAJU`, `MUNDUR`, `KIRI`, `KANAN`, `STOP`, atau `KELUAR`. Perintah yang dikenali dikirim sebagai teks berakhiran newline pada baud rate 115200.

## 2. Tujuan eksperimen

- Menghubungkan aplikasi Python dengan board melalui serial USB.
- Memahami pengiriman data teks dari aplikasi komputer.
- Menerapkan validasi input sederhana sebelum perintah dikirim.
- Menyiapkan antarmuka perintah tingkat tinggi untuk kendali robot.

## 3. Perangkat dan dependensi

| Item | Konfigurasi |
|---|---|
| Bahasa | Python |
| Library | `pyserial>=3.5` |
| Port serial pada kode | `COM3` |
| Baud rate | 115200 |
| Timeout | 1 detik |
| Perintah | MAJU, MUNDUR, KIRI, KANAN, STOP, KELUAR |

Port `COM3` merupakan nilai tetap pada kode dan perlu disesuaikan dengan port yang muncul pada komputer pengguna.

## 4. Metode dan alur kerja

1. Program membuka koneksi serial menggunakan `serial.Serial(PORT, BAUDRATE, timeout=1)`.
2. Program menunggu dua detik agar board siap setelah koneksi serial dibuka.
3. Pengguna memasukkan perintah melalui terminal.
4. Input diubah menjadi huruf kapital dengan `.upper()`.
5. Jika input `KELUAR`, program mengirim `STOP
` lalu keluar dari loop.
6. Jika input termasuk daftar perintah yang diizinkan, teks dikirim dengan newline.
7. Input selain daftar tersebut ditolak dengan pesan “Perintah tidak valid.”
8. Kesalahan koneksi serial ditangani melalui `serial.SerialException`.

![Diagram alur Python ke board melalui serial](gambar/modul-2-alur.png)

## 5. Analisis program

### Pemisahan antarmuka dan perangkat

Python bertindak sebagai antarmuka pengguna: menerima instruksi, memvalidasi teks, lalu mengirimkannya. Pengendalian motor atau aktuator yang sesungguhnya harus dilakukan oleh firmware pada board.

### Format pesan

Setiap perintah dikirim dalam bentuk byte hasil encoding, misalnya `MAJU\n`. Newline dapat digunakan firmware penerima sebagai penanda akhir pesan. Namun protokol ini harus disepakati oleh kedua sisi komunikasi.

### Keterbatasan penting pada arsip

Arsip hanya menyediakan `main.py`, `README.md`, dan `requirements.txt` untuk modul ini. Tidak ditemukan firmware Arduino yang membaca perintah `MAJU`, `MUNDUR`, `KIRI`, `KANAN`, dan `STOP`. Firmware modul 1 yang tersedia membaca karakter tunggal `1` dan `0`, sehingga tidak kompatibel langsung dengan protokol teks modul 2. Oleh sebab itu, pengiriman dari Python dapat dijelaskan dari kode, tetapi respons gerak robot belum dapat dibuktikan dari arsip.

## 6. Perilaku yang diharapkan

- Perintah yang valid dikirim ke port serial dan dicetak kembali pada terminal.
- Perintah yang tidak dikenal tidak dikirim.
- `KELUAR` mengirim `STOP` sebelum program menghentikan loop.
- Jika port tidak tersedia atau gagal dibuka, pesan kesalahan koneksi ditampilkan.

Ini adalah perilaku aplikasi berdasarkan kode, bukan hasil uji koneksi aktual.

## 7. Evaluasi dan temuan

- Struktur program sederhana dan mudah digunakan untuk eksperimen kendali berbasis terminal.
- Penetapan `COM3` membatasi portabilitas lintas komputer/OS.
- Tidak ada pembacaan balasan dari board, sehingga program belum mengonfirmasi apakah perintah benar-benar diterima atau dijalankan.
- Tidak ada mekanisme reconnect jika koneksi terputus setelah berhasil dibuka.
- Firmware penerima dan definisi gerak robot merupakan komponen yang belum tersedia dalam arsip.

## 8. Saran pengembangan

1. Deteksi atau konfigurasi port serial melalui argumen/konfigurasi pengguna.
2. Buat firmware penerima yang mem-parsing baris perintah dan memetakan tiap kata ke aktuator.
3. Tetapkan protokol respons, misalnya `OK:MAJU` atau `ERR:COMMAND`.
4. Tambahkan pembacaan respons dan pencatatan waktu pengiriman.
5. Uji setiap perintah secara terpisah dengan roda terangkat atau area uji aman.

## 9. Kesimpulan

Modul 2 menyediakan antarmuka Python untuk mengirim perintah teks melalui serial. Sisi pengirim telah didefinisikan, tetapi firmware penerima yang sesuai tidak terdapat pada arsip. Integrasi end-to-end belum dapat dinyatakan selesai tanpa firmware tersebut dan pengujian perangkat.

## 10. Sumber

`2. IMCLAB python arduino/main.py`, `README.md`, dan `requirements.txt` di dalam arsip `Robotika.zip`.
