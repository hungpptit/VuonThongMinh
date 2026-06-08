// #define BLYNK_TEMPLATE_ID   "TMPL6KkegqnLg"
// #define BLYNK_TEMPLATE_NAME "Vuon Thong Minh"
// #define BLYNK_AUTH_TOKEN    "Ly8y_JkO1A7q7-ewpWOPDmfZkPof9g7_"

// #include <WiFi.h>
// #include <WiFiClient.h>
// #include <BlynkSimpleEsp32.h>
// #include <ESP32Servo.h>

// char ssid[] = "Redmi Note 12 Turbo";
// char pass[] = "00000000";

// #define PIN_SERVO 18
// #define PIN_BOM   26
// #define PIN_DEN   27

// // --- BIẾN TOÀN CỤC ---
// Servo maiChe;
// volatile int modeManual = 1; // 1: Auto (AI), 0: Manual (App) [cite: 505]
// volatile int bBom = 0, bDen = 0, bMai = 0;

// // Logic Servo
// bool isMoving = false;           
// int currentExecutingDir = -1;    
// int lastMaiState = -1;
// unsigned long moveStartTime = 0; 
// const unsigned long FULL_TIME = 4000; 
// unsigned long timeLeft_Mo = FULL_TIME;
// unsigned long timeLeft_Dong = FULL_TIME;

// // --- KHAI BÁO PROTOTYPE ---
// void TaskBlynk(void *pvParameters);
// void TaskControl(void *pvParameters);
// void handleServoLogic();
// void sendToS3();

// #include "BlynkHandlers.h"

// void setup() {
//   Serial.begin(115200);
//   Serial2.begin(115200, SERIAL_8N1, 16, 17); // UART sang S3 [cite: 458]
  
//   pinMode(PIN_BOM, OUTPUT);
//   pinMode(PIN_DEN, OUTPUT);
//   ESP32PWM::allocateTimer(0);
//   maiChe.setPeriodHertz(50);

//   Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

//   // Tạo Task Blynk trên Core 0 (Network)
//   xTaskCreatePinnedToCore(TaskBlynk, "BlynkTask", 8192, NULL, 1, NULL, 0);

//   // Tạo Task Điều khiển trên Core 1 (Logic)
//   xTaskCreatePinnedToCore(TaskControl, "ControlTask", 8192, NULL, 2, NULL, 1);

//   Serial.println("\n>>> ESP32 NORMAL RTOS READY <<<");
// }

// void loop() { /* Để trống hoàn toàn */ }

// void TaskBlynk(void *pvParameters) {
//   for (;;) {
//     Blynk.run();
//     vTaskDelay(10 / portTICK_PERIOD_MS);
//   }
// }

// void TaskControl(void *pvParameters) {
//   for (;;) {
//     handleServoLogic(); 

//     if (Serial2.available()) {
//       String data = Serial2.readStringUntil('\n');
//       data.trim();

//       if (data.startsWith("DATA:")) {
//         // --- LOG NHẬN TỪ S3 ---
//         Serial.print("<<< NHẬN TỪ S3: "); 
//         Serial.println(data); 

//         float rt, rh, rsoil, rlight, rp;
//         int rm, rb, rd;
//         int parsed = sscanf(data.c_str(), "DATA:%f,%f,%f,%f,%f,%d,%d,%d", 
//                             &rt, &rh, &rsoil, &rlight, &rp, &rm, &rb, &rd);
        
//         if (parsed == 8) {
//           // Cập nhật lên Blynk Dashboard
//           Blynk.virtualWrite(V0, rt);
//           Blynk.virtualWrite(V1, rh);
//           Blynk.virtualWrite(V2, rsoil);
//           Blynk.virtualWrite(V7, rp);

//           // Nếu đang ở AUTO, cập nhật trạng thái thiết bị từ AI gửi về
//           if (modeManual == 1) {
//               bMai = rm; bBom = rb; bDen = rd;
//               Blynk.virtualWrite(V3, bBom);
//               Blynk.virtualWrite(V4, bDen);
//               Blynk.virtualWrite(V5, bMai);
//           }
          
//           // Thực thi điều khiển Relay
//           digitalWrite(PIN_BOM, bBom ? HIGH : LOW);
//           digitalWrite(PIN_DEN, bDen ? HIGH : LOW);
//         }
//       }
//     }
//     vTaskDelay(10 / portTICK_PERIOD_MS);
//   }
// }

// void sendToS3() {
//   // Tạo chuỗi lệnh
//   String cmd = "SET:" + String(modeManual) + "," + String(bBom) + "," + String(bDen) + "," + String(bMai);
  
//   // Gửi qua UART2
//   Serial2.println(cmd); 

//   // --- LOG GỬI ĐI S3 ---
//   Serial.print(">>> GỬI SANG S3: "); 
//   Serial.println(cmd);
// }

// // Giữ nguyên logic handleServoLogic của Hưng [cite: 437-457]
// void handleServoLogic() {
//   if (isMoving) {
//     if (bMai != currentExecutingDir) {
//       unsigned long elapsed = millis() - moveStartTime;
//       if (currentExecutingDir == 1) timeLeft_Mo = (timeLeft_Mo > elapsed) ? (timeLeft_Mo - elapsed) : 0;
//       else timeLeft_Dong = (timeLeft_Dong > elapsed) ? (timeLeft_Dong - elapsed) : 0;
//       maiChe.detach();
//       isMoving = false;
//     } 
//     else if (millis() - moveStartTime >= ((currentExecutingDir == 1) ? timeLeft_Mo : timeLeft_Dong)) {
//       maiChe.detach();
//       isMoving = false;
//       if (currentExecutingDir == 1) timeLeft_Mo = FULL_TIME;
//       else timeLeft_Dong = FULL_TIME;
//       lastMaiState = currentExecutingDir; 
//       currentExecutingDir = -1;
//     }
//   } 
//   else {
//     if ((currentExecutingDir == -1 && bMai != lastMaiState) || (currentExecutingDir != -1 && bMai == currentExecutingDir)) {
//       isMoving = true;
//       moveStartTime = millis();
//       if (currentExecutingDir == -1) currentExecutingDir = bMai;
//       if (!maiChe.attached()) maiChe.attach(PIN_SERVO);
//       maiChe.write(currentExecutingDir == 1 ? 0 : 180);
//     }
//   }
// }