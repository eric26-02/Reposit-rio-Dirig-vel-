#include <DHT.h>

// HC-SR04
#define TRIG_PIN  5
#define ECHO_PIN  18

// DHT22
#define DHT_PIN   4
#define DHT_TYPE  DHT22

// L298N - Ventoinha 1
#define ENA  13
#define IN1  12
#define IN2  14

// L298N - Ventoinha 2
#define ENB  27
#define IN3  26
#define IN4  25

// KY-026
#define KY_DIGITAL 34
#define KY_ANALOG  35

#define PWM_FREQ 5000
#define PWM_RES  8

DHT dht(DHT_PIN, DHT_TYPE);

int velocidade1 = 0;
int velocidade2 = 0;

void setup() {
  Serial.begin(115200);

  // HC-SR04
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // DHT22
  dht.begin();

  // L298N
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  ledcAttach(ENA, PWM_FREQ, PWM_RES);
  ledcAttach(ENB, PWM_FREQ, PWM_RES);

  // Ventoinhas para a frente
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  // KY-026
  pinMode(KY_DIGITAL, INPUT);

  Serial.println("=== Sistema iniciado ===");
  Serial.println("Comandos:");
  Serial.println("  V1:50  -> ventoinha 1 a 50%");
  Serial.println("  V2:75  -> ventoinha 2 a 75%");
  Serial.println("  V:100  -> ambas a 100%");
}

void lerSensores() {
  // HC-SR04
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duracao = pulseIn(ECHO_PIN, HIGH);
  float distancia = duracao * 0.0343 / 2;

  // DHT22
  float temperatura = dht.readTemperature();
  float humidade    = dht.readHumidity();

  // KY-026
  int chama_digital = digitalRead(KY_DIGITAL);
  int chama_analog  = analogRead(KY_ANALOG);

  Serial.println("---");
  Serial.print("Distância: ");    Serial.print(distancia);   Serial.println(" cm");

  if (isnan(temperatura)) {
    Serial.println("DHT22: erro de leitura");
  } else {
    Serial.print("Temperatura: "); Serial.print(temperatura); Serial.println(" °C");
    Serial.print("Humidade: ");    Serial.print(humidade);    Serial.println(" %");
  }

  Serial.print("Chama (digital): "); Serial.println(chama_digital == LOW ? "DETETADA!" : "sem chama");
  Serial.print("Chama (analógico): "); Serial.println(chama_analog);

  Serial.print("Ventoinha 1: "); Serial.print(velocidade1); Serial.println("%");
  Serial.print("Ventoinha 2: "); Serial.print(velocidade2); Serial.println("%");
}

void aplicarVelocidade(int v, int canal) {
  int pwm = map(v, 0, 100, 0, 255);
  if (canal == 1) { ledcWrite(ENA, pwm); velocidade1 = v; }
  if (canal == 2) { ledcWrite(ENB, pwm); velocidade2 = v; }
}

void processarComando(String cmd) {
  cmd.trim();
  cmd.toUpperCase();

  if (cmd.startsWith("V1:")) {
    int v = cmd.substring(3).toInt();
    v = constrain(v, 0, 100);
    aplicarVelocidade(v, 1);
    Serial.print("Ventoinha 1 -> "); Serial.print(v); Serial.println("%");

  } else if (cmd.startsWith("V2:")) {
    int v = cmd.substring(3).toInt();
    v = constrain(v, 0, 100);
    aplicarVelocidade(v, 2);
    Serial.print("Ventoinha 2 -> "); Serial.print(v); Serial.println("%");

  } else if (cmd.startsWith("V:")) {
    int v = cmd.substring(2).toInt();
    v = constrain(v, 0, 100);
    aplicarVelocidade(v, 1);
    aplicarVelocidade(v, 2);
    Serial.print("Ambas as ventoinhas -> "); Serial.print(v); Serial.println("%");

  } else {
    Serial.println("Comando inválido. Usa V1:50, V2:75 ou V:100");
  }
}

unsigned long ultimaLeitura = 0;

void loop() {
  // Lê sensores a cada 2 segundos
  if (millis() - ultimaLeitura >= 2000) {
    lerSensores();
    ultimaLeitura = millis();
  }

  // Processa comandos do Serial Monitor
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    processarComando(input);
  }
}