#include <WiFi.h>
#include <HTTPClient.h>

// ================== PIN ==================
#define TRIG_PIN 26
#define ECHO_PIN 25
#define SERVO_PIN 18

// ================== WIFI & SERVER ==================
const char* ssid = "vivo V50";
const char* password = "kemal123";
const char* serverName = "http://10.110.103.140/iot/save_data.php";

// ================== SERVO ==================
#define SERVO_FREQ 50
#define SERVO_RESOLUTION 16

uint32_t dutyOpen  = 1638;
uint32_t dutyClose = 4915;

// ================== STATUS ==================
bool pintuTerbuka = false;
bool dataTerkirim = false;
bool pintuTerkunci = false;  // Mode kunci - sensor tidak bisa buka pintu
bool remoteMode = false;     // Mode remote - pintu tidak auto tutup

// ================== TIMER ==================
unsigned long waktuServo = 0;
unsigned long waktuSensor = 0;
unsigned long waktuCommand = 0;
unsigned long waktuObjekHilang = 0;  // Timer untuk objek hilang

// ================== SENSOR ==================
float jarak = -1;

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  ledcAttach(SERVO_PIN, SERVO_FREQ, SERVO_RESOLUTION);
  ledcWrite(SERVO_PIN, dutyClose);

  // === KONEKSI WIFI ===
  WiFi.begin(ssid, password);
  Serial.print("Connecting WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected");
}

void loop() {
  unsigned long sekarang = millis();

  // === CEK COMMAND DARI WEB SETIAP 2 DETIK ===
  if (sekarang - waktuCommand >= 2000) {
    waktuCommand = sekarang;
    cekCommandWeb();
  }

  // === LOGIKA PINTU SENSOR ===
  // Hanya berfungsi jika tidak terkunci
  Serial.print("Status - Lock: ");
  Serial.print(pintuTerkunci ? "lock" : "UNlock");
  Serial.print(", Remote: ");
  Serial.print(remoteMode ? "YES" : "NO");
  Serial.print(", Door: ");
  Serial.println(pintuTerbuka ? "OPEN" : "CLOSED");

  if (!pintuTerkunci) {
    // === BACA SENSOR SETIAP 100 ms ===
    if (sekarang - waktuSensor >= 100) {
      waktuSensor = sekarang;
      jarak = bacaJarak();
      Serial.print("Jarak: ");
      Serial.println(jarak);
    }
    // Jika ada objek (jarak < 7cm) dan pintu tertutup
    if (jarak > 0 && jarak < 7 && !pintuTerbuka) {
      bukaPintu();
      kirimData("pintu_buka");
      waktuObjekHilang = 0;  // Reset timer objek hilang
    }
    // Jika pintu terbuka dan objek masih ada, reset timer
    else if (jarak > 0 && jarak < 7 && pintuTerbuka) {
      waktuObjekHilang = 0;  // Reset timer karena objek masih ada
    }
    // Jika pintu terbuka tapi objek hilang (jarak >= 7cm)
    else if ((jarak < 0 || jarak >= 7) && pintuTerbuka) {
      // Jika belum start timer objek hilang, start sekarang
      if (waktuObjekHilang == 0) {
        waktuObjekHilang = sekarang;
        Serial.println("OBJEK HILANG: Menunggu 3 detik sebelum tutup");
      }
      // Jika sudah 3 detik sejak objek hilang, tutup pintu
      else if (sekarang - waktuObjekHilang >= 3000) {
        tutupPintu();
        kirimData("pintu_tutup");
        waktuObjekHilang = 0;  // Reset timer
      }
    }
  }

  // === MODE REMOTE: TIDAK ADA AUTO-CLOSE ===
  // Pintu remote tetap terbuka sampai manual close
  // Tidak ada auto-close untuk mode remote
}

// ================== FUNGSI ==================

float bacaJarak() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1;

  return duration * 0.034 / 2;
}

void bukaPintu() {
  Serial.println("AUTO: PINTU DIBUKA");
  ledcWrite(SERVO_PIN, dutyOpen);
  pintuTerbuka = true;
  waktuServo = millis();
}

void tutupPintu() {
  Serial.println("AUTO: PINTU DITUTUP");
  ledcWrite(SERVO_PIN, dutyClose);
  pintuTerbuka = false;
}

void bukaPintuRemote() {
  Serial.println("REMOTE: PINTU DIBUKA DARI WEB - MODE CONTINUOUS - NO AUTO CLOSE");
  remoteMode = true;  // Aktifkan mode remote - TIDAK ADA auto tutup
  pintuTerkunci = false;  // Pastikan tidak terkunci saat remote open
  ledcWrite(SERVO_PIN, dutyOpen);
  pintuTerbuka = true;

  // Kirim data ke server
  kirimData("pintu_buka");
}

void tutupPintuRemote() {
  Serial.println("REMOTE: PINTU DITUTUP DARI WEB");
  remoteMode = false;  // Matikan mode remote
  ledcWrite(SERVO_PIN, dutyClose);
  pintuTerbuka = false;

  // Kirim data ke server
  kirimData("pintu_tutup");
}

void cekCommandWeb() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    // Gunakan serverName tapi ganti endpoint
    String commandUrl = String(serverName);
    commandUrl.replace("save_data.php", "command.txt");
    http.begin(commandUrl);

    Serial.print("🔍 Checking commands... ");

    int httpCode = http.GET();
    Serial.print("HTTP: ");
    Serial.print(httpCode);

    if (httpCode == 200) {
      String command = http.getString();
      command.trim();

      Serial.print(" | CMD: '");
      Serial.print(command);
      Serial.println("'");

      if (command == "open") {
        if (!pintuTerbuka) {
          Serial.println("▶️  EXECUTING: OPEN DOOR (CONTINUOUS MODE)");
          bukaPintuRemote();
          kirimCommandReset();
        } else {
          Serial.println("⚠️  DOOR ALREADY OPEN - IGNORING OPEN COMMAND");
        }
      }
      else if (command == "close") {
        if (pintuTerbuka) {
          Serial.println("⏹️  EXECUTING: CLOSE DOOR");
          tutupPintuRemote();
          kirimCommandReset();
        } else {
          Serial.println("⚠️  DOOR ALREADY CLOSED - IGNORING CLOSE COMMAND");
        }
      }
      else if (command == "lock") {
        Serial.println("🔒 EXECUTING: LOCK SENSOR");
        pintuTerkunci = true;
        kirimData("pintu_kunci");
        kirimCommandReset();
      }
      else if (command == "unlock") {
        Serial.println("🔓 EXECUTING: UNLOCK SENSOR");
        pintuTerkunci = false;
        kirimData("pintu_buka_kunci");
        kirimCommandReset();
      }
      else if (command == "") {
        // No command - silent
      }
      else {
        Serial.print("❓ UNKNOWN COMMAND: ");
        Serial.println(command);
      }
    } else {
      Serial.println(" | FAILED");
    }
    http.end();
  } else {
    Serial.println("❌ WiFi not connected");
  }
}

void kirimCommandReset() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String resetUrl = String(serverName);
    resetUrl.replace("save_data.php", "reset_command.php");
    http.begin(resetUrl);
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");

    String postData = "reset=1";
    int responseCode = http.POST(postData);
    Serial.print("Reset command response: ");
    Serial.println(responseCode);
    http.end();
  }
}

void kirimData(String status) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverName);
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");

    String postData = "status=" + status;
    int httpResponseCode = http.POST(postData);

    Serial.print("HTTP Response: ");
    Serial.println(httpResponseCode);

    http.end();
  }
}
