# Laporan Riset Modul 1 — IMCLab Basic: Kendali LED dan Motor DC

## 1. Ringkasan

Modul ini memperkenalkan kendali keluaran digital dan motor DC pada kit iMCLab/ESP32 melalui komunikasi serial. Program membaca karakter dari Serial Monitor pada baud rate 115200. Karakter `1` menyalakan LED pada GPIO 2 dan menjalankan motor; karakter `0` mematikan LED dan menghentikan motor melalui PWM.

## 2. Tujuan eksperimen

- Memahami komunikasi serial dasar antara komputer dan board.
- Mengendalikan LED menggunakan keluaran digital.
- Mengendalikan arah dan kecepatan motor DC melalui pin driver dan PWM.
- Mengenali pin sensor RPM yang telah disiapkan untuk pengembangan berikutnya.

## 3. Perangkat dan konfigurasi dari kode

| Komponen/fungsi | Pin / parameter |
|---|---|
| LED | GPIO 2 |
| Motor IN1 | GPIO 27 |
| Motor IN2 | GPIO 26 |
| Motor enable (PWM) | GPIO 12 |
| Sensor RPM | GPIO 13, `INPUT_PULLUP` |
| Serial | 115200 baud |
| PWM | 30 kHz, resolusi 8-bit |
| Nilai PWM saat motor ON | 250 |
| Nilai PWM saat motor OFF | 0 |

## 4. Metode dan alur kerja

1. Board menginisialisasi pin LED dan pin motor sebagai output.
2. Sensor RPM dikonfigurasi sebagai input pull-up.
3. Kanal PWM dipasang pada pin enable motor.
4. Program membaca karakter serial.
5. Jika karakter `1`, LED diset HIGH dan fungsi `MotorOn()` memberikan PWM 250 dengan IN1 HIGH dan IN2 LOW.
6. Jika karakter `0`, LED diset LOW dan fungsi `MotorOff()` memberikan PWM 0.

![Diagram alur kendali serial LED dan motor](gambar/modul-1-alur.png)

## 5. Analisis program

### Kendali LED

LED dikendalikan langsung menggunakan `digitalWrite(ledPin, HIGH/LOW)`. Dengan demikian, status LED menjadi indikator visual sederhana untuk perintah ON/OFF yang diterima.

### Kendali motor

Arah motor ditetapkan oleh kombinasi IN1 HIGH dan IN2 LOW. Kecepatan efektif dikendalikan melalui nilai PWM pada pin enable. Nilai 250 pada resolusi 8-bit berada dekat nilai maksimum 255, sehingga perintah ON meminta duty cycle tinggi, bukan pengaturan kecepatan bertingkat.

### Sensor RPM

GPIO 13 didefinisikan sebagai `pin_rpm` dan dikonfigurasi sebagai input pull-up. Variabel `rev` juga dideklarasikan, tetapi tidak ada interrupt, pembacaan pulsa, atau perhitungan RPM pada kode. Karena itu, modul ini belum mengukur kecepatan putaran.

## 6. Perilaku yang diharapkan

| Input serial | LED GPIO 2 | Motor |
|---|---|---|
| `1` | Menyala | Berjalan pada PWM 250 |
| `0` | Mati | PWM 0 / berhenti |
| Karakter lain | Tidak ada aksi khusus | Tidak ada aksi khusus |

Tabel tersebut merupakan prediksi dari logika program, bukan hasil pengukuran aktual.

## 7. Evaluasi dan temuan

- Program menunjukkan hubungan sederhana antara input serial dan dua aktuator.
- Kendali motor hanya menyediakan kondisi maju dan berhenti; belum ada kendali mundur atau variasi kecepatan dari input pengguna.
- Pembacaan serial dilakukan dengan `Serial.read()` pada setiap iterasi tanpa pemeriksaan `Serial.available()`. Saat tidak ada data, `Serial.read()` dapat menghasilkan `-1`; kondisi ini tidak menjalankan cabang `1` atau `0`, tetapi pendekatan tersebut kurang eksplisit.
- `dutyCycle` awal bernilai 200 tetapi fungsi ON mengubahnya menjadi 250. Nilai aktual yang ditulis saat ON adalah 250.
- Implementasi `ledcAttach()` dan `ledcWrite(pin, ...)` mengikuti API LEDC ESP32 yang digunakan oleh kode; kecocokan perlu dipastikan dengan versi Arduino-ESP32 yang terpasang.

## 8. Saran pengembangan

1. Periksa `Serial.available() > 0` sebelum membaca data.
2. Tambahkan perintah untuk beberapa tingkat kecepatan PWM.
3. Implementasikan interrupt atau pencacahan pulsa sensor RPM agar kecepatan dapat dihitung.
4. Tambahkan pesan status yang konsisten untuk memudahkan pencatatan hasil eksperimen.
5. Lakukan pengujian motor dengan memperhatikan catu daya, driver, dan kondisi mekanik.

## 9. Kesimpulan

Kode modul 1 mengimplementasikan kendali LED dan motor DC berbasis serial dengan dua perintah utama. Sensor RPM baru disiapkan pada sisi konfigurasi dan belum digunakan sebagai instrumen pengukuran. Keberhasilan fungsi fisik perlu diverifikasi melalui pengujian langsung.

## 10. Sumber

`1. IMCLAB basic/IMCLab_Basic_LED_Motor.ino` di dalam arsip `Robotika.zip`.
