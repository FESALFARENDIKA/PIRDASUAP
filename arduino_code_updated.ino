#include <WiFi.h>
#include <HTTPClient.h>

// ================== PIN ==================
#define TRIG_PIN 26
#define ECHO_PIN 25
#define SERVO_PIN 18
#define RELAY_PIN 19

// ================== WIFI & SERVER ==================
const char* ssid = "vivo V50";
const char* password = "kemal123";
const char* serverName = "http://10.110.103.140/iot/save_data.php";

// ================== SERVO ==================
#define SERVO_FREQ 50
#define SERVO_RESOLUTION 16

uint32_t dutyOpen  = 1638;
uint32_t dutyClose = 4915;

// ================== RELAY ==================
#define RELAY_UNLOCK HIGH   // Relay aktif HIGH
#define RELAY_LOCK LOW      // Relay non-aktif LOW

// ================== STATUS ==================
bool pintuTerbuka = false;
bool dataTerkirim = false;
bool relayAktif = false;

// ================== TIMER ==================
unsigned long waktuServo = 0;
unsigned long waktuSensor = 0;
unsigned long waktuRelay = 0;

// ================== SENSOR ==================
float jarak = -1;

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);

  // Inisialisasi Relay (LOCK position)
  digitalWrite(RELAY_PIN, RELAY_LOCK);
  relayAktif = false;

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

  // === CEK COMMAND DARI WEB SETIAP 500ms ===
  if (sekarang - waktuSensor >= 500) {
    waktuSensor = sekarang;
    jarak = bacaJarak();
    Serial.print("Jarak: ");
    Serial.println(jarak);

    // Cek command dari web interface
    cekCommandWeb();
  }

  // === EVENT DETEKSI OBJEK & BUKA PINTU ===
  if (jarak > 0 && jarak < 7 && !pintuTerbuka) {
    bukaPintu();

    // KIRIM DATA BUKA PINTU
    kirimData("pintu_buka");
  }

  // === TUTUP OTOMATIS SETELAH 4 DETIK ===
  if (pintuTerbuka && sekarang - waktuServo >= 4000) {
    tutupPintu();

    // KIRIM DATA TUTUP PINTU
    kirimData("pintu_tutup");
  }

  // === MATIKAN RELAY SETELAH 2 DETIK ===
  if (relayAktif && sekarang - waktuRelay >= 2000) {
    kunciPintu();
  }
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
  Serial.println("PINTU DIBUKA");
  ledcWrite(SERVO_PIN, dutyOpen);
  pintuTerbuka = true;
  waktuServo = millis();
}

void tutupPintu() {
  Serial.println("PINTU DITUTUP");
  ledcWrite(SERVO_PIN, dutyClose);
  pintuTerbuka = false;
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

void cekCommandWeb() {
  // Baca command dari file command.txt (harus disediakan oleh web server)
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin("http://10.110.103.140/iot/command.txt");

    int httpCode = http.GET();
    if (httpCode == 200) {
      String command = http.getString();
      command.trim();

      if (command == "open" && !relayAktif) {
        Serial.println("COMMAND: BUKA PINTU DARI WEB");
        bukaPintuRelay();

        // Reset command setelah dieksekusi
        kirimCommandReset();
      }
      else if (command == "close" && relayAktif) {
        Serial.println("COMMAND: TUTUP PINTU DARI WEB");
        kunciPintu();

        // Reset command setelah dieksekusi
        kirimCommandReset();
      }
    }
    http.end();
  }
}

void bukaPintuRelay() {
  Serial.println("RELAY: PINTU DIBUKA");
  digitalWrite(RELAY_PIN, RELAY_UNLOCK);
  relayAktif = true;
  waktuRelay = millis();

  // Kirim data ke server
  kirimData("pintu_buka");
}

void kunciPintu() {
  Serial.println("RELAY: PINTU DIKUNCI");
  digitalWrite(RELAY_PIN, RELAY_LOCK);
  relayAktif = false;
}

void kirimCommandReset() {
  // Reset command.txt ke kondisi kosong atau "none"
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin("http://10.110.103.140/iot/reset_command.php");
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");

    String postData = "reset=1";
    http.POST(postData);
    http.end();
  }
}
