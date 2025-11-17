#include <Arduino.h>
#include <DHT.h>

// === Definições de pinos ===
const int P_PIN        = 12;   // Sensor de Fósforo (botão)
const int K_PIN        = 13;   // Sensor de Potássio (botão)
const int LDR_PIN      = 36;   // Sensor de pH simulado (LDR)
const int DHT_PIN      = 14;   // Sensor de umidade DHT22
const int DHT_TYPE     = DHT22;
const int RELAY_PIN    = 27;   // Módulo de relé (bomba d'água)
const int LED_PIN      = 2;    // LED indicador de irrigação

DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  // Inicializa serial para depuração e logging
  Serial.begin(115200);

  // Configura pinos de entrada
  pinMode(P_PIN, INPUT);
  pinMode(K_PIN, INPUT);
  pinMode(LDR_PIN, INPUT);

  // Configura pinos de saída
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  // Inicializa sensor DHT
  dht.begin();
  
  // Desliga bomba ao iniciar
  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
}

void loop() {
  // --- Leitura dos sensores ---
  bool hasP       = digitalRead(P_PIN);          // TRUE = presença de fósforo
  bool hasK       = digitalRead(K_PIN);          // TRUE = presença de potássio
  int  rawLDR     = analogRead(LDR_PIN);         // 0–4095 (pH simulado)
  float humidity  = dht.readHumidity();          // Umidade em %

  // --- Conversão LDR → pH aproximado ---
  float pH_value  = map(rawLDR, 0, 4095, 0, 14);

  // --- Lógica de controle da bomba ---
  bool needWater = (humidity < 40.0) && (hasP || hasK);
  if (needWater) {
    digitalWrite(RELAY_PIN, HIGH);  // Liga relé (bomba ON)
    digitalWrite(LED_PIN, HIGH);    // Acende LED indicador
  } else {
    digitalWrite(RELAY_PIN, LOW);   // Desliga relé (bomba OFF)
    digitalWrite(LED_PIN, LOW);     // Apaga LED
  }

  // --- Envio de dados via Serial (CSV) ---
  // Formato: P,K,pH,humidity
  Serial.print(hasP);
  Serial.print(",");
  Serial.print(hasK);
  Serial.print(",");
  Serial.print(pH_value, 2);
  Serial.print(",");
  Serial.println(humidity, 1);

  delay(2000); // Aguarda 2s antes da próxima leitura
}
