<?php
// Reset command.txt setelah command dieksekusi
if (isset($_POST['reset'])) {
    file_put_contents('command.txt', '');
    echo json_encode(['success' => true, 'message' => 'Command reset']);
} else {
    echo json_encode(['success' => false, 'message' => 'Invalid request']);
}
?>
