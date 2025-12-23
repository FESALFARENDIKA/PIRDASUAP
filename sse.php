<?php
header('Content-Type: text/event-stream');
header('Cache-Control: no-cache');
header('Connection: keep-alive');

// Koneksi database
$conn = new mysqli("localhost", "root", "", "iot_pintu");

// Cek koneksi
if ($conn->connect_error) {
    die("Connection failed: " . $conn->connect_error);
}

while (true) {
    // Ambil semua data event pintu terbaru (selalu 20 terakhir)
    $result = $conn->query("SELECT * FROM door_events ORDER BY id DESC LIMIT 20");
    $data = [];
    while ($row = $result->fetch_assoc()) {
        $data[] = $row;
    }

    $eventData = array_reverse($data);
    echo "data: " . json_encode(['type' => 'events', 'data' => $eventData]) . "\n\n";
    ob_flush();
    flush();

    // Ambil status pintu dari command.txt
    $command = trim(file_get_contents('command.txt'));
    $status = ($command == 'open') ? 'Terbuka' : 'Tertutup';

    // Cek apakah ada file status keamanan
    $securityFile = 'command.txt';
    $lock = false;
    if (file_exists($securityFile)) {
        $securityStatus = trim(file_get_contents($securityFile));
        $lock = ($securityStatus == 'lock');
    }

    echo "data: " . json_encode(['type' => 'status', 'status' => $status]) . "\n\n";
    echo "data: " . json_encode(['type' => 'security', 'lock' => $lock]) . "\n\n";
    ob_flush();
    flush();

    sleep(2); // Update setiap 2 detik
}
?>
