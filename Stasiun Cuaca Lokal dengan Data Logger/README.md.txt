# Smart Weather Monitoring System

## 📖 Deskripsi

Smart Weather Monitoring System merupakan simulasi stasiun cuaca berbasis ESP32 menggunakan Wokwi. Sistem membaca data sensor lingkungan kemudian mengirimkan data ke ThingsBoard menggunakan MQTT untuk monitoring secara real-time.

Parameter yang dipantau meliputi suhu, kelembapan, tekanan udara, heat index, dan kondisi cuaca.

---

## ✨ Fitur

- Monitoring suhu
- Monitoring kelembapan
- Monitoring tekanan udara
- Perhitungan Heat Index
- Klasifikasi kondisi cuaca
- OLED Display
- Logging SD Card
- RTC
- MQTT Telemetry

---

## 🛠 Teknologi

- ESP32
- MQTT
- ThingsBoard
- Wokwi

---

## 📦 Library

- WiFi
- PubSubClient
- ArduinoJson
- DHT
- Adafruit_BMP085
- RTClib
- SD
- SPI
- Adafruit_GFX
- Adafruit_SSD1306

---

## 📁 Struktur Project

```
.
├── sketch.ino
├── diagram.json
├── libraries.txt
└── README.md
```

---

## ▶ Cara Menjalankan

1. Import project ke Wokwi.
2. Masukkan Access Token ThingsBoard.
3. Jalankan simulasi.
4. Sensor akan mengirim data lingkungan secara otomatis.

---

## Data yang Dikirim

- Temperature
- Humidity
- Pressure
- Heat Index
- Weather Condition

---

## 🎯 Tujuan

Mempelajari implementasi monitoring lingkungan berbasis IoT menggunakan ESP32, berbagai sensor, serta integrasi MQTT dengan ThingsBoard.

---

Link wokwi: https://wokwi.com/projects/469975193229017089

## 👨‍💻 Author

Muhammad Farhan
Universitas Al Azhar Indonesia
Program Studi Informatika