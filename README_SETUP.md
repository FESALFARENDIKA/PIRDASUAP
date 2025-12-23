# IoT Pintu Otomatis dengan Relay Control

Sistem IoT untuk monitoring dan kontrol pintu otomatis menggunakan ESP32, HC-SR04 sensor, dan relay module.

## 📋 Komponen yang Dibutuhkan

### Hardware:
- ESP32 Dev Board
- HC-SR04 Ultrasonic Sensor
- Relay Module 5V (1-Channel)
- MG90S Servo Motor
- Power Supply 5V terpisah untuk relay
- Solenoid Lock / Door Actuator
- Kabel jumper dan breadboard

### Software:
- Arduino IDE dengan ESP32 board support
- XAMPP / WAMP untuk web server
- MySQL database

## 🔌 Rangkaian (Circuit Diagram)

```
ESP32 BOARD
+────────────────────+
| GPIO 18 ──► SERVO  |
| GPIO 26 ──► TRIG   |
| GPIO 25 ◄── ECHO   |
| GPIO 19 ──► RELAY  |
| 5V ─────► RELAY VCC|
| GND ────► RELAY GND|
+────────────────────+

RELAY MODULE
+────────────────────+
| IN ◄── ESP32 GPIO19|
| VCC ◄── 5V         |
| GND ◄── GND        |
| COM ──► POWER +    |
| NO ──► DOOR LOCK   |
| NC (tidak digunakan)|
+────────────────────+

DOOR MECHANISM (Contoh Solenoid Lock):
+────────────────────+
| RED (+) ◄── RELAY NO |
| BLACK (-) ◄── GND     |
+────────────────────+
```

## 🚀 Setup Instructions

### 1. Database Setup
```sql
-- Jalankan di phpMyAdmin
CREATE DATABASE iot_pintu;
USE iot_pintu;

CREATE TABLE door_events (
    id INT AUTO_INCREMENT PRIMARY KEY,
    status ENUM('pintu_buka', 'pintu_tutup') NOT NULL,
    waktu TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
```

### 2. Upload Files ke Web Server
Upload semua file PHP dan HTML ke folder `C:\laragon\www\iot\` atau folder web server Anda.

### 3. Arduino Setup
1. Install ESP32 board di Arduino IDE
2. Upload kode `arduino_code_updated.ino`
3. Sesuaikan WiFi credentials:
   ```cpp
   const char* ssid = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";
   const char* serverName = "http://YOUR_SERVER_IP/iot/save_data.php";
   ```

### 4. Testing
1. Jalankan web server (Laragon/XAMPP)
2. Buka browser: `http://localhost/iot/index.html`
3. Test sensor deteksi otomatis
4. Test kontrol manual via web

## ⚙️ Cara Kerja Sistem

### Mode Otomatis:
1. HC-SR04 mendeteksi objek dalam jarak < 7cm
2. Servo motor membuka pintu
3. Pintu otomatis tertutup setelah 4 detik

### Mode Manual (Relay Control):
1. Klik tombol "Buka Pintu" di web interface
2. ESP32 menerima command via HTTP GET
3. Relay mengaktifkan solenoid lock selama 2 detik
4. Pintu terbuka, lalu otomatis terkunci

### Monitoring:
- Real-time status ditampilkan di dashboard
- Data tersimpan di database dengan timestamp
- Filter berdasarkan tanggal, waktu, dan status

## 🔧 Troubleshooting

### Relay tidak berfungsi:
- Cek koneksi power supply relay
- Pastikan GPIO 19 terhubung dengan benar
- Cek voltage solenoid lock (biasanya 12V)

### Sensor tidak akurat:
- Kalibrasi jarak trigger (saat ini < 7cm)
- Pastikan HC-SR04 mendapat power stabil
- Cek koneksi TRIG/ECHO pins

### Web interface tidak update:
- Cek koneksi WiFi ESP32
- Pastikan server IP address benar
- Cek log serial ESP32

## 📊 API Endpoints

- `GET /iot/getdata.php` - Ambil data events dengan filter
- `POST /iot/save_data.php` - Simpan data sensor
- `POST /iot/send_command.php` - Kirim command kontrol
- `GET /iot/command.txt` - Baca command aktif
- `POST /iot/reset_command.php` - Reset command

## 🔒 Fitur Keamanan

- Command otomatis di-reset setelah eksekusi
- Validasi input di server-side
- Prepared statements untuk database
- HTTPS recommended untuk production

## 📈 Pengembangan Lanjutan

- Tambahkan RFID/NFC untuk akses authorized
- Implementasi scheduling otomatis (cron jobs)
- Notifikasi email/SMS untuk events penting
- Integration dengan smart home systems
- Mobile app companion

---

**Catatan**: Pastikan semua komponen mendapat power supply yang cukup dan ground terhubung dengan benar untuk menghindari kerusakan hardware.
