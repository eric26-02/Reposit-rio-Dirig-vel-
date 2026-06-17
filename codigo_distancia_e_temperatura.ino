#include <DHT.h>

#define TRIG_PIN  5
#define ECHO_PIN  18
#define DHT_PIN   4
#define DHT_TYPE  DHT22

DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  dht.begin();
}

void loop() {
  // Distância
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duracao = pulseIn(ECHO_PIN, HIGH);
  float distancia = duracao * 0.0343 / 2;

  // Temperatura e humidade
  float temperatura = dht.readTemperature();
  float humidade    = dht.readHumidity();

  if (isnan(temperatura) || isnan(humidade)) {
    Serial.println("Erro ao ler o DHT22!");
  } else {
    Serial.print("Distância: "); Serial.print(distancia); Serial.println(" cm");
    Serial.print("Temperatura: "); Serial.print(temperatura); Serial.println(" °C");
    Serial.print("Humidade: "); Serial.print(humidade); Serial.println(" %");
    Serial.println("---");
  }

  delay(2000); // DHT22 precisa de pelo menos 2 segundos entre leituras
}