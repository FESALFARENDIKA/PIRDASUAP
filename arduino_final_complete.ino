/*
 * SISTEM IoT PINTU OTOMATIS DENGAN KONTROL REMOTE
 * Features:
 * - Sensor HC-SR04 untuk deteksi otomatis
 * - Kontrol remote via web interface
 * - Mode kunci sensor (security lock)
 * - Continuous remote opening (tidak auto-tutup)
 * - Real-time monitoring dan logging
 */

#include <WiFi.h>
#include <HTTPClient.h>

// ===================== KONFIGURASI PIN =====================
#define TRIG_PIN        26    // Pin trigger HC-SR04
#define ECHO_PIN        25    // Pin echo HC-SR04
#define SERVO_PIN       18    // Pin servo motor

// ===================== KONFIGURASI WIFI =====================
const char* WIFI_SSID = "vivo V50";
const char* WIFI_PASSWORD = "kemal123";

// ===================== KONFIGURASI SERVER =====================
const char* SERVER_IP = "http://192.168.1.21/iot/";

// ===================== KONFIGURASI SERVO =====================
#define SERVO_FREQ      50
#define SERVO_RESOLUTION 16
#define SERVO_OPEN      1638  // Duty cycle untuk buka
#define SERVO_CLOSE     4915  // Duty cycle untuk tutup

// ===================== KONFIGURASI SENSOR =====================
#define SENSOR_THRESHOLD 7.0  // Jarak threshold dalam cm
#define SENSOR_INTERVAL  100  // Interval baca sensor (ms)

// ===================== KONFIGURASI COMMAND =====================
#define COMMAND_INTERVAL 2000 // Interval cek command (ms)
#define AUTO_CLOSE_DELAY 4000 // Delay auto-close untuk sensor (ms)

// ===================== VARIABLE STATUS =====================
bool doorOpen = false;        // Status pintu terbuka/tutup
bool sensorlock = false;    // Mode kunci sensor
bool remoteMode = false;      // Mode remote (continuous)
bool dataSent = false;        // Flag untuk logging

// ===================== VARIABLE TIMER =====================
unsigned long sensorTimer = 0;
unsigned long commandTimer = 0;
unsigned long doorTimer = 0;

// ===================== VARIABLE SENSOR =====================
float distance = -1.0;

// ===================== SETUP =====================
void setup() {
  // Inisialisasi Serial
  Serial.begin(115200);
  Serial.println("\n=== IoT Door System Starting ===");

  // Konfigurasi pin
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Setup servo PWM
  ledcAttach(SERVO_PIN, SERVO_FREQ, SERVO_RESOLUTION);
  ledcWrite(0, SERVO_CLOSE);  // Posisi awal tertutup

  Serial.println("✓ Servo initialized");

  // Koneksi WiFi
  connectWiFi();

  Serial.println("✓ System ready");
  Serial.println("===============================");
}

// ===================== LOOP UTAMA =====================
void loop() {
  unsigned long currentTime = millis();

  // === 1. BACA SENSOR ===
  if (currentTime - sensorTimer >= SENSOR_INTERVAL) {
    sensorTimer = currentTime;
    distance = readUltrasonicSensor();

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }

  // === 2. CEK COMMAND DARI WEB ===
  if (currentTime - commandTimer >= COMMAND_INTERVAL) {
    commandTimer = currentTime;
    checkWebCommands();
  }

  // === 3. LOGIKA PINTU ===
  // Deteksi objek otomatis (hanya jika sensor tidak terkunci)
  if (!sensorlock && distance > 0 && distance < SENSOR_THRESHOLD && !doorOpen) {
    openDoorAutomatic();
  }

  // Auto-close untuk mode sensor (bukan remote)
  if (doorOpen && !remoteMode && currentTime - doorTimer >= AUTO_CLOSE_DELAY) {
    closeDoorAutomatic();
  }
}

// ===================== FUNGSI SENSOR =====================
float readUltrasonicSensor() {
  // Trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) return -1.0;

  // Calculate distance in cm
  float distance = duration * 0.034 / 2.0;
  return distance;
}

// ===================== FUNGSI PINTU =====================
void openDoorAutomatic() {
  Serial.println("🚪 AUTO: Door opening (sensor detected)");
  ledcWrite(0, SERVO_OPEN);
  doorOpen = true;
  doorTimer = millis();
  remoteMode = false;

  sendLogData("pintu_buka");
}

void closeDoorAutomatic() {
  Serial.println("🚪 AUTO: Door closing (timeout)");
  ledcWrite(0, SERVO_CLOSE);
  doorOpen = false;
  remoteMode = false;

  sendLogData("pintu_tutup");
}

void openDoorRemote() {
  Serial.println("🌐 REMOTE: Door opening (web command)");
  ledcWrite(0, SERVO_OPEN);
  doorOpen = true;
  doorTimer = millis();
  remoteMode = true;  // Mode continuous - tidak auto tutup

  sendLogData("pintu_buka");
}

void closeDoorRemote() {
  Serial.println("🌐 REMOTE: Door closing (web command)");
  ledcWrite(0, SERVO_CLOSE);
  doorOpen = false;
  remoteMode = false;

  sendLogData("pintu_tutup");
}

// ===================== FUNGSI COMMAND =====================
void checkWebCommands() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("❌ WiFi disconnected");
    connectWiFi();
    return;
  }

  HTTPClient http;

  // Cek command file
  String commandUrl = String(SERVER_IP) + "command.txt";
  http.begin(commandUrl);

  Serial.print("📡 Checking commands from: ");
  Serial.println(commandUrl);

  int httpCode = http.GET();

  if (httpCode == 200) {
    String command = http.getString();
    command.trim();

    Serial.print("📨 Command received: ");
    Serial.println(command);

    // Process commands
    if (command == "open" && !doorOpen) {
      openDoorRemote();
      resetCommand();

    } else if (command == "close" && doorOpen) {
      closeDoorRemote();
      resetCommand();

    } else if (command == "lock") {
      sensorlock = true;
      Serial.println("🔒 SECURITY: Sensor lock - automatic detection disabled");
      sendLogData("pintu_kunci");
      resetCommand();

    } else if (command == "unlock") {
      sensorlock = false;
      Serial.println("🔓 SECURITY: Sensor unlock - automatic detection enabled");
      sendLogData("pintu_buka_kunci");
      resetCommand();

    } else if (command == "") {
      // Empty command - normal state
      Serial.println("📭 No pending commands");

    } else {
      Serial.print("⚠️  Unknown command: ");
      Serial.println(command);
    }

  } else {
    Serial.print("❌ HTTP Error: ");
    Serial.println(httpCode);
  }

  http.end();
}

void resetCommand() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String resetUrl = String(SERVER_IP) + "reset_command.php";

    http.begin(resetUrl);
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");

    String postData = "reset=1";
    int responseCode = http.POST(postData);

    Serial.print("🔄 Command reset response: ");
    Serial.println(responseCode);

    http.end();
  }
}

// ===================== FUNGSI DATA LOGGING =====================
void sendLogData(String status) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("❌ Cannot send data - WiFi disconnected");
    return;
  }

  HTTPClient http;
  String dataUrl = String(SERVER_IP) + "save_data.php";

  http.begin(dataUrl);
  http.addHeader("Content-Type", "application/x-www-form-urlencoded");

  String postData = "status=" + status;
  int responseCode = http.POST(postData);

  Serial.print("💾 Data sent: ");
  Serial.print(status);
  Serial.print(" (Response: ");
  Serial.print(responseCode);
  Serial.println(")");

  http.end();
}

// ===================== FUNGSI WIFI =====================
void connectWiFi() {
  Serial.print("🔗 Connecting to WiFi: ");
  Serial.println(WIFI_SSID);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ WiFi connected!");
    Serial.print("📍 IP Address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\n❌ WiFi connection failed!");
  }
}

// ===================== STATUS REPORT =====================
void printSystemStatus() {
  Serial.println("\n=== SYSTEM STATUS ===");
  Serial.print("Door Open: ");
  Serial.println(doorOpen ? "YES" : "NO");
  Serial.print("Sensor lock: ");
  Serial.println(sensorlock ? "YES" : "NO");
  Serial.print("Remote Mode: ");
  Serial.println(remoteMode ? "YES" : "NO");
  Serial.print("WiFi Connected: ");
  Serial.println(WiFi.status() == WL_CONNECTED ? "YES" : "NO");
  Serial.println("====================");
}
