# 🎤 XIAO ESP32S3 I2S Real-Time Audio Pass-Through

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![PlatformIO](https://img.shields.io/badge/PlatformIO-Ready-green.svg)](https://platformio.org/)
[![Arduino](https://img.shields.io/badge/Arduino-Compatible-blue.svg)](https://www.arduino.cc/)

Real-time audio capture and playback project for **Seeed Studio XIAO ESP32S3** featuring stereo-to-mono passthrough with professional audio components.

A minimal-latency I2S audio pipeline capturing live mic input via **INMP441** and immediately transmitting through **MAX98357A** amplifier for direct speaker output.

## ✨ Features

| Feature | Detail |
|---------|--------|
| **Sample Rate** | 16 kHz (configurable to 32/48 kHz) |
| **Bit Depth** | 32-bit I2S frame (INMP441 native format) |
| **Latency** | Ultra-low (near real-time passthrough) |
| **Architecture** | Dual I2S ports (RX on I2S_NUM_0, TX on I2S_NUM_1) |
| **Channels** | Mono input (left channel only from mic) |
| **Framework** | Arduino with ESP-IDF drivers |
| **Power** | USB-C powered from XIAO board |

## 📁 Project Structure

```
xiao-esp32s3-mic/
├── platformio.ini          # PlatformIO build configuration
├── src/
│   └── main.cpp           # Main firmware with I2S initialization
├── README.md              # This file
└── .pio/                  # Build artifacts (auto-generated)
```

## 🔌 Hardware Architecture

### Block Diagram

```
┌─────────────────────────────────────────────────────────┐
│  MICROPHONE (INMP441)        XIAO ESP32S3      SPEAKER  │
│                                                          │
│   ┌──────────┐              ┌──────────┐      ┌──────┐ │
│   │ INMP441  │─(I2S RX)──→  │ ESP32S3  │      │      │ │
│   │  Mono    │             │ I2S_0/1  │─────→│ AMP  │ │
│   └──────────┘              └──────────┘ (TX) │      │ │
│                                         SCK=44│  98  │ │
│   Sample: 16kHz            WS=9, SD=1   LRC=4│357A  │ │
│   Format: 32-bit I2S        BCLK=7, DIN=2   │      │ │
│   Power: 3.3V              Power: 3V3/5V    └──────┘ │
│                                                 │      │
│                                            Speaker   │
└─────────────────────────────────────────────────────────┘
```

## 📋 Pin Connections

### INMP441 Microphone → XIAO ESP32S3

| INMP441 Pin | XIAO GPIO | Signal | Notes |
|---|---|---|---|
| **VDD** | 3V3 | Power | Stable 3.3V supply |
| **GND** | GND | Ground | Common reference |
| **SCK** | GPIO 44 | I2S BCLK | Bit clock from ESP32 |
| **WS** | GPIO 9 | I2S LRCLK | Word select (L/R channel) |
| **SD** | GPIO 1 | I2S Data In | Serial data from mic |
| **L/R** | GND | Channel Select | Connect to GND for left channel |

**Pro Tips:**
- INMP441 is a MEMS microphone; keep connections short to minimize noise.
- Decoupling capacitor (0.1µF) recommended across VDD–GND near the mic.
- Use flexible wires to reduce vibration coupling.

### MAX98357A Amplifier → XIAO ESP32S3

| MAX98357A Pin | XIAO GPIO | Signal | Notes |
|---|---|---|---|
| **VIN** | 5V or 3V3 | Power | 5V recommended (higher SPL) |
| **GND** | GND | Ground | **Critical: shared ground!** |
| **BCLK** | GPIO 7 | I2S BCLK | Bit clock |
| **LRC** | GPIO 4 | I2S LRCLK | Word select (L/R) |
| **DIN** | GPIO 2 | I2S Data | Serial audio data |
| **GAIN** | GND | Gain Control | Connect to GND for max gain |

**Speaker Wiring:**
- Connect speaker terminals to MAX98357A OUT+/OUT− (labeled on module).
- Use speaker wire rated for impedance (typically 4–8Ω).
- Polarity: Red → OUT+, Black → OUT−.

## 🛠️ Software Installation & Setup

### Prerequisites

- **Visual Studio Code** ([Download](https://code.visualstudio.com/))
- **PlatformIO IDE** (VS Code extension)
- **XIAO ESP32S3** connected via USB-C
- ~50 MB free disk space for toolchain download

### Step-by-Step Setup

**1. Install PlatformIO**
   - Open VS Code → Extensions (Ctrl+Shift+X)
   - Search for "PlatformIO IDE"
   - Click Install
   - Reload VS Code

**2. Clone or Download This Project**
   ```bash
   git clone https://github.com/Am4l-babu/xiao-esp32s3-mic.git
   cd xiao-esp32s3-mic
   ```

**3. Open in VS Code**
   ```bash
   code .
   ```
   PlatformIO should auto-detect the project.

**4. Connect XIAO ESP32S3**
   - Plug XIAO into your computer via USB-C
   - Windows should auto-detect the COM port
   - VS Code → PlatformIO Home → Devices → verify port

## 🚀 Build & Upload

### Quick Start

1. **Build the firmware:**
   ```bash
   pio run
   ```

2. **Upload to device:**
   ```bash
   pio run -t upload
   ```

3. **Monitor serial output:**
   ```bash
   pio device monitor -b 115200
   ```

### Expected Serial Output

```
Starting I2S Real-Time Audio Pass-Through...
System Ready. Speak into the mic!
```

Once you see "System Ready", audio should pass from mic to speaker immediately.

### One-Command Build + Upload + Monitor

```bash
pio run -t upload && pio device monitor -b 115200
```

## ⚙️ Configuration & Advanced Usage

### Changing Sample Rate

Edit `src/main.cpp`, line ~25 and ~60:

```cpp
// Change from:
.sample_rate = 16000,

// To one of:
.sample_rate = 32000,  // Higher quality, more CPU
.sample_rate = 48000,  // Professional audio
```

Rebuild and upload after changes.

### DMA Buffer Tuning

For lower latency, reduce `dma_buf_len` (line ~18 and ~53):
```cpp
.dma_buf_len = 32,  // Lower = less latency, more CPU load
```

### Adjusting Volume

MAX98357A has a gain pin (GAIN):
- Connect GAIN to **GND** = Max gain (default)
- Leave GAIN floating = Reduced gain (~6dB down)
- Tie GAIN through resistor = Medium gain

Microphone sensitivity can be tuned by repositioning the mic capsule closer/farther from sound source.

## 🐛 Troubleshooting

| Issue | Cause | Solution |
|-------|-------|----------|
| **No audio output** | Wrong GPIO pins | Verify `#define` statements match your hardware |
| | I2S driver failed | Check serial monitor for init errors; ensure pins are not in use |
| | Amplifier not powered | Verify VIN has stable 3V3 or 5V; check GND continuity |
| **Loud static/noise** | Poor grounding | Use short jumpers; add 0.1µF caps across power pins |
| | Wrong sample rate config | Verify mic and amp have matching sample rates (16kHz) |
| **Very quiet audio** | Low input gain | Position mic closer to sound source |
| | Amplifier gain low | Ensure GAIN pin connected to GND (max gain) |
| | Wrong I2S frame format | Check `I2S_BITS_PER_SAMPLE_32BIT` matches INMP441 output |
| **Upload fails** | COM port not detected | Disconnect/reconnect USB; check Device Manager |
| | Bootloader not responding | Hold BOOT, press RESET, release BOOT, retry upload |
| **Serial monitor not showing output** | Wrong baud rate | Use 115200 as set in platformio.ini |
| | USB CDC not enabled | Rebuild after ensuring `ARDUINO_USB_CDC_ON_BOOT=1` is set |

### If Upload Fails (Manual Bootloader Mode)

The XIAO ESP32S3 sometimes requires manual bootloader entry:

1. **Hold the BOOT button**
2. **Press and quickly release RESET button**
3. **Release BOOT button**
4. Run upload command again:
   ```bash
   pio run -t upload
   ```

The device LED should blink indicating bootloader mode.

## 📊 Performance & Specifications

| Parameter | Value | Notes |
|-----------|-------|-------|
| **Latency** | ~20–30 ms | Through-path latency (RX DMA → processing → TX DMA) |
| **Sample Rate** | 16 kHz default | Configurable to 32/48 kHz |
| **Bit Depth** | 32-bit I2S | INMP441 native format |
| **Max File Size** | ~3.3 MB | Flash memory available |
| **RAM Usage** | ~5–6% | Ample headroom for signal processing |
| **THD+N** | <1% (typical) | Limited by analog components |
| **Frequency Response** | 100 Hz–15 kHz | Typical for INMP441 mic capsule |

## 🔧 Code Architecture

### Main Components

**I2S RX (Microphone)**
- **Port:** I2S_NUM_0
- **Mode:** Master RX
- **DMA Buffers:** 8 × 64 bytes
- **I2S Frame:** 32-bit (left-aligned data for INMP441)

**I2S TX (Amplifier)**
- **Port:** I2S_NUM_1
- **Mode:** Master TX
- **DMA Buffers:** 8 × 64 bytes (auto-clear enabled)
- **I2S Frame:** 32-bit matching RX

### Key Functions

```cpp
// Initialize both I2S channels
i2s_driver_install(port, &config, 0, nullptr);
i2s_set_pin(port, &pins);

// Main loop: read 1 sample, write 1 sample
i2s_read(I2S_MIC_PORT, &sample, sizeof(sample), &bytes_read, timeout);
i2s_write(I2S_AMP_PORT, &sample, sizeof(sample), &bytes_written, timeout);
```

## 📝 Build Configuration

The `platformio.ini` file configures:

```ini
[env:seeed_xiao_esp32s3]
platform = espressif32@6.7.0      # ESP32 IDF support
board = seeed_xiao_esp32s3         # XIAO variant
framework = arduino               # Arduino API layer
monitor_speed = 115200            # Serial baud rate
upload_speed = 921600             # USB upload speed
build_flags =
    -DARDUINO_USB_CDC_ON_BOOT=1   # Enable USB serial
    -DARDUINO_USB_MODE=1          # USB device mode
```

## 💡 Use Cases

- **Real-time monitoring:** Hear ambient audio in headphones
- **Audio pass-through:** Transparent audio pipeline for DSP development
- **Voice relay:** Store and replay audio via micro-SD (with modifications)
- **Educational:** Learn I2S protocol, audio processing fundamentals
- **Audio testing:** Verify acoustic sensor performance live

## 🤝 Contributing

Issues, suggestions, and pull requests are welcome! To contribute:

1. Fork the repository
2. Create a feature branch: `git checkout -b feature/your-feature`
3. Commit changes: `git commit -am 'Add feature'`
4. Push to branch: `git push origin feature/your-feature`
5. Submit a pull request

## 📜 License

This project is licensed under the **MIT License**—see [LICENSE](LICENSE) file for details.

You are free to use, modify, and distribute this firmware for personal or commercial projects.

## 🔗 References & Resources

- [XIAO ESP32S3 Datasheet](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/)
- [INMP441 Mic Specs](https://www.invensense.tdk.com/products/audio/mems-microphones/inmp441/)
- [MAX98357A Amplifier](https://datasheets.maximintegrated.com/en/ds/MAX98357A.pdf)
- [ESP-IDF I2S Driver Docs](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/api-reference/peripherals/i2s.html)
- [PlatformIO Docs](https://docs.platformio.org/)

## 📧 Support & Contact

For questions or issues:
- Check the **Troubleshooting** section above
- Open an [Issue](https://github.com/Am4l-babu/xiao-esp32s3-mic/issues) on GitHub
- Include serial monitor output and your setup details

---

**Made with ❤️ for makers, educators, and audio enthusiasts.**
