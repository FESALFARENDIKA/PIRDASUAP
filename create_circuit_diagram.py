import svgwrite

# Create SVG drawing
dwg = svgwrite.Drawing('circuit_diagram.svg', size=('800px', '400px'))

# Define colors
esp32_color = '#4CAF50'
sensor_color = '#2196F3'
servo_color = '#FF9800'
wire_color = '#333333'
text_color = '#000000'

# Add title
dwg.add(dwg.text('IoT Automatic Door System - Circuit Diagram',
                 insert=(10, 20),
                 font_size='18px',
                 font_family='Arial',
                 font_weight='bold',
                 fill=text_color))

# ESP32 Board (left)
esp32_x, esp32_y = 50, 80
esp32_width, esp32_height = 120, 150

# ESP32 rectangle
dwg.add(dwg.rect(insert=(esp32_x, esp32_y),
                 size=(esp32_width, esp32_height),
                 fill=esp32_color,
                 stroke='black',
                 stroke_width=2,
                 rx=10))

# ESP32 label
dwg.add(dwg.text('ESP32', insert=(esp32_x + 30, esp32_y + 20),
                 font_size='16px',
                 font_family='Arial',
                 font_weight='bold',
                 fill='white'))

# ESP32 pins
pins = [
    ('5V', esp32_y + 30),
    ('GND', esp32_y + 50),
    ('GPIO 18', esp32_y + 70),
    ('GPIO 26', esp32_y + 90),
    ('GPIO 25', esp32_y + 110),
    ('3.3V', esp32_y + 130)
]

for pin_text, y_pos in pins:
    dwg.add(dwg.text(pin_text, insert=(esp32_x + 10, y_pos),
                     font_size='12px',
                     font_family='Arial',
                     fill='white'))

# HC-SR04 Sensor (middle)
sensor_x, sensor_y = 300, 100
sensor_width, sensor_height = 120, 100

dwg.add(dwg.rect(insert=(sensor_x, sensor_y),
                 size=(sensor_width, sensor_height),
                 fill=sensor_color,
                 stroke='black',
                 stroke_width=2,
                 rx=10))

dwg.add(dwg.text('HC-SR04', insert=(sensor_x + 20, sensor_y + 20),
                 font_size='14px',
                 font_family='Arial',
                 font_weight='bold',
                 fill='white'))

# HC-SR04 pins
sensor_pins = [
    ('VCC', sensor_y + 35),
    ('TRIG', sensor_y + 50),
    ('ECHO', sensor_y + 65),
    ('GND', sensor_y + 80)
]

for pin_text, y_pos in sensor_pins:
    dwg.add(dwg.text(pin_text, insert=(sensor_x + 10, y_pos),
                     font_size='12px',
                     font_family='Arial',
                     fill='white'))

# Servo Motor (right)
servo_x, servo_y = 550, 100
servo_width, servo_height = 120, 100

dwg.add(dwg.rect(insert=(servo_x, servo_y),
                 size=(servo_width, servo_height),
                 fill=servo_color,
                 stroke='black',
                 stroke_width=2,
                 rx=10))

dwg.add(dwg.text('Servo Motor', insert=(servo_x + 15, servo_y + 20),
                 font_size='14px',
                 font_family='Arial',
                 font_weight='bold',
                 fill='white'))

# Servo pins
servo_pins = [
    ('VCC', servo_y + 35),
    ('GND', servo_y + 50),
    ('SIGNAL', servo_y + 65)
]

for pin_text, y_pos in servo_pins:
    dwg.add(dwg.text(pin_text, insert=(servo_x + 10, y_pos),
                     font_size='12px',
                     font_family='Arial',
                     fill='white'))

# Draw connection lines

# 5V connections
dwg.add(dwg.line(start=(esp32_x + esp32_width, esp32_y + 30),
                 end=(sensor_x, sensor_y + 35),
                 stroke=wire_color,
                 stroke_width=3))

dwg.add(dwg.line(start=(sensor_x + sensor_width, sensor_y + 35),
                 end=(servo_x, servo_y + 35),
                 stroke=wire_color,
                 stroke_width=3))

# GND connections
dwg.add(dwg.line(start=(esp32_x + esp32_width, esp32_y + 50),
                 end=(sensor_x, sensor_y + 80),
                 stroke=wire_color,
                 stroke_width=3))

dwg.add(dwg.line(start=(sensor_x + sensor_width, sensor_y + 80),
                 end=(servo_x, servo_y + 50),
                 stroke=wire_color,
                 stroke_width=3))

# GPIO 18 (Servo Signal)
dwg.add(dwg.line(start=(esp32_x + esp32_width, esp32_y + 70),
                 end=(servo_x, servo_y + 65),
                 stroke=wire_color,
                 stroke_width=3))

# GPIO 26 (TRIG)
dwg.add(dwg.line(start=(esp32_x + esp32_width, esp32_y + 90),
                 end=(sensor_x, sensor_y + 50),
                 stroke=wire_color,
                 stroke_width=3))

# GPIO 25 (ECHO)
dwg.add(dwg.line(start=(esp32_x + esp32_width, esp32_y + 110),
                 end=(sensor_x, sensor_y + 65),
                 stroke=wire_color,
                 stroke_width=3))

# Add connection labels
dwg.add(dwg.text('5V Power', insert=(250, 100),
                 font_size='12px',
                 font_family='Arial',
                 fill=text_color))

dwg.add(dwg.text('GND', insert=(250, 125),
                 font_size='12px',
                 font_family='Arial',
                 fill=text_color))

dwg.add(dwg.text('Signal', insert=(250, 145),
                 font_size='12px',
                 font_family='Arial',
                 fill=text_color))

dwg.add(dwg.text('TRIG', insert=(250, 165),
                 font_size='12px',
                 font_family='Arial',
                 fill=text_color))

dwg.add(dwg.text('ECHO', insert=(250, 185),
                 font_size='12px',
                 font_family='Arial',
                 fill=text_color))

# Save the SVG
dwg.save()

print("Circuit diagram berhasil dibuat: circuit_diagram.svg")
