/*************************************************************
  IoTKita is a robust IoT platform to control and monitor
  ESP32, ESP8266, and other hardware via MQTT and REST API.
  Designed for students, developers, and industrial monitoring
  with a focus on ease of use and data reliability.

    Official Website:           https://iotkita.com
    Documentation:              https://iotkita.com/docs
    Developer Center:           https://idrusproject.com
    Follow our TikTok:          @iot_kita
    Follow our TikTok:          @idrus_project

  IoTKita Library is developed by Idrus Project
 *************************************************************
  Contoh: Kontrol 4 Relay (Active Low) Pin 32, 33, 25, 26
 *************************************************************/

#include <IoTKita.h>

// --- Konfigurasi WiFi & API ---
const char* ssid = "SSID_WiFi_Kamu";
const char* password = "Password_WiFi_Kamu";
const char* apiKey = "iotkita_xxxxxxxxxxxxxxxxxxxxxxx"; // Ganti dengan API Key IoT Kita

// BROKER BERSAMA UNTUK PENGGUNA IoT Kita
const char* mqttHost = "mqtt.iotkita.com";
const char* mqttUser = "iot_kita";                
const char* mqttPass = "iot_kita_shared_mqtt";    
int mqttPort = 1883;

// --- Pin Relay ---
const int pinRelay1 = 32;
const int pinRelay2 = 33;
const int pinRelay3 = 25;
const int pinRelay4 = 26;

// --- Nama Topic (Harus sama dengan di Dashboard) ---
String topic1 = "iotkita/unix/btn/1";
String topic2 = "iotkita/unix/btn/2";
String topic3 = "iotkita/unix/btn/3";
String topic4 = "iotkita/unix/btn/4";

IoTKita iotkita;

String response, state;

// ==========================================
// CALLBACK UNTUK RELAY 1
// ==========================================
void kontrolRelay1(String topic, String message) {
  Serial.print("Relay 1 Berubah: ");
  Serial.println(message);

  if (message == "1" || message == "on") {
    digitalWrite(pinRelay1, LOW); // Nyalakan (Active Low)
  } else {
    digitalWrite(pinRelay1, HIGH); // Matikan
  }
}

// ==========================================
// CALLBACK UNTUK RELAY 2
// ==========================================
void kontrolRelay2(String topic, String message) {
  Serial.print("Relay 2 Berubah: ");
  Serial.println(message);

  if (message == "1" || message == "on") {
    digitalWrite(pinRelay2, LOW);
  } else {
    digitalWrite(pinRelay2, HIGH);
  }
}

// ==========================================
// CALLBACK UNTUK RELAY 3
// ==========================================
void kontrolRelay3(String topic, String message) {
  Serial.print("Relay 3 Berubah: ");
  Serial.println(message);

  if (message == "1" || message == "on") {
    digitalWrite(pinRelay3, LOW);
  } else {
    digitalWrite(pinRelay3, HIGH);
  }
}

// ==========================================
// CALLBACK UNTUK RELAY 4
// ==========================================
void kontrolRelay4(String topic, String message) {
  Serial.print("Relay 4 Berubah: ");
  Serial.println(message);

  if (message == "1" || message == "on") {
    digitalWrite(pinRelay4, LOW);
  } else {
    digitalWrite(pinRelay4, HIGH);
  }
}

void setup() {
  Serial.begin(115200);

  // 1. Setting semua pin sebagai OUTPUT
  pinMode(pinRelay1, OUTPUT);
  pinMode(pinRelay2, OUTPUT);
  pinMode(pinRelay3, OUTPUT);
  pinMode(pinRelay4, OUTPUT);

  // 2. Matikan dulu semua relay saat baru nyala (HIGH = Mati)
  digitalWrite(pinRelay1, HIGH);
  digitalWrite(pinRelay2, HIGH);
  digitalWrite(pinRelay3, HIGH);
  digitalWrite(pinRelay4, HIGH);

  // 3. Mulai Koneksi IoTKita
  iotkita.begin(apiKey);
  iotkita.setupWiFi(ssid, password);
  iotkita.setupMQTT(mqttHost, mqttPort, mqttUser, mqttPass);

  // 4. Cek kondisi widget IoTKita
  // --- CEK RELAY 1 ---
  response = iotkita.getWidgetData(topic1);
  state = iotkita.getWidgetValue(topic1);
  Serial.print("\nResponse 1: " + response);
  Serial.println("Status 1: " + state);
  if (state == "1" || state == "on") {
    digitalWrite(pinRelay1, LOW); // Nyalakan
  } else {
    digitalWrite(pinRelay1, HIGH); // Matikan
  }

  // --- CEK RELAY 2 ---
  response = iotkita.getWidgetData(topic2);
  state = iotkita.getWidgetValue(topic2);
  Serial.print("\nResponse 2: " + response);
  Serial.println("Status 2: " + state);
  if (state == "1" || state == "on") {
    digitalWrite(pinRelay2, LOW);
  } else {
    digitalWrite(pinRelay2, HIGH);
  }

  // --- CEK RELAY 3 ---
  response = iotkita.getWidgetData(topic3);
  state = iotkita.getWidgetValue(topic3);
  Serial.print("\nResponse 3: " + response);
  Serial.println("Status 3: " + state);
  if (state == "1" || state == "on") {
    digitalWrite(pinRelay3, LOW);
  } else {
    digitalWrite(pinRelay3, HIGH);
  }

  // --- CEK RELAY 4 ---
  response = iotkita.getWidgetData(topic4);
  state = iotkita.getWidgetValue(topic4);
  Serial.print("\nResponse 4: " + response);
  Serial.println("Status 4: " + state);
  if (state == "1" || state == "on") {
    digitalWrite(pinRelay4, LOW);
  } else {
    digitalWrite(pinRelay4, HIGH);
  }

  // 5. Hubungkan Topic dengan Fungsinya masing-masing
  iotkita.dataSubscribe(topic1, kontrolRelay1);
  iotkita.dataSubscribe(topic2, kontrolRelay2);
  iotkita.dataSubscribe(topic3, kontrolRelay3);
  iotkita.dataSubscribe(topic4, kontrolRelay4);

  Serial.println("\nSistem Siap!");
}

void loop() {
  // Biarkan library bekerja di balik layar
  iotkita.sync();
}