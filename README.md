# ESP32 BLE Remote Macro Controller 📡⌨️

An ESP32-based device that receives Infrared (IR) signals from standard remote controls and translates them into Bluetooth Low Energy (BLE) keyboard keystrokes and macros. It turns any ordinary IR remote into a wireless multimedia, navigation, and custom shortcut controller for your PC, Mac, phone, or tablet.

---

## 🚀 Features

- **BLE Keyboard Emulation**: Acts as a standard Bluetooth HID Keyboard named **"Multimedia Macro"**. No driver or receiver installation is required on the host device.
- **IR Receiver Integration**: Decodes IR signals in real-time (default pin GPIO 15).
- **Multi-Mode Control**: Features 3 operating modes to multiplex the remote's buttons:
  - 🔊 **Volume Mode**: Control volume up/down, mute, play/pause, and skip tracks.
  - 🧭 **Navigation Mode**: Control arrow keys (Up, Down, Left, Right) and Enter.
  - 🖱️ **Cursor/Application Mode**: Custom key mappings (Ctrl shortcuts) to trigger automation scripts or application controls.
- **System Automation Macros**: Includes a pre-configured Windows shutdown/sleep macro (`Win + X`, then `U`, then `S`).
- **Battery Status Reporting**: Reports a 100% battery level over BLE to prevent low-battery warnings on the host OS.

---

## 🛠️ Hardware Requirements

1. **ESP32 Development Board** (e.g., ESP32-WROOM-32, NodeMCU ESP32)
2. **IR Receiver Module** (e.g., TSOP1738, TSOP38238, or equivalent 38kHz IR receiver)
3. **IR Remote Control** (e.g., Apple Remote, TV Remote, or generic project remote)
4. **Connecting Wires & Breadboard**

### Wiring Diagram

| IR Receiver Pin | ESP32 GPIO Pin | Description |
| :--- | :--- | :--- |
| **OUT / DATA** | **GPIO 15** | Signal input to ESP32 |
| **GND** | **GND** | Ground |
| **VCC** | **3.3V** | Power |

---

## 💻 Software Dependencies

Before uploading the code, ensure the following libraries are installed in your Arduino IDE:

1. **[ESP32-BLE-Keyboard](https://github.com/T-vK/ESP32-BLE-Keyboard)**: Enables BLE keyboard emulation.
   * *Note: Requires ESP32 board package installed in the Arduino IDE.*
2. **[IRremoteESP8266](https://github.com/crankyoldgit/IRremoteESP8266)**: Decodes IR remote control signals.

---

## ⚙️ Configuration & Key Map

The project cycles through three modes using the Mode Switch IR command (`0x1A4D02F`). Here is the mapping of IR codes to keyboard functions:

| IR Code (Hex) | Volume Mode (`volume`) | Navigation Mode (`navigation`) | Cursor Mode (`cursor`) | Global Function |
| :--- | :--- | :--- | :--- | :--- |
| `0x1A421DE` | - | - | - | **Sleep Macro** (`Win+X` -> `U` -> `S`) |
| `0x1A431CE` | - | - | - | **Mute Media** (`KEY_MEDIA_MUTE`) |
| `0x1A419E6` | **Next Track** | **Right Arrow** | `Ctrl + 9` | - |
| `0x1A49966` | **Prev Track** | **Left Arrow** | `Ctrl + 7` | - |
| `0x1A401FE` | **Volume Up** | **Up Arrow** | `Ctrl + 8` | - |
| `0x1A4817E` | **Volume Down** | **Down Arrow** | `Ctrl + 0` | - |
| `0x1A450AF` | **Play/Pause** | **Enter** (`KEY_RETURN`) | `Win + O` | - |
| `0x1A451AE` | - | - | - | **Alt + Tab** (Task Switcher) |
| `0x1A4D02F` | - | - | - | **Mode Switch** (Volume 🔄 Navigation 🔄 Cursor) |

### Global Shortcut Buttons
- `0x1A400FF`: `Ctrl + 1`
- `0x1A4807F`: `Ctrl + 2`
- `0x1A440BF`: `Ctrl + 3`
- `0x1A4C03F`: `Ctrl + 4`
- `0x1A420DF`: `Ctrl + 5`
- `0x1A4A05F`: `Ctrl + 6`

---

## 🚀 Setup & Installation

1. Install the Arduino IDE.
2. Go to **Tools > Board > Boards Manager...**, search for `esp32`, and install the ESP32 platform.
3. Go to **Sketch > Include Library > Manage Libraries...**, search for and install:
   - `IRremoteESP8266`
   - Install `ESP32-BLE-Keyboard` from its github release `.zip` if not found in the Library Manager.
4. Open the `Remote_Macro_1.0.ino` sketch.
5. Connect your ESP32 board to your computer.
6. Select your ESP32 board and COM port in **Tools**.
7. Click **Upload**.

## 📱 How to Connect

1. Once uploaded, open the Serial Monitor at `115200` baud.
2. Enable Bluetooth on your computer, tablet, or phone.
3. Search for new Bluetooth devices. You should see a keyboard named **"Multimedia Macro"**.
4. Pair with the device.
5. Use your remote to control your device! You can observe incoming codes in the Serial Monitor.

---

## 📄 License

This project is open-source. Feel free to modify the IR codes in the `.ino` file to match your specific remote control.
