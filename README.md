# Smart Garden with On-Device AI (Vườn Thông Minh)

![Tech Stack](https://img.shields.io/badge/Tech_Stack-Embedded_AI_·_ESP32_·_TensorFlow_Lite_·_FreeRTOS_·_C++-blue)

## Overview

This project implements a smart garden system utilizing Edge AI directly on an ESP32 microcontroller. By leveraging TensorFlow Lite and the Eloquent TinyML library, the system performs real-time inference to autonomously manage a garden environment based on multi-modal sensor inputs. 

## Key Features & Technical Competencies

* **Edge AI & Embedded Machine Learning**: Demonstrated practical experience deploying ML models in complex, constrained embedded environments. Successfully trained, quantized, and deployed a TensorFlow Lite model directly on an ESP32 microcontroller, achieving real-time inference (~microseconds per cycle).
* **Model Quantization & Hardware Deployment**: Deep understanding of Edge AI optimization. Trained a neural network using Python and Keras, then successfully converted and **quantized the model** into the TFLite FlatBuffer format (`model_data_len = 3048 bytes`) to run within a strict 50KB SRAM arena. This foundational experience in model optimization is directly applicable to deploying models on advanced edge hardware like **Nvidia Jetson**.
* **Complex Embedded Systems & Middleware**: Architected a multi-tasking, dual-core system using **FreeRTOS** as a robust middleware. Core 1 is dedicated to high-priority AI inference and sensor pipelines, while Core 0 handles asynchronous IoT communications. This RTOS-based architecture and task synchronization mirrors the design principles found in complex robotics systems and middleware platforms like **ROS/ROS2**.
* **Data Preprocessing & Sensor Fusion**: Implemented Z-score normalization for 5 distinct sensor inputs directly on the MCU. Processed multi-modal sensor data (DHT11, soil, rain, light), effectively handling real-world noise and cross-sensor synchronization—essential skills for robotics and simulation environments.
* **Autonomous Control System**: Built a versatile state machine. In AUTO mode, the AI model evaluates environmental conditions and outputs a confidence score (0–1) to autonomously actuate the water pump, roof servo, and grow lights.
* **Distributed System Architecture**: Established reliable communication between two ESP32 boards over UART using a structured protocol (`DATA:...` / `SET:...`) to effectively separate AI processing workloads from connectivity tasks, a common architectural pattern in modular robotics.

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
