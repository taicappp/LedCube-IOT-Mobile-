#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

// Cấu hình Wi-Fi
const char* ssid = "LED_CUBE_CSUI_PRO"; 
const char* password = "ptitautomation"; 

WebServer server(80);

// Đã thêm lại chân 23 vào mảng columns
int columns[] = {0, 2, 15, 13, 12, 14, 18, 19, 21, 22, 23, 25, 26, 27, 32, 33};
int numCols = 16; // Khôi phục đủ 16 cột
int layers[] = {5, 17, 16, 4}; 

int currentEffect = 0; 

// --- CÁC HÀM HIỆU ỨNG ---
void allOff() {
  for (int i = 0; i < numCols; i++) digitalWrite(columns[i], LOW);
  for (int i = 0; i < 4; i++) digitalWrite(layers[i], LOW);
}

void rainEffect() {
  int randomCol = columns[random(0, numCols)];
  for (int l = 3; l >= 0; l--) {
    digitalWrite(randomCol, HIGH); digitalWrite(layers[l], HIGH); 
    delay(80); 
    digitalWrite(layers[l], LOW); digitalWrite(randomCol, LOW);
  }
}

void waveEffect() {
  for (int l = 0; l < 4; l++) {
    for (int i = 0; i < numCols; i++) digitalWrite(columns[i], HIGH);
    digitalWrite(layers[l], HIGH); 
    delay(100); 
    digitalWrite(layers[l], LOW);
  }
}

void spinningEffect() {
  for (int l = 0; l < 4; l++) digitalWrite(layers[l], HIGH);
  for (int i = 0; i < numCols; i++) {
    digitalWrite(columns[i], HIGH); 
    delay(50); 
    digitalWrite(columns[i], LOW);
  }
}

// --- GIAO DIỆN WEB ---
void handleRoot() {
  String html = "<html><head><meta charset='UTF-8'><meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<style>body{font-family:sans-serif; text-align:center; background:#f4f4f4;}";
  html += "button{width:80%; height:60px; margin:10px; font-size:18px; color:white; border:none; border-radius:15px; cursor:pointer;}";
  html += ".btn-blue{background:#007bff;} .btn-red{background:#dc3545;}</style></head>";
  html += "<body><h1>Csui Smart Cube</h1><p>Status: Running 16 Columns</p>";
  html += "<button class='btn-blue' onclick=\"location.href='/rain'\">Mưa Rơi</button>";
  html += "<button class='btn-blue' onclick=\"location.href='/wave'\">Sóng Biển</button>";
  html += "<button class='btn-blue' onclick=\"location.href='/spin'\">Xoay Tròn</button>";
  html += "<button class='btn-red' onclick=\"location.href='/off'\">TẮT HẾT</button>";
  html += "</body></html>";
  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < numCols; i++) pinMode(columns[i], OUTPUT);
  for (int i = 0; i < 4; i++) pinMode(layers[i], OUTPUT);

  WiFi.softAP(ssid, password);
  Serial.println("IP: 192.168.4.1");

  server.on("/", handleRoot);
  server.on("/rain", []() { currentEffect = 1; server.sendHeader("Location", "/"); server.send(303); });
  server.on("/wave", []() { currentEffect = 2; server.sendHeader("Location", "/"); server.send(303); });
  server.on("/spin", []() { currentEffect = 3; server.sendHeader("Location", "/"); server.send(303); });
  server.on("/off", []() { currentEffect = 0; allOff(); server.sendHeader("Location", "/"); server.send(303); });
  
  server.begin();
}

void loop() {
  server.handleClient(); 
  if (currentEffect == 1) rainEffect();
  else if (currentEffect == 2) waveEffect();
  else if (currentEffect == 3) spinningEffect();
}