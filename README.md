# Arduino Nano 19-LED Heart ❤️

A compact, rechargeable **19-LED heart-shaped array** built on a perfboard and controlled directly by an **Arduino Nano**—no external shift register ICs required! Includes a push-button switch to cycle through multiple lighting modes and a long-press power-off feature.

---

### 🔧 Components Used
* **Microcontroller:** Arduino Nano
* **LEDs:** 19× Red LEDs
* **Resistors:** 220Ω current-limiting resistors
* **Input:** 1× Tactile push button (mode change)
* **Power Supply:**
  * 3.7V Li-ion / LiPo rechargeable battery
  * USB Type-C **TP4056** charging module
  * 5V buck-boost converter module
* **Prototyping:** Perfboard + connecting wires

---

### 📌 Pin Configuration
Instead of using 74HC595 shift registers, each LED is wired directly to a dedicated microcontroller pin for a simpler, more compact perfboard layout:

| Component | Arduino Nano Pin |
| :--- | :--- |
| **LEDs (Heart Array)** | `D2` – `D13`, `A1` – `A4`, `A6` *(direct pin-to-LED via 220Ω resistors)* |
| **Mode-Change Switch** | `A5` |
| **Power** | 5V regulated output from boost converter (`5V` / `GND`) |

*(Note: Verify your exact LED-to-pin mapping in the `.ino` code file if you tweak the layout.)*

---

### ✨ Features
* **Direct Pin Control:** Clean, compact wiring without extra shift register ICs.
* **Multiple Lighting Modes:** Press the mode button to switch between different heart animations.
* **Long-Press Off:** Hold the button for ~10 seconds to turn the display off.
* **Portable & Rechargeable:** Built-in USB Type-C charging via the TP4056 module.

---

### 🚀 How to Use
1. Wire the 19 LEDs in a heart shape on a perfboard using 220Ω resistors in series.
2. Connect the LED anodes to the Arduino Nano pins and cathodes to common `GND`.
3. Connect the mode-change push button to pin `A5` and `GND`.
4. Upload the `.ino` sketch using the **Arduino IDE**.
5. Power the Nano from the 5V boost converter connected to the TP4056 + 3.7V battery.

---

### 👤 Author
**Kailash Yadav** — First-Year B.Tech ECE Student at NSEC, Kolkata  
[GitHub Profile](https://github.com/kailashyadav-coder)
