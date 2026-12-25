# 🔌 Detailed Wiring Guide - Automatic Chicken Coop

## 📋 Connection Table

| Arduino Pin | Component | Pin/Terminal | Description |
|-------------|-----------|--------------|-------------|
| **A0** | Light sensor | Signal | Analog input 0-1023 |
| **A4 (SDA)** | RTC DS3231 | SDA | I2C data bus |
| **A4 (SDA)** | LCD I2C | SDA | I2C data bus |
| **A4 (SDA)** | INA226 | SDA | I2C data bus |
| **A5 (SCL)** | RTC DS3231 | SCL | I2C clock bus |
| **A5 (SCL)** | LCD I2C | SCL | I2C clock bus |
| **A5 (SCL)** | INA226 | SCL | I2C clock bus |
| **D2** | KY-040 encoder | CLK | Rotation (interrupt) |
| **D3** | Red LED | Anode (+) | Fault indicator |
| **D4** | KY-040 encoder | DT | Rotation |
| **D5** | KY-040 encoder | SW | Push button (`INPUT_PULLUP`) |
| **D6** | L298N | IN1 | Motor direction: down when HIGH |
| **D7** | L298N | IN2 | Motor direction: up when HIGH |
| **D8** | TOP limit switch | NO (Normally Open) | Door open detection |
| **D9** | BOTTOM limit switch | NO (Normally Open) | Door closed detection |
| **5V** | All modules but the RTC | VCC/+ | +5V power supply |
| **3V3** | RTC DS3231 | VCC | +3.3V, as fitted in the author's unit |
| **GND** | All modules | GND/- | Common ground |

## 🔧 Connection Details

### 📡 Light Sensor (LDR)
```
Arduino A0  ────┬──── LDR ──── +5V
                │
               10kΩ (Pull-down)
                │
               GND
```

### ⏰ RTC DS3231 Module
```
Arduino     RTC DS3231
──────────────────────
3V3     →   VCC
GND     →   GND  
A4(SDA) →   SDA
A5(SCL) →   SCL
```

### 🖥️ 16x2 LCD I2C
```
Arduino     LCD I2C
─────────────────────
5V      →   VCC
GND     →   GND
A4(SDA) →   SDA
A5(SCL) →   SCL
```

### 🔘 KY-040 Rotary Encoder
```
Arduino     KY-040
─────────────────────
5V      →   +
GND     →   GND
D2      →   CLK
D4      →   DT
D5      →   SW
```
Recommended filtering: 100nF ceramic capacitor between CLK and GND, and
another between DT and GND.

### 💡 Indicator LED
```
Arduino D3  ──── 220Ω Resistor ──── LED Anode(+) ──── LED Cathode(-) ──── GND
```

### 🏁 Limit Switch Sensors
```
                 TOP Limit Switch
Arduino D8  ────┬──── NO (Normally Open) ──── GND
                │
          10kΩ (Pull-up) OR use INPUT_PULLUP
                │
               +5V

                 BOTTOM Limit Switch  
Arduino D9  ────┬──── NO (Normally Open) ──── GND
                │
          10kΩ (Pull-up) OR use INPUT_PULLUP
                │
               +5V
```

### ⚡ L298N Motor Driver Module
```
Arduino     L298N       DC Motor      Power Supply
─────────────────────────────────────────────────────
D6      →   IN1
D7      →   IN2
            OUT1    →   Motor +
            OUT2    →   Motor -
5V      →   +5V (logic)
GND     →   GND
            +12V    ←                ← INA226 IN-
            GND     ←                ← 12V Supply -
```
If the door moves the wrong way, swap the two motor wires.

⚠️ IMPORTANT: Remove the 5V regulator jumper on the L298N
- Located behind the power terminal block (3 pins)
- Without removing it, 12V drops to ~7V
- External 5V supply required when jumper removed

Connections:
Arduino 5V → L298N +5V (logic) - AFTER removing jumper
INA226 IN- → L298N +12V (motor power)

### 📈 INA226 Current Sensor (motor only)
```
INA226      Goes to
──────────────────────────────────────
IN+     ←   12V, after the fuse
IN-     →   L298N +12V
VBS     ←   same point as IN+
VCC     ←   5V
GND     →   common ground
SDA     →   A4
SCL     →   A5
ALE         not connected
```
- `VBS` must be wired: it measures the 12V supply.
- The converter takes its 12V **before** the sensor, so that only the motor is measured.
- Keep the SDA and SCL wires short, and away from the motor wires.

## ⚡ Power Supply Schematic

```
12V 3A waterproof adapter, outside the enclosure
│
└─── 2A slow-blow fuse
     │
     ├─── INA226 (IN+ → IN-) ─── L298N (+12V, motor)
     │
     └─── MP1584 converter, set to 5.0V
          │
          ├─── Arduino Nano (5V pin) ─── 3V3 ─── RTC DS3231
          ├─── L298N (+5V logic)
          ├─── LCD I2C, INA226, encoder, LDR
          └─── LED + resistor
```

## 🔍 Important Points

### ⚠️ Electrical Safety
- **2A slow-blow fuse** on the 12V supply, first in line
- **Set the converter to 5.0V before connecting the Arduino**, then lock its screw
- **Unplug the 12V before plugging the USB cable**
- **No mains voltage inside the enclosure**
- **Flyback diodes** on motor (protection against voltage spikes)
- **100µF capacitor or more, rated 25V at least**, between L298N `+12V` and `GND`, as close to the
  module as possible, so **after** the INA226. Its striped leg goes to GND
- **RTC on 3.3V, other modules on 5V**: fine on the same I2C bus. Do not move the RTC to
  5V: many of these modules would then try to charge their non-rechargeable CR2032

### 🛡️ Arduino Protection
- Using `INPUT_PULLUP` avoids external resistors
- Verify stable 5V power supply (multimeter)
- Avoid short circuits with multimeter in continuity mode

### 📐 I2C Addresses
- **RTC DS3231**: fixed address 0x68
- **LCD I2C**: usually 0x27 (check with I2C scanner if problem)
- **INA226**: 0x40

### 🔧 Connection Testing
```cpp
// Simple test code to verify inputs
void setup() {
  Serial.begin(9600);
  pinMode(8, INPUT_PULLUP); // Top limit switch
  pinMode(9, INPUT_PULLUP); // Bottom limit switch
  pinMode(5, INPUT_PULLUP); // Encoder push button (SW)
}

void loop() {
  Serial.print("Button: "); Serial.print(digitalRead(5));
  Serial.print(" | Top: "); Serial.print(digitalRead(8));
  Serial.print(" | Bottom: "); Serial.print(digitalRead(9));
  Serial.print(" | Light: "); Serial.println(analogRead(A0));
  delay(500);
}
```

## 📦 Enclosure Integration

### 🏠 Recommended Layout
- **Arduino + breadboard**: central mounting
- **LCD**: front face of enclosure (visible)
- **Encoder**: front face (accessible)
- **LED**: front face (visible)
- **Connectors**: waterproof cable glands for external cables

### 🌧️ Outdoor Protection
- **Limit switch sensors**: IP65 minimum enclosures
- **Light sensor**: sheltered from direct rain
- **Motor**: IP54 protection or waterproof housing

---

*This guide assumes a 12V installation. Adapt values according to your power supply.*
