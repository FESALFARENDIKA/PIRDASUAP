<?php
// Koneksi database
$conn = new mysqli("localhost", "root", "", "iot_pintu");

// Cek koneksi
if ($conn->connect_error) {
    die("Koneksi gagal: " . $conn->connect_error);
}

// Cek apakah data dikirim
if (!isset($_POST['status'])) {
    die("Data status tidak ditemukan");
}

// Ambil & validasi data
$status = $_POST['status'];

if ($status !== 'pintu_buka' && $status !== 'pintu_tutup') {
    die("Status tidak valid");
}

// Simpan ke database (prepared statement)
$stmt = $conn->prepare("INSERT INTO door_events (status) VALUES (?)");
$stmt->bind_param("s", $status);

if ($stmt->execute()) {
    echo "OK";
} else {
    echo "Gagal menyimpan";
}

$stmt->close();
$conn->close();
?>
