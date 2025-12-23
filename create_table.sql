-- Buat database jika belum ada
CREATE DATABASE IF NOT EXISTS iot_pintu;

-- Gunakan database
USE iot_pintu;

-- Buat tabel door_events
CREATE TABLE IF NOT EXISTS door_events (
    id INT AUTO_INCREMENT PRIMARY KEY,
    status ENUM('pintu_buka', 'pintu_tutup') NOT NULL,
    waktu TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- (Opsional) Jika ingin menyimpan tabel sensor_data lama, tapi tidak digunakan lagi
-- CREATE TABLE IF NOT EXISTS sensor_data (
--     id INT AUTO_INCREMENT PRIMARY KEY,
--     jarak FLOAT NOT NULL,
--     waktu TIMESTAMP DEFAULT CURRENT_TIMESTAMP
-- );
