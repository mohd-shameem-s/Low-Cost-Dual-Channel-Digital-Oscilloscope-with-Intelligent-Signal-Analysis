# 🔬 Low-Cost Dual Channel Digital Oscilloscope with Intelligent Signal Analysis

A Wi-Fi enabled, browser-based dual-channel digital oscilloscope built using the **ESP32** microcontroller. It captures real-time analog signals on two channels, computes signal metrics (frequency, RMS, peak voltage), and displays waveforms on a live web UI — all accessible from any device on the same Wi-Fi network.

---

## 📌 Features

- ✅ Dual-channel real-time signal capture (CH1 & CH2)
- ✅ Wi-Fi hosted web interface (no app required)
- ✅ Live waveform rendering on HTML5 Canvas
- ✅ Intelligent signal analysis: Frequency, RMS Voltage, Peak Voltage
- ✅ 8-sample noise averaging for stable readings
- ✅ 16x2 I2C LCD for on-device metric display
- ✅ Button-controlled display mode cycling (CH1 / CH2 / DUAL)
- ✅ Waveform screenshot save (PNG)
- ✅ Play / Pause controls on web UI
- ✅ Low-cost hardware (~₹500–₹800 / ~$10–$15)

---

## 🖼️ Project Overview

### 📊 Block Diagram

![Block Diagram](Images-Oscilloscope/BlockDiagram.png)

---

### 🔌 Circuit Diagram

**Oscilloscope Circuit**

(Use with Signal Conditioning Circuit)

![Oscilloscope Circuit](Images-Oscilloscope/OscilloscopeCircuit.png)

**Signal Generator Circuit (Note : For sample input)**

![Signal Generator Circuit](Images-Oscilloscope/SignalGeneratorCircuit.png)

---

### 🔄 Workflow / Flowchart

![Flowchart](Images-Oscilloscope/Flowchart.png)

---

### 🛠️ Project Setup 

Project setup with Signal Input from NE555 IC and Sound Sensor Module (for Sample Input Signal) and Screenshot from WebUI

![Project Setup](Images-Oscilloscope/ProjectSetup.png)

---

## 🧰 Hardware Requirements

| Component | Quantity |
|---|---|
| ESP32 Development Board | 1 |
| 16x2 I2C LCD Display (0x27) | 1 |
| Push Button | 1 |
| 10kΩ Resistors (pull-down) | 2 |
| Signal Input wires / probes | 2 |
| Breadboard + Jumper Wires | As needed |
| 5V USB Power Supply | 1 |

---

## 📌 Pin Configuration

| ESP32 Pin | Function |
|---|---|
| GPIO 34 | Channel 1 Analog Input (CH1) |
| GPIO 35 | Channel 2 Analog Input (CH2) |
| GPIO 4 | Push Button (Display Mode) |
| GPIO 21 | I2C SDA (LCD) |
| GPIO 22 | I2C SCL (LCD) |

> ⚠️ GPIO 34 and 35 are **input-only** ADC pins on ESP32 — do not apply more than **3.3V** to these pins.

---

## 💻 Software Requirements

- [Arduino IDE](https://www.arduino.cc/en/software) (v1.8+ or v2.x)
- ESP32 Board Package installed via Board Manager
- Libraries:
  - `WiFi.h` (built-in with ESP32)
  - `WebServer.h` (built-in with ESP32)
  - `Wire.h` (built-in)
  - [`LiquidCrystal_I2C`](https://github.com/johnrickman/LiquidCrystal_I2C) — install via Library Manager

---

## 🚀 Getting Started

### 1. Clone the Repository

```bash
git clone https://github.com/mohd-shameem-s/Low-Cost-Dual-Channel-Digital-Oscilloscope-with-Intelligent-Signal-Analysis.git
```

### 2. Configure Wi-Fi Credentials

Open `Oscilloscope.ino` and update these lines:

```cpp
const char* ssid = "SCOPE";
const char* password = "1234567890";
```

> You can set your own hotspot/Wi-Fi name and password, or keep defaults and create a hotspot with these credentials from your phone.

### 3. Upload to ESP32

- Open `Oscilloscope.ino` in Arduino IDE
- Select **Board:** `ESP32 Dev Module`
- Select the correct **COM Port**
- Click **Upload**

### 4. Open the Web Interface

- After uploading, open **Serial Monitor** at `115200` baud
- The ESP32 will print its **IP address** once connected
- Open that IP in any browser on the same network

---

## 🌐 Web Interface

The oscilloscope web UI runs entirely in the browser:

| Control | Function |
|---|---|
| **CH1** button | View Channel 1 waveform (Cyan) |
| **CH2** button | View Channel 2 waveform (Yellow) |
| **DUAL** button | View both channels simultaneously |
| **▶ Play** | Start live waveform streaming |
| **⏸ Pause** | Freeze the waveform |
| **💾 Save** | Download waveform as PNG |

---

## 📈 Signal Analysis

The firmware computes the following metrics every **200ms**:

| Metric | Method |
|---|---|
| **Frequency** | Zero-crossing detection (upward crossings at mid-scale 2000/4095) |
| **RMS Voltage** | √(Σv²/N) across 300-sample buffer |
| **Peak Voltage** | Maximum instantaneous voltage in buffer |

Metrics are shown on:
- **LCD Display** (3 modes via button: CH1, CH2, or DUAL summary)
- **Web UI** (live updating below the canvas)

---

---

## ⚠️ Important Notes

- Input voltage must not exceed **3.3V** on ADC pins (GPIO 34, 35)
- For signals above 3.3V, use a **voltage divider** circuit at the input
- ADC on ESP32 is non-linear near 0V and 3.3V — results are most accurate in the **0.1V – 3.1V** range
- Sample rate is approximately **25 kHz** (40µs delay per sample × 300 samples)

---

## 🛣️ Roadmap / Future Improvements

- [ ] Auto-scaling / trigger level control on web UI
- [ ] FFT frequency spectrum display
- [ ] Time/div and Volt/div controls
- [ ] Data export to CSV
- [ ] MQTT / WebSocket for lower latency streaming
- [ ] Mobile-responsive UI

---

## 🙌 Contributing

Pull requests are welcome! For major changes, please open an issue first to discuss what you would like to change.

---

## 📄 License

This project is open-source under the [MIT License](LICENSE).

---

## 👤 Author

**Mohammed Shameem S ❤️**
- GitHub: [@mohd-shameem-s](https://github.com/mohd-shameem-s)

---

> ⭐ If you found this project useful, please consider giving it a star!
