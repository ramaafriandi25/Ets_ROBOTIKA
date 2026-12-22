# Dokumentasi Riset Robotika — Kit iMCLab

Folder ini berisi laporan riset berbasis empat modul eksperimen yang ditemukan di arsip `Robotika.zip`.

## Daftar laporan

1. [Modul 1 — Kendali LED dan motor DC melalui Serial](01-modul-imclab-basic.md)
2. [Modul 2 — Pengiriman perintah Python ke Arduino](02-modul-python-arduino.md)
3. [Modul 3 — Kendali LED menggunakan Blynk](03-modul-blynk.md)
4. [Modul 4 — Blynk dan pembaruan firmware OTA](04-modul-ota-blynk.md)

## Catatan cakupan dan validitas

- Laporan disusun dari kode sumber dan README yang tersedia di arsip, bukan dari hasil pengujian perangkat secara langsung.
- Arsip tidak memuat foto perangkat, tangkapan layar aplikasi, data pengukuran, maupun log pengujian. Karena itu, folder `gambar/` berisi diagram alur/arsitektur ilustratif yang dibuat dari struktur program; bukan foto hasil eksperimen.
- Hasil yang dijelaskan sebagai “perilaku yang diharapkan” merupakan interpretasi kode. Klaim keberhasilan eksperimen perlu dikonfirmasi melalui pengujian perangkat keras.
- README utama di arsip memuat konflik merge dan menyebut modul 1 tidak disertakan, tetapi folder dan kode modul 1 ternyata ada di dalam arsip. Dokumentasi ini mengikuti berkas yang benar-benar tersedia.

## Struktur folder

```text
dokumentasi/
├── README.md
├── 01-modul-imclab-basic.md
├── 02-modul-python-arduino.md
├── 03-modul-blynk.md
├── 04-modul-ota-blynk.md
└── gambar/
    ├── modul-1-alur.png
    ├── modul-2-alur.png
    ├── modul-3-alur.png
    └── modul-4-alur.png
```
