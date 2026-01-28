# IoT Based Solar Tracker System (ESP8266 + ThingSpeak)

A dual-axis solar tracking system that automatically orients a solar panel towards the sun to maximize energy efficiency. This project utilizes the **NodeMCU (ESP8266)** for control and **ThingSpeak** for real-time cloud data logging.

## 🚀 Features
* **Automatic Tracking:** Adjusts servo position based on light intensity difference.
* **Cloud Logging:** Uploads sensor values and servo position to ThingSpeak every 20 seconds.
* **Smart Multiplexing:** innovative use of GPIO pins to read two LDR sensors using the single Analog Pin (A0) on the ESP8266.
* **Jitter Control:** Implements a deadband (`error_margin`) to prevent motor wear from small fluctuations.
* **Offline Support:** Continues tracking operations even if WiFi disconnects.

## 🛠️ Hardware Requirements
* **Microcontroller:** NodeMCU (ESP8266)
* **Actuator:** SG90 Micro Servo Motor
* **Sensors:** 2x LDRs (Light Dependent Resistors)
* **Resistors:** 2x 10kΩ resistors (for voltage divider)
* **Power Supply:** 5V Micro USB or external battery
* **Jumper Wires & Breadboard**

## 🔌 Circuit Connections / Pinout
*The code uses a switching technique to read two LDRs on the single A0 pin.*

| Component | NodeMCU Pin | Description |
| :--- | :--- | :--- |
| **Servo Signal** | **D4** (GPIO2) | PWM control for the motor |
| **LDR 1 Power** | **D1** (GPIO5) | Powers the Left LDR |
| **LDR 2 Power** | **D2** (GPIO4) | Powers the Right LDR |
| **LDR Common** | **A0** (ADC0) | Reads the voltage from both LDRs |

**Circuit Logic:**
Since the ESP8266 only has one Analog Pin (`A0`), we connect both LDRs to `A0`. To read them separately, we power `D1` HIGH (while `D2` is LOW) to read the Left LDR, then power `D2` HIGH (while `D1` is LOW) to read the Right LDR.

## ☁️ ThingSpeak Setup
To visualize the data, create a Channel on [ThingSpeak](https://thingspeak.com/) with the following configuration:

* **Field 1:** Left LDR Value
* **Field 2:** Right LDR Value
* **Field 3:** Servo Position (0-180)

*Note: The code is set to upload data every 20 seconds to stay within the free tier limits.*

## 💻 Installation & Setup

1.  **Install Arduino IDE:** Download and install the latest version.
2.  **Install ESP8266 Board:**
    * Go to *File > Preferences*.
    * Add this URL to "Additional Boards Manager URLs": `http://arduino.esp8266.com/stable/package_esp8266com_index.json`
    * Go to *Tools > Board > Boards Manager*, search for **esp8266**, and install.
3.  **Install Libraries:**
    * Go to *Sketch > Include Library > Manage Libraries*.
    * Search for and install:
        * `ThingSpeak` by MathWorks
        * `Servo` (Built-in)
        * `ESP8266WiFi` (Built-in)

## ⚙️ Configuration
Open the `.ino` file and update the following lines with your credentials:

```cpp
// WiFi Credentials
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

// ThingSpeak Credentials
unsigned long myChannelNumber = 123456;      // Your Channel ID
const char *myWriteAPIKey = "XYZ...";        // Your Write API Key