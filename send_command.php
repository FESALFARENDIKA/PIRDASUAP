<?php
header('Content-Type: application/json');

// Ambil data JSON dari request
$input = json_decode(file_get_contents('php://input'), true);

if (isset($input['command'])) {
    $command = $input['command'];

    // Validasi command
    if ($command === 'open' || $command === 'close') {
        // Simpan command ke file
        file_put_contents('command.txt', $command);

        echo json_encode(['success' => true, 'message' => 'Command sent successfully']);
    } else {
        echo json_encode(['success' => false, 'message' => 'Invalid command']);
    }
} else {
    echo json_encode(['success' => false, 'message' => 'No command provided']);
}
?>
