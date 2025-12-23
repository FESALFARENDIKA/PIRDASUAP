from pptx import Presentation
from pptx.util import Inches, Pt
from pptx.dml.color import RGBColor

# Create presentation
prs = Presentation()

# Slide 1: Title Slide
slide = prs.slides.add_slide(prs.slide_layouts[0])
title = slide.shapes.title
title.text = "IoT Automatic Door System"
subtitle = slide.placeholders[1]
subtitle.text = "Sistem Pintu Otomatis Berbasis Internet of Things\n\nOleh: [Nama Anda]"

# Slide 2: Why This Project
slide = prs.slides.add_slide(prs.slide_layouts[1])
title = slide.shapes.title
title.text = "Mengapa Project Ini Dibuat?"
content = slide.placeholders[1]
content.text = """• Membuat sistem pintu otomatis yang dapat membuka secara otomatis saat ada orang yang mendekat
• Mengintegrasikan teknologi IoT untuk monitoring dan kontrol jarak jauh melalui web
• Meningkatkan efisiensi dan kenyamanan akses
• Memberikan fitur keamanan dengan kemampuan kunci sensor
• Mencatat aktivitas pintu untuk analisis pengunjung"""

# Slide 3: Components/Tools
slide = prs.slides.add_slide(prs.slide_layouts[1])
title = slide.shapes.title
title.text = "Alat dan Komponen yang Digunakan"
content = slide.placeholders[1]
content.text = """• ESP32 Board - Mikrokontroler utama dengan WiFi
• HC-SR04 Ultrasonic Sensor - Sensor jarak untuk mendeteksi objek
• Servo Motor - Untuk menggerakkan pintu
• Kabel jumper dan breadboard - Untuk koneksi
• Power supply 5V - Sumber daya
• Software: Arduino IDE, PHP, HTML/CSS/JavaScript"""

# Slide 4: Wiring/Circuit Diagram
slide = prs.slides.add_slide(prs.slide_layouts[1])
title = slide.shapes.title
title.text = "Diagram Rangkaian"
content = slide.placeholders[1]
content.text = """Rangkaian Koneksi:

ESP32 BOARD          HC-SR04 SENSOR         SERVO MOTOR
+────────────────────+ +────────────────────+ +────────────────────+
| GPIO 18 ──► SIGNAL | | VCC ◄── 5V ESP32   | | SIGNAL ◄── GPIO 18 |
| GPIO 26 ──► TRIG   | | GND ◄── GND ESP32  | | VCC ◄── 5V ESP32   |
| GPIO 25 ◄── ECHO   | | TRIG ◄── GPIO 26   | | GND ◄── GND ESP32  |
| 5V ─────► POWER    | | ECHO ──► GPIO 25   | +────────────────────+
| GND ────► GROUND   | +────────────────────+
+────────────────────+

Koneksi Pin:
- Servo Motor: Signal ke GPIO 18 ESP32
- HC-SR04: TRIG ke GPIO 26, ECHO ke GPIO 25
- Power: Semua komponen menggunakan 5V dan GND dari ESP32"""

# Slide 5: Features
slide = prs.slides.add_slide(prs.slide_layouts[1])
title = slide.shapes.title
title.text = "Fitur-Fitur Sistem"
content = slide.placeholders[1]
content.text = """• Pembukaan Otomatis: Pintu terbuka saat objek terdeteksi dalam jarak 7cm
• Penutupan Otomatis: Pintu tertutup 3 detik setelah objek meninggalkan area
• Kontrol Manual: Buka/Tutup pintu melalui dashboard web
• Mode Keamanan: Kunci sensor untuk mencegah pembukaan otomatis
• Mode Remote: Pintu tetap terbuka sampai ditutup manual
• Logging Aktivitas: Mencatat setiap buka/tutup pintu dengan timestamp
• Real-time Monitoring: Update status pintu secara real-time
• Statistik Pengunjung: Hitung jumlah pengunjung berdasarkan aktivitas pintu"""

# Slide 6: IoT Implementation
slide = prs.slides.add_slide(prs.slide_layouts[1])
title = slide.shapes.title
title.text = "Aspek Internet of Things (IoT)"
content = slide.placeholders[1]
content.text = """• Konektivitas WiFi: ESP32 terhubung ke jaringan WiFi untuk komunikasi
• Web Server: Menggunakan HTTP untuk komunikasi antara ESP32 dan server
• Real-time Communication: Server-Sent Events (SSE) untuk update real-time
• Database Integration: Menyimpan data aktivitas di database MySQL
• RESTful API: Endpoint untuk mengirim perintah dan menerima data
• Remote Access: Kontrol dan monitoring dari perangkat apa saja via browser
• Data Analytics: Visualisasi data pengunjung dalam bentuk grafik
• Security: Sistem autentikasi dan validasi untuk keamanan data"""

# Slide 7: Dashboard
slide = prs.slides.add_slide(prs.slide_layouts[1])
title = slide.shapes.title
title.text = "Dashboard Monitoring"
content = slide.placeholders[1]
content.text = """• Interface Web Modern: Desain responsif dengan gradient background
• Kontrol Manual: Tombol buka/tutup pintu dan toggle kunci sensor
• Status Real-time: Indikator status pintu dan keamanan
• Log Aktivitas: Tabel kronologis aktivitas pintu dengan pagination
• Filter Data: Filter berdasarkan tanggal, waktu, dan status
• Counter Pengunjung: Menampilkan jumlah pengunjung hari ini
• Grafik Aktivitas: Chart line menunjukkan aktivitas per jam
• Server-Sent Events: Update otomatis tanpa refresh halaman"""

# Slide 8: Conclusion
slide = prs.slides.add_slide(prs.slide_layouts[1])
title = slide.shapes.title
title.text = "Kesimpulan"
content = slide.placeholders[1]
content.text = """• Project ini berhasil mengimplementasikan sistem pintu otomatis berbasis IoT
• Menggabungkan hardware (ESP32, sensor, servo) dengan software (web dashboard)
• Menyediakan fitur lengkap untuk monitoring dan kontrol jarak jauh
• Dapat dikembangkan lebih lanjut dengan fitur tambahan seperti notifikasi, integrasi dengan smart home, dll.
• Meningkatkan efisiensi dan keamanan akses pintu tradisional"""

# Save the presentation
prs.save('IoT_Automatic_Door_System.pptx')
print("PPT berhasil dibuat: IoT_Automatic_Door_System.pptx")
