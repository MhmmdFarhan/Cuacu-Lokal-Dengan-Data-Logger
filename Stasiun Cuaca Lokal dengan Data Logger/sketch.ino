#include <Wire.h>
#include <DHT.h>
#include <Adafruit_BMP085.h>
#include <RTClib.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <math.h>
#include <SPI.h>
#include <SD.h>

#define DHTPIN 15
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);
Adafruit_BMP085 bmp;
RTC_DS1307 rtc;

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

const char* MQTT_SERVER = "mqtt.thingsboard.cloud";
const int MQTT_PORT = 1883;
const char* TOKEN = "tu681fh54d9b2qmiewrp";

WiFiClient espClient;
PubSubClient client(espClient);

void connectWiFi() {
  Serial.print("Menghubungkan WiFi");

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Terhubung");
}

void connectMQTT() {
  while (!client.connected()) {

    Serial.print("Menghubungkan MQTT...");

    if (client.connect("WeatherStation", TOKEN, NULL)) {

      Serial.println("Berhasil");

    } else {

      Serial.print("Gagal, rc=");
      Serial.println(client.state());

      delay(2000);
    }
  }
}

#define SD_CS 5

void saveToSD(String data) {

  File file = SD.open("/weather.csv", FILE_APPEND);

  if (file) {
    file.println(data);
    file.close();
    Serial.println("Data berhasil disimpan ke SD.");
  } else {
    Serial.println("Gagal membuka weather.csv");
  }

}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
  Serial.println("OLED gagal diinisialisasi!");
  while (1);
}

display.clearDisplay();
display.setTextColor(SSD1306_WHITE);
display.setTextSize(1);
display.display();

  dht.begin();

  if (!bmp.begin()) {
    Serial.println("BMP180 tidak ditemukan!");
    while (1);
  }

  if (!rtc.begin()) {
    Serial.println("RTC tidak ditemukan!");
    while (1);
  }

  Serial.println("Semua sensor berhasil diinisialisasi.");
connectWiFi();

client.setServer(MQTT_SERVER, MQTT_PORT);

connectMQTT();

if (!SD.begin(SD_CS)) {
  Serial.println("SD Card gagal diinisialisasi!");
} else {
  Serial.println("SD Card berhasil diinisialisasi.");
}

}

void loop() {

if (!client.connected()) {
  connectMQTT();
}

client.loop();

float suhu = dht.readTemperature();
float kelembaban = dht.readHumidity();
  float tekanan = bmp.readPressure() / 100.0;

float heatIndex = dht.computeHeatIndex(suhu, kelembaban, false);

DateTime now = rtc.now();

String weatherCondition;

if (suhu > 35) {
  weatherCondition = "Hot";
}
else if (kelembaban > 90) {
  weatherCondition = "Humid";
}
else if (tekanan < 1000) {
  weatherCondition = "Rain";
}
else {
  weatherCondition = "Normal";
}

String csv =
String(now.day()) + "/" +
String(now.month()) + "/" +
String(now.year()) + "," +
String(now.hour()) + ":" +
String(now.minute()) + ":" +
String(now.second()) + "," +
String(suhu) + "," +
String(kelembaban) + "," +
String(tekanan) + "," +
String(heatIndex);

saveToSD(csv);


display.clearDisplay();

display.setCursor(0,0);
display.print("Weather Station");

display.setCursor(0,14);
display.print("Temp : ");
display.print(suhu,1);
display.print(" C");

display.setCursor(0,26);
display.print("Hum  : ");
display.print(kelembaban,1);
display.print(" %");

display.setCursor(0,38);
display.print("Pres : ");
display.print(tekanan,1);
display.print(" hPa");

display.setCursor(0,52);

char waktu[9];
sprintf(waktu,"%02d:%02d:%02d",
        now.hour(),
        now.minute(),
        now.second());

display.print(waktu);

display.display();

StaticJsonDocument<256> doc;

doc["temperature"] = suhu;
doc["humidity"] = kelembaban;
doc["pressure"] = tekanan;
doc["heat_index"] = heatIndex;
doc["weather_condition"] = weatherCondition;

char payload[256];
serializeJson(doc, payload);

client.publish("v1/devices/me/telemetry", payload);

Serial.print("Telemetry dikirim: ");
Serial.println(payload);

  Serial.println("========== Weather Station ==========");

  Serial.print("Suhu DHT22      : ");
  Serial.print(suhu);
  Serial.println(" °C");

  Serial.print("Kelembaban      : ");
  Serial.print(kelembaban);
  Serial.println(" %");

  Serial.print("Tekanan Udara   : ");
  Serial.print(tekanan);
  Serial.println(" hPa");

  Serial.print("Tanggal/Waktu   : ");
  Serial.print(now.day());
  Serial.print("/");
  Serial.print(now.month());
  Serial.print("/");
  Serial.print(now.year());

  Serial.print(" ");

  Serial.print(now.hour());
  Serial.print(":");
  Serial.print(now.minute());
  Serial.print(":");
  Serial.println(now.second());

  Serial.println();

  delay(2000);
}