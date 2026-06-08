#include <DHT.h>
#include "model.h"
#include <tflm_esp32.h>
#include <eloquent_tinyml.h>

#define ARENA_SIZE 50000 // Nếu vẫn bị lỗi Boot, hãy thử giảm xuống 50000
#define TF_NUM_OPS 2
Eloquent::TF::Sequential<TF_NUM_OPS, ARENA_SIZE> tf;

// Thông số chuẩn hóa Z-score
float mean[] = { 660.788891, 25.860239, 53.784872, 0.066667, 2158.739583 };
float scale[] = { 188.277436, 9.530861, 20.126203, 0.249444, 1018.481647 };

#define PIN_DHT    15  
#define PIN_DAT    4   
#define PIN_MUA    5   
#define PIN_SANG   6 

DHT dht(PIN_DHT, DHT11);

// Sử dụng volatile để báo cho compiler biết các biến này thay đổi giữa các Task
volatile float t=0, h=0, prediction=0, soilPercent=0, syncedSoil=0, sang_analog=0;
volatile int mua=0;
volatile int modeManual=0, btnBom=0, btnDen=0, btnMai=0; 
volatile unsigned long inference_time = 0;

void TaskInference(void *pvParameters);
void TaskCommunication(void *pvParameters);

void setup() {
  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, 18, 17); 
  analogReadResolution(10);
  dht.begin();
  
  tf.setNumInputs(5);
  tf.setNumOutputs(1);
  tf.resolver.AddFullyConnected();
  tf.resolver.AddLogistic();
  if (!tf.begin(model_data).isOk()) Serial.println("AI ERROR");

  // Core 1: Chuyên xử lý AI và đọc cảm biến (Ưu tiên cao hơn để không bị trễ)
  xTaskCreatePinnedToCore(TaskInference, "AI_Task", 8192, NULL, 2, NULL, 1);

  // Core 0: Chuyên giao tiếp UART và log (Ưu tiên thấp hơn)
  xTaskCreatePinnedToCore(TaskCommunication, "Comm_Task", 4096, NULL, 1, NULL, 0);
}

void loop() {
  // Để trống, RTOS sẽ quản lý
  vTaskDelete(NULL); 
}

// --- TASK 1: XỬ LÝ CẢM BIẾN & AI (Core 1) ---
void TaskInference(void *pvParameters) {
  for (;;) {
    // 1. Đọc cảm biến
    t = dht.readTemperature();
    h = dht.readHumidity();
    int filteredDat = analogRead(PIN_DAT); 
    mua = (analogRead(PIN_MUA) < 700) ? 1 : 0;
    sang_analog = (float)analogRead(PIN_SANG) * 4.0;

    soilPercent = constrain(map(filteredDat, 1023, 420, 0, 100), 0.0, 100.0);
    syncedSoil = constrain(map(filteredDat, 1023, 420, 314, 985), 314.5, 984.8);

    // 2. Chạy AI nếu ở chế độ AUTO
    if (modeManual == 1) { 
      btnDen = (sang_analog > 2000) ? 1 : 0;

      float input[5] = {
        (syncedSoil - mean[0]) / scale[0], (t - mean[1]) / scale[1], 
        (h - mean[2]) / scale[2], ((float)mua - mean[3]) / scale[3],
        (sang_analog - mean[4]) / scale[4]
      };

      unsigned long start_ai = micros();
      auto status = tf.predict(input);
      inference_time = micros() - start_ai;

      if (status.isOk()) {
        prediction = tf.output(0);
        if (mua == 1) {
          btnBom = 0;
          if (prediction > 0.5) btnMai = 1; else if (prediction < 0.2) btnMai = 0;
        } else {
          btnMai = 1;
          if (prediction > 0.5) btnBom = 1; else if (prediction < 0.2) btnBom = 0;
        }
      }
    }
    // Nghỉ 500ms để nhường CPU cho các hệ thống khác (Tránh lỗi Watchdog)
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

// --- TASK 2: GIAO TIẾP & LOG (Core 0) ---
void TaskCommunication(void *pvParameters) {
  for (;;) {
    // 1. Nhận lệnh từ ESP Thường
    if (Serial2.available()) {
      String rx = Serial2.readStringUntil('\n');
      rx.trim();
      if (rx.startsWith("SET:")) {
        int m, b, d, mai;
        if (sscanf(rx.c_str(), "SET:%d,%d,%d,%d", &m, &b, &d, &mai) == 4) {
          modeManual = m;
          if (modeManual == 0) { 
            btnBom = b; btnDen = d; btnMai = mai; 
          }
        }
      }
    }

    // 2. Gửi dữ liệu sang ESP Thường và In Log
    Serial2.printf("DATA:%.1f,%.1f,%.1f,%.0f,%.2f,%d,%d,%d\n", 
                   t, h, soilPercent, sang_analog, prediction, btnMai, btnBom, btnDen);

    // 3. IN LOG CHI TIẾT RA SERIAL MONITOR
    Serial.println("\n========= [ HỆ THỐNG GIÁM SÁT THÔNG MINH - AI ] =========");
    
    // Log Cảm biến
    Serial.printf("MÔI TRƯỜNG : Temp: %.1f°C | Humi: %.1f%% | Light: %.0f\n", t, h, sang_analog);
    Serial.printf("ĐỘ ẨM ĐẤT  : Dataset: %.1f | Thực tế: %.1f%%\n", syncedSoil, soilPercent);
    
    // Log Hiệu suất và Hệ thống
    Serial.printf("HIỆU SUẤT  : Inference: %lu us | RAM Free: %.2f KB\n", inference_time, ESP.getFreeHeap() / 1024.0);
    
    // Log Dự đoán AI
    Serial.printf("DỰ ĐOÁN AI : Confidence: %.4f | Mode: %s\n", prediction, (modeManual == 1) ? "AUTO" : "MANUAL");
    
    // Log Trạng thái thiết bị
    Serial.printf("TRẠNG THÁI : Bơm: %s | Mái: %s | Đèn: %s | Mưa: %s\n", 
                  (btnBom == 1) ? "BAT" : "TAT", (btnMai == 1) ? "MO" : "DONG", 
                  (btnDen == 1) ? "BAT" : "TAT", mua ? "CO" : "KHONG");
                  
    Serial.println("==========================================================");

    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}