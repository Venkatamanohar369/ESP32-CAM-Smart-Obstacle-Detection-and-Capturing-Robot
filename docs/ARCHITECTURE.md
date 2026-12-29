# System & Firmware Architecture — ESP32-CAM Autonomous Surveillance Robot

This document details the **V1 Primary** architecture (`AI-Thinker ESP32-CAM` + `ESP32 Dev Board`). The optional **V2** variant (`ESP32-CAM` + `Arduino Nano`) shares the exact same UART protocol and ESP32-CAM firmware ([`V2/README.md`](../V2/README.md)).

---

## 1. Firmware Architecture Diagram (V1 Primary)

![V1 Firmware Architecture](diagrams/firmware-architecture.svg)

---

## 2. Communication Flow Diagram

![Runtime Control, Telemetry & Motion Alert Sequence](diagrams/communication-sequence.svg)

---

## 3. Sensor Event & Safety Flowchart

![Sensor Event & Ultrasonic Obstacle Safety Flowchart](diagrams/safety-sensor-flowchart.svg)
