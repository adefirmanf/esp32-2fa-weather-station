# ESP32 TOTP Authenticator with Weather Display

[![PlatformIO](https://img.shields.io/badge/PlatformIO-orange.svg?logo=platformio)](https://platformio.org)
[![ESP32-S3](https://img.shields.io/badge/ESP32-S3-blue.svg)](https://www.espressif.com/en/products/socs/esp32-s3)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

A professional-grade, secure TOTP (Time-based One-Time Password) authenticator with integrated weather display, built for ESP32-S3 microcontroller with e-paper display technology.

## 🚀 Features

- **🔐 Multi-Account 2FA/TOTP**: Support for up to 4 TOTP accounts with 30-second code rotation
- **🌤️ Real-time Weather Display**: OpenWeatherMap API integration with detailed forecasts
- **📱 Dual-Screen Interface**: Button navigation between 2FA and weather information
- **🎛️ Rotary Navigation**: Smooth account selection with encoder feedback
- **⚡ Low Power Design**: E-paper display for extended battery life
- **🔒 Secure Configuration**: Environment-based credential management
- **📊 Visual Feedback**: LED indicators for code expiration warnings
- **🌐 Time Synchronization**: NTP-based accurate timekeeping

## 📋 Hardware Requirements

### Main Board
- **ESP32-S3**: 4D Systems ESP32S3 Gen4 R8N16
  - **Flash**: 8MB
  - **PSRAM**: 16MB
  - **CPU**: Dual-core Xtensa LX7 @ 240MHz
  - **WiFi**: 802.11 b/g/n
  - **USB**: Native USB 1.1 OTG

### Display Module
- **E-Paper Display**: GxEPD2_213_BN compatible
  - **Resolution**: 122×250 pixels
  - **Controller**: SSD1680
  - **Colors**: Black/White (2-color)
  - **Interface**: 4-wire SPI

### Input Components
- **Rotary Encoder**: Standard mechanical encoder with switch
- **Push Button**: Tactile momentary switch
- **LED Indicator**: Standard 3mm/5mm LED

## 🔌 Pin Configuration

### ESP32-S3 Pin Assignments

| Component | Function | GPIO Pin | Notes |
|-----------|----------|----------|-------|
| **E-Paper Display** | | | |
| | Chip Select (CS) | **GPIO 10** | SPI device selection |
| | Data/Command (DC) | **GPIO 16** | Command/data mode |
| | Reset (RST) | **GPIO 17** | Hardware reset |
| | Busy | **GPIO 4** | Display busy indicator |
| **Rotary Encoder** | | | |
| | Clock (CLK/A) | **GPIO 18** | Encoder phase A |
| | Data (DT/B) | **GPIO 15** | Encoder phase B |
| | Switch (SW) | **GPIO 13** | Push button (with internal pullup) |
| **User Interface** | | | |
| | Menu Button | **GPIO 6** | Mode switching (with internal pullup) |
| | Status LED | **GPIO 8** | TOTP expiration warning |
| **Display SPI** | | | |
| | MOSI/SDA | **GPIO 11** | SPI data line |
| | SCLK/SCL | **GPIO 12** | SPI clock line |

### Wiring Diagram

```
ESP32-S3 Gen4 R8N16        E-Paper Display (213 BN)
┌─────────────────┐        ┌─────────────────┐
│              10 ├────────┤ CS              │
│              16 ├────────┤ DC              │
│              17 ├────────┤ RST             │
│               4 ├────────┤ BUSY            │
│              11 ├────────┤ SDA/DIN         │
│              12 ├────────┤ CLK             │
│             GND ├────────┤ GND             │
│             3V3 ├────────┤ VCC             │
└─────────────────┘        └─────────────────┘

ESP32-S3                   Rotary Encoder
┌─────────────────┐        ┌─────────────────┐
│              18 ├────────┤ CLK (A)         │
│              15 ├────────┤ DT (B)          │
│              13 ├────────┤ SW              │
│             GND ├────────┤ GND             │
│             3V3 ├────────┤ VCC (if needed) │
└─────────────────┘        └─────────────────┘

ESP32-S3                   Components
┌─────────────────┐        
│               6 ├────────┤ Menu Button ├──┤ GND
│               8 ├──[220Ω]─┤ LED ├──────────┤ GND
└─────────────────┘        
```

## 🛠️ Development Environment Setup

### Prerequisites
- **PlatformIO Core**: Latest version
- **VS Code** (recommended) with PlatformIO extension
- **Git**: For version control
- **USB Cable**: Type-C for ESP32-S3

### 1. Clone Repository
```bash
git clone <repository-url>
cd authenticator-board
```

### 2. Environment Configuration
Create your secure configuration file:
```bash
cp .env.example .env
```

### 3. Configure Credentials
Edit `.env` with your actual values:

```properties
# WiFi Network Configuration
WIFI_SSID="YourNetworkName"
WIFI_PASSWORD="YourWiFiPassword"

# OpenWeatherMap API (https://openweathermap.org/api)
OPENWEATHER_API_KEY="your_api_key_here"
WEATHER_LAT="your_latitude"      # e.g., "-6.263312"
WEATHER_LON="your_longitude"     # e.g., "106.466782"

# NTP Time Synchronization
NTP_SERVER="pool.ntp.org"        # or regional: "asia.pool.ntp.org"
NTP_TIMEZONE="WIB-7"             # Format: "TZ-offset"

# TOTP Accounts (Base32 encoded seeds)
ACCOUNT_1_NAME="GitHub"
ACCOUNT_1_SEED="JBSWY3DPEHPK3PXP"  # Replace with actual seed

ACCOUNT_2_NAME="AWS"
ACCOUNT_2_SEED="JBSWY3DPEHPK3PXP"

ACCOUNT_3_NAME="Slack"
ACCOUNT_3_SEED="JBSWY3DPEHPK3PXP"

ACCOUNT_4_NAME="Gmail"
ACCOUNT_4_SEED="JBSWY3DPEHPK3PXP"
```

### 4. Build and Flash
```bash
# Build project
platformio run -e 4d_systems_esp32s3_gen4_r8n16

# Upload to device
platformio run -t upload -e 4d_systems_esp32s3_gen4_r8n16

# Monitor serial output
platformio device monitor -b 115200
```

## 📚 Library Dependencies

The project uses the following libraries (automatically managed by PlatformIO):

```ini
lib_deps = 
  zinggjm/GxEPD2@^1.6.4                    # E-paper display driver
  lucadentella/TOTP library@^1.1.0          # TOTP implementation
  olikraus/U8g2@^2.36.12                   # Advanced font rendering
  olikraus/U8g2_for_Adafruit_GFX@^1.8.0    # U8g2 GFX adapter
  bblanchon/ArduinoJson@^7.2.0             # JSON parsing for weather API
```

## 🎮 User Interface

### Navigation
- **Menu Button (GPIO 6)**: Toggle between 2FA and Weather screens
- **Rotary Encoder**: 
  - **Rotate**: Navigate between TOTP accounts (2FA mode only)
  - **Press**: Currently unused (available for expansion)

### Display Screens

#### 1. 2FA/TOTP Screen
- **Account Name**: Currently selected service
- **6-Digit Code**: Current TOTP code (updates every 30 seconds)
- **Previous Code**: Last valid code for reference
- **Account List**: Right sidebar showing all accounts with selection indicator
- **Navigation Bar**: Bottom bar indicating active screen

#### 2. Weather Information Screen
- **Current Weather**: Temperature, condition, and icon
- **Forecast**: Next weather change and tomorrow's forecast
- **Location**: Configured location name
- **Last Update**: Timestamp of last weather refresh
- **Navigation Bar**: Bottom bar indicating active screen

### Visual Feedback
- **Status LED (GPIO 8)**: 
  - **Solid Off**: Normal operation (>5 seconds remaining)
  - **Fast Blink**: TOTP code expires in ≤5 seconds
- **E-Paper Display**: 
  - **Full Refresh**: On menu changes and major updates
  - **Partial Refresh**: For TOTP code updates (when supported)

## 🔧 Configuration Details

### Weather Icons Mapping
The system uses U8g2 weather icon font with the following mappings:

| Weather Type | Icon Code | Description |
|-------------|-----------|-------------|
| Sunny | `\x45` | Clear sky |
| Cloud | `\x40` | Cloudy conditions |
| Rain | `\x43` | Rain/precipitation |
| Thunder | `\x43` | Thunderstorm |
| Snow | `\x44` | Snow conditions |
| Drizzle | `\x43` | Light rain |
| Mist | `\x41` | Fog/mist conditions |

### TOTP Configuration
- **Algorithm**: HMAC-SHA1 (RFC 6238 standard)
- **Time Step**: 30 seconds
- **Code Length**: 6 digits
- **Time Window**: ±1 step tolerance for clock drift
- **Base32 Encoding**: Standard RFC 4648

### Network Configuration
- **WiFi**: 2.4GHz 802.11 b/g/n
- **NTP Sync**: Automatic time synchronization
- **Weather Updates**: Configurable interval (default: 60 seconds)
- **Timeout**: 20 seconds for WiFi connection

## 🔒 Security Features

### Data Protection
- **Environment Variables**: All sensitive data in `.env` file
- **Git Ignored**: `.env` automatically excluded from version control
- **No Hardcoded Secrets**: Zero sensitive data in source code
- **Memory Protection**: Credentials not stored in flash

### TOTP Security
- **RFC 6238 Compliant**: Industry-standard implementation
- **Secure Random**: Hardware RNG for entropy
- **Base32 Validation**: Input validation for seeds
- **Time Sync**: NTP ensures accurate time base

## 🔍 Troubleshooting

### Common Issues

#### Build Errors
```bash
# Missing environment variables
error: 'WIFI_SSID' was not declared in this scope
```
**Solution**: Ensure `.env` file exists with all required variables

#### WiFi Connection
```
❌ Failed to connect to WiFi
```
**Solutions**:
- Verify SSID and password in `.env`
- Check 2.4GHz network compatibility
- Ensure network is not hidden
- Check signal strength

#### Weather API Issues
```
HTTP Error: 401
```
**Solutions**:
- Verify OpenWeatherMap API key validity
- Check API key permissions (OneCall 3.0)
- Verify latitude/longitude format

#### TOTP Codes Invalid
```
Not having a stable time yet.. TOTP is not going to work.
```
**Solutions**:
- Check WiFi connectivity
- Verify NTP server accessibility
- Wait for time synchronization (30-60 seconds)
- Check timezone configuration

#### Display Issues
```
Display not updating
```
**Solutions**:
- Check SPI connections
- Verify power supply (3.3V stable)
- Reset device with button
- Check BUSY pin connection

### Debug Mode
Enable verbose logging by monitoring serial output:
```bash
platformio device monitor -b 115200
```

## 📁 Project Structure

```
authenticator-board/
├── 📁 src/
│   └── 📄 main.cpp              # Main application logic
├── 📁 include/
│   ├── 📄 display.h            # E-paper display configuration  
│   ├── 📄 rts.h                # WiFi and NTP management
│   └── 📄 totp.h               # TOTP library interface
├── 📁 lib/
│   ├── 📁 weather/
│   │   └── 📄 weather.h        # OpenWeatherMap API client
│   └── 📁 base32/              # Base32 encoding/decoding
│       ├── 📄 Base32-Decode.cpp
│       └── 📄 Base32-Decode.h
├── 📁 test/                     # Unit tests
├── 📄 platformio.ini           # Build configuration
├── 📄 .env.example             # Environment template
├── 📄 .env                     # Your configuration (ignored)
├── 📄 .gitignore               # Git exclusion rules
└── 📄 README.md                # This documentation
```

## 🚀 Advanced Configuration

### Custom Weather Location Names
Edit the location display in `main.cpp`:
```cpp
u8g2Fonts.print("Your City, Country");
```

### Extended Account Support
To support more than 4 accounts:
1. Update `MAX_ACCOUNTS` in `main.cpp`
2. Add corresponding `ACCOUNT_X_NAME` and `ACCOUNT_X_SEED` variables
3. Update `platformio.ini` build flags

### Weather Update Intervals
Modify update frequency in `main.cpp`:
```cpp
const unsigned long WEATHER_UPDATE_INTERVAL = 300000; // 5 minutes
```

### Display Customization
- **Fonts**: Available U8g2 fonts in includes
- **Layout**: Modify drawing functions in `main.cpp`
- **Icons**: Extend weather icon mappings

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 🤝 Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit changes (`git commit -m 'Add AmazingFeature'`)
4. Push to branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## 📞 Support

For technical support and questions:
- **Issues**: Use GitHub Issues for bug reports
- **Discussions**: Use GitHub Discussions for questions
- **Documentation**: Check this README and inline comments

## 🏗️ Hardware Assembly Tips

### Soldering Guidelines
1. **Use flux**: Essential for clean SPI connections
2. **Short wires**: Keep connections under 10cm for reliability
3. **Power supply**: Ensure stable 3.3V (avoid 5V on ESP32-S3)
4. **Ground plane**: Connect all ground pins properly

### Enclosure Recommendations
- **Material**: 3D printed PLA or ABS
- **Mounting**: M3 screws for secure assembly
- **Access**: Cutouts for USB-C and display
- **Ventilation**: Small holes for heat dissipation

### Testing Checklist
- [ ] Power LED indicates proper supply
- [ ] Serial output shows boot messages
- [ ] WiFi connects successfully  
- [ ] Display shows content clearly
- [ ] Rotary encoder responds smoothly
- [ ] Button press changes screens
- [ ] TOTP codes generate correctly
- [ ] Weather data loads properly