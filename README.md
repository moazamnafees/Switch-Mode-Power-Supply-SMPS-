# Switch-Mode-Power-Supply-SMPS
# SMPS – Buck & Boost Converter Control (PWM + Feedback)

This repository contains firmware and documentation for controlling and testing a **Switch Mode Power Supply (SMPS)** using **Buck and Boost converter topologies**.

It includes:
- High-frequency PWM generation (Arduino/ESP32)
- Output voltage measurement via ADC
- Closed-loop feedback control
- PCB design + circuit simulation overview
- Oscilloscope waveforms and hardware testing methods

---

## ⚡ Project Overview

This project demonstrates the design, simulation, PCB layout, and testing of a high-frequency **DC–DC SMPS (Buck/Boost Converter)**.

### ✔ Functional Goals:
- Regulate a DC output voltage using MOSFET switching  
- Use PWM control from a microcontroller  
- Monitor output voltage in real-time  
- Implement closed-loop correction using ADC feedback  
- Validate switching waveform quality using an oscilloscope  

---

## 🧩 Hardware Used

| Component | Purpose |
|----------|----------|
| **MOSFET (IRLZ44N / IRF540)** | Main switching element |
| **Schottky Diode (SS34)** | Fast rectifier |
| **Inductor (47µH / 100µH)** | Energy storage |
| **Capacitors (220µF / 470µF)** | Output filtering |
| **ESP32 / Arduino** | PWM controller + ADC feedback |
| **Gate driver (IR2110 / TC4420)** | MOSFET driving |
| **Voltage divider** | ADC scaling |
| **Oscilloscope** | Switching waveform analysis |

> ⚠ For real SMPS control, analog compensation (error amplifier) is recommended.  
This firmware is for **testing + educational use**.

---

## 🖥 Firmware Overview

The included `.ino` file demonstrates:

### 🔹 PWM Generation
- 31 kHz (Arduino UNO)
- 80 kHz (ESP32 via LEDC)

### 🔹 Output Feedback
Using ADC + voltage divider:
