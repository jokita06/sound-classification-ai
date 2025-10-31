#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// Defina as credenciais do seu Wi-Fi
const char* ssid = "WIFI_EDUC_CFP501";
const char* password = "w1f1educ@501";

// Pinos do ESP32
const int sensorPin = 34;  // Pino de entrada analógica para o sensor de ruído
const int ledPin = 12;      // Pino do LED
const int buzzerPin = 14;   // Pino do buzzer

// URL do Apps Script do Google Sheets
String googleSheetURL = "https://script.google.com/macros/s/AKfycbwqb7vlcqGP8InnY5ko39Zol0TbfPBhJgI7Ja-LDvXVZdJpW4GqvP4KOH0Zyy3Hz5WqpA/exec";

//Manda os dados para o google sheets 
void sendDataToGoogleSheets(String som) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    
    // Monta a URL com os parâmetros que o Apps Script espera
    String url = googleSheetURL + "?data=" + String(__DATE__) + 
      "&horario=" + String(__TIME__) +
      "&som=" + som +
      "&alerta=Ruído";

    http.begin(url);  // Inicializa a conexão
    int httpCode = http.GET();  // Faz a requisição GET

    if (httpCode > 0) {
      String payload = http.getString();
      Serial.println("Resposta do Google Script: " + payload);
    } else {
      Serial.println("Erro ao enviar dados. Código: " + String(httpCode));
    }

    http.end();
  } else {
    Serial.println("WiFi desconectado!");
  }
}

void setup() {
  Serial.begin(115200);
  
  // Inicializa os pinos
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  
  // Conectar à rede Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("Conectado ao Wi-Fi!");
}

void loop() {
  int noiseLevel = analogRead(sensorPin);  // Lê o valor do sensor de ruído
  
  if (noiseLevel > 2000) {  // Ajuste o valor conforme o seu sensor
    digitalWrite(ledPin, HIGH);  // Acende o LED
    tone(buzzerPin, 1000);  // Emite um bip curto

    // Envia dados para o Google Sheets
    sendDataToGoogleSheets("Ruído detectado");

    unsigned long startTime = millis();
    while (millis() - startTime < 10000) {  // Aguarda 10 segundos
      noiseLevel = analogRead(sensorPin);
      if (noiseLevel < 2000) {  // Se o ruído diminuir, desliga o LED e buzzer
        digitalWrite(ledPin, LOW);
        noTone(buzzerPin);
        break;
      }
    }
    
    // Se o ruído persistir por 10 segundos, emite 3 bips com intervalo de 5 segundos
    if (millis() - startTime >= 10000) {
      for (int i = 0; i < 3; i++) {
        tone(buzzerPin, 1000);  // Emite um bip no buzzer
        delay(500);             // Duração do bip (500 ms)
        noTone(buzzerPin);      // Desliga o som do buzzer
        delay(5000);            // Intervalo entre bips (5 segundos)
      }
    }
  } else {
    digitalWrite(ledPin, LOW);  // Desliga o LED se o ruído estiver baixo
    noTone(buzzerPin);  // Desliga o buzzer
  }

  delay(500);  // Aguarda antes de verificar novamente
}
