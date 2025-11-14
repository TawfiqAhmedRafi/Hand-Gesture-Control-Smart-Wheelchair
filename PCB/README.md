# 🧠 Hand Gesture Controlled Smart Wheelchair  
*A Multi-Modal IoT-Enabled Assistive Mobility System*

<p align="center">
  <img src="figure/hand.jpg" width="300"/>
  <img src="figure/chair.jpg" width="300"/>
</p>

---

## 🚀 Overview
The **Hand Gesture Controlled Smart Wheelchair** is an IoT-based assistive mobility solution designed to help physically disabled and elderly individuals move independently and safely.

This system supports **three powerful control modes**:
- 🖐️ **Hand Gesture Control** (ATmega328P + MPU6050 + NRF24L01)  
- 📱 **Blynk IoT App Control** (ESP32 over Wi-Fi)  
- 🎙️ **Voice Command Control** (Web Speech → Blynk)

It also includes **rear obstacle detection**, **auto-stop safety**, and **health monitoring (Heart Rate + SpO₂)**.

---

## ✨ Features

### 🔹 Hand Gesture Control
- MPU6050 detects hand tilt  
- ATmega328P processes gesture data  
- NRF24L01 transmits wireless commands  
- Supports:  
  **Forward • Backward • Left • Right • Stop**  
- Auto-stop if no valid gesture detected

---

### 🔹 Blynk IoT Control
- ESP32 connects to Wi-Fi and Blynk Cloud  
- Real-time dashboard shows:
  - Wheelchair movement controls  
  - Heart Rate (BPM)  
  - SpO₂ (%)  
- Remote control from anywhere  

---

### 🔹 Voice Control
- Browser-based voice recognition  
- Speech → Command → Blynk Virtual Pin  
- Works wirelessly with ESP32  

---

### 🔹 Health Monitoring (MAX30100)
- Measures:
  - ❤️ Heart Rate  
  - 🩸 SpO₂  
- Automatically uploaded to Blynk  
- Continuous health tracking  

---

### 🔹 Obstacle Detection & Safety
- Rear ultrasonic sensor  
- Alerts user within **50 cm**  
- Stops reverse motion automatically at **20 cm**  
- Includes **buzzer + LED alert system**  

---

## 🛠 Hardware Used

| Component | Qty | Purpose |
|----------|-----|---------|
| ESP32 Dev Module | 1 | Main controller & IoT |
| ATmega328P | 1 | Gesture processing |
| MPU6050 | 1 | Hand gesture sensing |
| NRF24L01 | 2 | Wireless communication |
| MAX30100 | 1 | Heart rate & SpO₂ |
| L298N Motor Driver | 1 | Motor control |
| DC Geared Motors | 4 | Wheel movement |
| Wheels | 4 | Movement |
| Ultrasonic Sensor | 1 | Rear obstacle detection |
| Buzzer + LED | 1 | Safety alerts |
| Li-ion Batteries | 5 | Power system |
| Mini360 Buck Converter | 2 | 5V regulation |
| LM2596 Buck Converter | 1 | Motor power control |
| Misc Components | – | Wiring, resistors, switches |

---

## 📡 System Architecture

<p align="center">
  <img src="figure/systemBlockDiagram.png" width="700"/>
</p>

---

## 🧩 How the System Works

### 1️⃣ Gesture Mode (Transmitter → Receiver)
1. User tilts hand wearing the gesture module.  
2. MPU6050 captures orientation.  
3. ATmega328P converts readings to movement commands.  
4. NRF24L01 transmits commands wirelessly.  
5. ESP32 receives and sends signals to L298N motor driver.  

---

### 2️⃣ Blynk IoT Mode
1. ESP32 connects to Wi-Fi and Blynk Cloud.  
2. User presses control buttons on the app.  
3. ESP32 receives commands → moves motors.  
4. MAX30100 sends heart rate & SpO₂ to the app.  

---

### 3️⃣ Voice Control
1. User speaks a command into browser (Forward/Left/Stop/etc).  
2. Web Speech API converts speech → text.  
3. JS sends text command to a Blynk Virtual Pin.  
4. ESP32 executes command through Blynk Cloud.  

---

### 4️⃣ Safety & Monitoring
- Rear ultrasonic sensor measures distance.  
- If ≤ 50 cm → buzzer alarm.  
- If ≤ 20 cm → wheelchair stops.  
- MAX30100 continuously monitors vitals.  

---

## 🖼️ Circuit & PCB Images

### 📟 Transmitter PCB  
<p align="center">
  <img src="figure/transmitterbottom.png" width="500"/>
</p>

### 🚜 Receiver PCB  
<p align="center">
  <img src="figure/receiverbottom.png" width="500"/>
</p>

---

## 🎬 Working Video
[![Watch Video](figure/Thumbnail.png)](figure/workingVideo.mp4)

## 📄 Project Report
[Hand Gesture Controlled Smart Wheelchair Report (PDF)](wheelchair.pdf)




## 🧪 Tools Used
- Proteus 8 Professional (Circuit Simulation)  
- EasyEDA (PCB Design)  
- Arduino IDE (Programming)  

---

## 📚 Applications
- Mobility aid for disabled or elderly persons  
- Hospital and rehabilitation use  
- Assistive IoT technology research  
- Gesture-based control system study  

---

## 👨‍💻 Author
**Tawfiq Ahmed Rafi**  
Department of Electronics & Telecommunication Engineering  
Rajshahi University of Engineering & Technology (RUET)

---

## 📄 License
This project is licensed under the **MIT License**.

