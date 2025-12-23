<?php
// Script untuk cek IP address server
echo "<h1>Server IP Information</h1>";

// Get local IP
$localIP = getHostByName(getHostName());
echo "<p><strong>Local IP Address:</strong> " . $localIP . "</p>";

// Get all network interfaces
$interfaces = net_get_interfaces();
echo "<h2>All Network Interfaces:</h2>";
foreach($interfaces as $name => $interface) {
    if (isset($interface['unicast'])) {
        foreach($interface['unicast'] as $unicast) {
            if ($unicast['address'] != '127.0.0.1' && $unicast['address'] != '::1') {
                echo "<p><strong>$name:</strong> " . $unicast['address'] . "</p>";
            }
        }
    }
}

echo "<hr>";
echo "<p><strong>Instructions:</strong></p>";
echo "<p>1. Copy salah satu IP address di atas (biasanya dimulai dengan 192.168.x.x)</p>";
echo "<p>2. Update Arduino code:</p>";
echo "<pre>const char* serverName = \"http://[IP_ADDRESS]/iot/save_data.php\";</pre>";
echo "<p>3. Contoh: http://192.168.1.100/iot/save_data.php</p>";
?>
