/*
 * Program Basic Robotika Kit iMCLab
 * Fungsi:
 *  - Menerima karakter '1' atau '0' melalui Serial Monitor.
 *  - Karakter '1': menyalakan LED GPIO 2 dan motor DC.
 *  - Karakter '0': mematikan LED GPIO 2 dan motor DC.
 *
 * Konfigurasi pin:
 *  LED          : GPIO 2
 *  Motor IN1    : GPIO 27
 *  Motor IN2    : GPIO 26
 *  Motor Enable : GPIO 12 (PWM)
 *  Sensor RPM   : GPIO 13 (disiapkan, belum digunakan dalam program)
 *
 * Serial baud rate: 115200
 */

int ledPin = 2;
char myData = 0;

int motor1Pin1 = 27;
int motor1Pin2 = 26;
int enable1Pin = 12;

// Pengaturan PWM motor
const int freq = 30000;
const int pwmChannel = 0;
const int resolution = 8;
int dutyCycle = 200;

// Pin sensor RPM (belum digunakan untuk perhitungan RPM)
const byte pin_rpm = 13;
int volatile rev = 0;

void setup()
{
  pinMode(ledPin, OUTPUT);
  Serial.begin(115200);

  // Mengatur pin motor sebagai output
  pinMode(motor1Pin1, OUTPUT);
  pinMode(motor1Pin2, OUTPUT);
  pinMode(enable1Pin, OUTPUT);

  // Mengatur pin sensor RPM
  pinMode(pin_rpm, INPUT_PULLUP);

  // Menghubungkan pin enable motor dengan PWM
  ledcAttach(enable1Pin, freq, resolution);

  Serial.print("Testing DC Motor...");
}

// Menghidupkan motor DC dan menggerakkannya ke arah maju
void MotorOn()
{
  dutyCycle = 250;
  digitalWrite(motor1Pin1, HIGH);
  digitalWrite(motor1Pin2, LOW);
  ledcWrite(enable1Pin, 250);
}

// Menghentikan motor DC
void MotorOff()
{
  dutyCycle = 0;
  digitalWrite(motor1Pin1, HIGH);
  digitalWrite(motor1Pin2, LOW);
  ledcWrite(enable1Pin, dutyCycle);
}

void loop()
{
  myData = int(Serial.read());

  // Perintah '1': LED dan motor ON
  if (myData == '1')
  {
    Serial.println("LED is on !!!");
    digitalWrite(ledPin, HIGH);
    MotorOn();
  }
  // Perintah '0': LED dan motor OFF
  else if (myData == '0')
  {
    Serial.println("LED is off !!!");
    digitalWrite(ledPin, LOW);
    MotorOff();
  }
}
