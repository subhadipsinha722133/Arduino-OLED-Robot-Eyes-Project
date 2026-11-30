# 🤖 Interactive Desktop Companion Robot (Arduino Nano + 1.3" OLED)

An expressive, interactive desktop robot pet built using an **Arduino Nano**, a **1.3" SH1106 OLED Display**, a **TTP223 Capacitive Touch Sensor**, and a **Passive Buzzer**. It mimics lifelike eye movements, blinks naturally, responds to touch gestures, and expresses over 10 dynamic moods with resonant robotic audio chimes! ✨

---

## 🌟 Key Features

* 👀 **Lifelike Idle Eye Tracking:** Smoothly looks around (Left, Right, Up, Down, Center), blinks naturally, and emits soft periodic robotic chirps when idle.
* 🖐️ **Dual-Mode Touch Controls:**
  * **Default Mode:** Idle eye tracking with gentle click feedback.
  * **Long Press (`1.2s` hold):** Unlocks **Expressive Animation Mode** with a rising audio sweep.
  * **Short Tap (when unlocked):** Instantly cycles through 10+ moods with distinct sound effects.
  * **Auto-Mood Roaming:** Automatically switches expressions every `4–6.5 seconds` while dynamically shifting and bouncing the eye positions across the screen.
* 🎭 **10+ Expressive Eye Animations:** Happy, Angry, Curious/Shocked, Sleepy, Love (Hearts), Wink, Dizzy (`X X`), Sci-Fi Visor Scanner, Sad with Tears, and Laser/Rage Mode.
* 🔊 **High-Resonance Sound Effects:** Custom frequency sweeps (`2.4 kHz – 4.8 kHz`) tuned for maximum volume and crisp robotic feedback.
* ⚡ **Memory-Optimized:** Uses procedural geometric primitives (`Adafruit_GFX`) instead of heavy bitmaps, keeping RAM and Flash usage well under 40% on the ATmega328P.

---

## 🛠️ Hardware Components

| Component | Quantity | Description |
| :--- | :---: | :--- |
| **Arduino Nano** | 1 | ATmega328P Microcontroller |
| **1.3" OLED Display** | 1 | 128×64 I2C (`SH1106` Driver, `0x3C`) |
| **TTP223 Touch Sensor** | 1 | Capacitive touch module |
| **Passive Buzzer** | 1 | 5V piezo buzzer for `tone()` melodies |
| **Power Supply** | 1 | 3.7V 18650/LiPo + 5V Boost Module (or 7.4V 2S LiPo via `VIN`) |
| **Jumper Wires** | - | For connections |

---

## 🔌 Wiring & Pinout

| Component | Module Pin | Arduino Nano Pin | Notes |
| :--- | :---: | :---: | :--- |
| **1.3" OLED Display** | `VCC` | `5V` | Power |
| | `GND` | `GND` | Common Ground |
| | `SCL / SCK` | `A5` | Hardware I2C Clock |
| | `SDA` | `A4` | Hardware I2C Data |
| **TTP223 Touch Sensor** | `VCC` | `5V` | Power |
| | `GND` | `GND` | Common Ground |
| | `SIG / OUT` | `D2` | Digital Input |
| **Passive Buzzer** | `Positive (+)` | `D9` | PWM pin for `tone()` |
| | `Negative (-)` | `GND` | Common Ground |

### 🔋 Power Connection Options
* **3.7V Li-ion / LiPo Cell:** Connect via a **TP4056 + 5V Boost Converter** (e.g., MT3608) directly to the Nano's **`5V`** and **`GND`** pins.
* **7.4V (2S LiPo) or 9V Battery:** Connect Positive (`+`) to **`VIN`** and Negative (`-`) to **`GND`**.
* **USB Power Bank:** Plug directly into the Nano's Mini-USB port.

---

## 📚 Required Libraries

Install the following libraries via the **Arduino IDE Library Manager** (`Tools > Manage Libraries...`):
1. **`Adafruit GFX Library`**
2. **`Adafruit SH110X`**

---

## 🚀 Installation & Usage

1. **Wire the Circuit:** Connect the OLED, touch sensor, and passive buzzer according to the pinout table above.
2. **Open the Sketch:** Load the `.ino` source file in Arduino IDE.
3. **Select Board & Port:**
   * **Board:** `Arduino Nano`
   * **Processor:** `ATmega328P` (or `ATmega328P (Old Bootloader)` for clone boards)
4. **Upload:** Click **Upload** (`Ctrl + U`).
5. **Interact:**
   * Watch the eyes roam and blink automatically on boot.
   * **Hold** the touch sensor for **1.2 seconds** to enter Expressive Animation Mode.
   * **Tap** anytime to cycle moods manually, or let it cycle automatically!
   * **Hold** again for **1.2 seconds** to return to normal idle eye tracking.

---

## 👨‍💻 Author

Created by **Subhadip Sinha**  
📺 YouTube: [Zero Error (@ZeroError11)](https://www.youtube.com/@ZeroError11)
