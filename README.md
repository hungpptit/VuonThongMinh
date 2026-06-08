# Smart Garden with On-Device AI (Vườn Thông Minh)

![Tech Stack](https://img.shields.io/badge/Tech_Stack-Embedded_AI_·_ESP32_·_TensorFlow_Lite_·_FreeRTOS_·_C++-blue)

## Overview

This project implements a smart garden system utilizing Edge AI directly on an ESP32 microcontroller. By leveraging TensorFlow Lite and the Eloquent TinyML library, the system performs real-time inference to autonomously manage a garden environment based on multi-modal sensor inputs. 

## Key Features

* **Edge AI Inference**: Designed and deployed a TensorFlow Lite model directly on the ESP32 microcontroller using the Eloquent TinyML library. Achieved real-time inference (~microseconds per cycle) utilizing only a 50KB SRAM arena, demonstrating a practical application of Edge AI and model deployment on constrained embedded hardware.
* **Model Training & Quantization**: Trained a neural network (Dense layers + Sigmoid output) using Python and Keras. Successfully converted and quantized the model into the TFLite FlatBuffer format (`model_data_len = 3048 bytes`) for deployment, showcasing hands-on experience with model quantization techniques.
* **Data Preprocessing Pipeline**: Implemented Z-score normalization for 5 distinct sensor inputs (soil moisture, temperature, humidity, rain, light) using manually pre-computed `mean[]` and `scale[]` arrays, ensuring robust ML data preprocessing directly on the MCU.
* **Dual-Core FreeRTOS Architecture**: Architected a multi-tasking FreeRTOS system utilizing both ESP32 cores:
  * **Core 1**: Dedicated to high-priority AI inference and sensor reading.
  * **Core 0**: Handles UART communication and IoT dashboard synchronization (via Blynk).
* **Sensor Data Pipeline**: Collected and processed multi-modal sensor data from various components (DHT11, capacitive soil sensor, rain sensor, photoresistor). This included raw ADC-to-percentage mapping and cross-sensor synchronization.
* **Autonomous Control System (AUTO/MANUAL)**: Built a versatile control system. In AUTO mode, the AI model evaluates environmental conditions and outputs a confidence score (0–1) to autonomously actuate the water pump, roof servo, and grow lights.
* **Distributed Embedded System**: Established reliable communication between two ESP32 boards over UART using a structured protocol (`DATA:...` / `SET:...`) to effectively separate AI processing workloads from IoT connectivity tasks.

## Hardware & Sensors

* ESP32 Microcontrollers
* DHT11 (Temperature & Humidity)
* Capacitive Soil Moisture Sensor
* Rain Sensor
* Photoresistor (Light Sensor)
* Actuators: Water Pump, Servo Motor (Roof), Grow Lights

## Software & Libraries

* **C++** / Arduino Framework
* **FreeRTOS**
* **TensorFlow Lite for Microcontrollers**
* **Eloquent TinyML**
* **Blynk** (IoT Dashboard)
* **Python / Keras** (for Model Training)
