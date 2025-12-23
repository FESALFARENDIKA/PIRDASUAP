<?php
header('Content-Type: application/json');

$input = json_decode(file_get_contents('php://input'), true);

if (isset($input['command'])) {
    $command = $input['command'];

    if ($command === 'lock') {
        file_put_contents('command.txt', 'lock');
        echo json_encode(['success' => true, 'message' => 'Security lock', 'lock' => true]);
    } elseif ($command === 'unlock') {
        file_put_contents('command.txt', 'unlock');
        echo json_encode(['success' => true, 'message' => 'Security unlock', 'lock' => false]);
    } else {
        echo json_encode(['success' => false, 'message' => 'Invalid security command']);
    }
} else {
    echo json_encode(['success' => false, 'message' => 'No command provided']);
}
?>
