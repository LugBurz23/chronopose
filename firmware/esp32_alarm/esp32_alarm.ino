// ESP32 как исполнитель (SCRUM-85): подписка на cps/alerts, мигание светодиодом при тревоге.
// Библиотека: PubSubClient (Arduino Library Manager). Плата: ESP32 Dev Module.
// Встроенный светодиод на многих платах DevKit — GPIO 2; на вашей плате может быть другим.

#include <WiFi.h>
#include <PubSubClient.h>

// --- Настройки Wi-Fi ---
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// --- Настройки MQTT (из задачи SCRUM-48) ---
const char* mqtt_server = "192.168.1.100"; // IP-адрес брокера Mosquitto
const int mqtt_port = 1883;
const char* mqtt_user = "esp32";
const char* mqtt_pass = "secret_esp32";

// --- Пины ---
const int buzzerPin = 4;  // Пин для пищалки
const int ledPin = 2;     // Встроенный светодиод

WiFiClient espClient;
PubSubClient client(espClient);

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
}

void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("] ");
  for (unsigned int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
  }
  Serial.println();

  // Пришёл сигнал тревоги — включаем пищалку и мигаем
  tone(buzzerPin, 1000); // Пищим на частоте 1000 Гц
  digitalWrite(ledPin, HIGH);
  delay(2000);           // 2 секунды тревоги
  noTone(buzzerPin);
  digitalWrite(ledPin, LOW);
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    if (client.connect("ESP32Client", mqtt_user, mqtt_pass)) {
      Serial.println("connected");
      client.subscribe("cps/alerts"); // Подписываемся на алерты
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void setup() {
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  Serial.begin(115200);
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
}
