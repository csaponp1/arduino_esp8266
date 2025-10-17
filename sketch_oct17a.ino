#include <ESP8266WiFi.h>
#include <WiFiClient.h>

// 🔧 Config WiFi
const char* ssid = "CLARO1_B595CF";        // Cambia por tu red WiFi
const char* password = "48692wxyGy"; // Cambia por tu clave WiFi

// 🌐 ThingSpeak
const char* host = "api.thingspeak.com";
String writeAPIKey = "THYZSN8NC7OME1U1";  // clave de escritura

void setup() {
  Serial.begin(115200);
  delay(100);

  Serial.println("\nConectando a WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n✅ Conectado a WiFi");
  Serial.print("IP asignada: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // 🔹 Simulación de tus variables
  int val = analogRead(A0);     // Lectura bruta
  float pct = map(val, 0, 1023, 0, 100); // Simulación de humedad (%)

  Serial.print("Lectura bruta: ");
  Serial.print(val);
  Serial.print("  Humedad: ");
  Serial.print(pct, 1);
  Serial.println("%");

  enviarThingSpeak(val, pct);

  delay(20000); // mínimo 15 s entre envíos (ThingSpeak)
}

void enviarThingSpeak(int valorBruto, float humedad) {
  WiFiClient client;

  if (!client.connect(host, 80)) {
    Serial.println("❌ Error conectando con ThingSpeak");
    return;
  }

  String url = "/update?api_key=" + writeAPIKey +
               "&field1=" + String(valorBruto) +
               "&field2=" + String(humedad, 1);

  Serial.print("Enviando petición: ");
  Serial.println(url);

  client.print(String("GET ") + url + " HTTP/1.1\r\n" +
               "Host: " + host + "\r\n" +
               "Connection: close\r\n\r\n");

  delay(500);
  while (client.available()) {
    String linea = client.readStringUntil('\r');
    Serial.print(linea);
  }

  Serial.println("\n✅ Datos enviados correctamente");
}
