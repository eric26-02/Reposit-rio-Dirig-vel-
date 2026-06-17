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
#define FLAME_D  34
#define FLAME_A  35

#define PWM_FREQ  5000
#define PWM_RES   8

DHT dht(DHT_PIN, DHT_TYPE);

int velocidade1 = 0;
int velocidade2 = 0;

void setDirecao1(bool frente) {
  digitalWrite(IN1, frente ? HIGH : LOW);
  digitalWrite(IN2, frente ? LOW : HIGH);
}

void setDirecao2(bool frente) {
  digitalWrite(IN3, frente ? HIGH : LOW);
  digitalWrite(IN4, frente ? LOW : HIGH);
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(FLAME_D, INPUT);

  ledcAttach(ENA, PWM_FREQ, PWM_RES);
  ledcAttach(ENB, PWM_FREQ, PWM_RES);

  setDirecao1(true);
  setDirecao2(true);

  dht.begin();

  Serial.println("Sistema iniciado!");
  Serial.println("Velocidade: V1:50  V2:75");
  Serial.println("Direção:    D1:F  D1:R  D2:F  D2:R  (F=frente R=trás)");
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    input.toUpperCase();

    if (input.startsWith("V1:")) {
      velocidade1 = constrain(input.substring(3).toInt(), 0, 100);
      ledcWrite(ENA, map(velocidade1, 0, 100, 0, 255));
      Serial.print("Ventoinha 1: "); Serial.print(velocidade1); Serial.println("%");
    }
    else if (input.startsWith("V2:")) {
      velocidade2 = constrain(input.substring(3).toInt(), 0, 100);
      ledcWrite(ENB, map(velocidade2, 0, 100, 0, 255));
      Serial.print("Ventoinha 2: "); Serial.print(velocidade2); Serial.println("%");
    }
    else if (input.startsWith("D1:")) {
      String dir = input.substring(3);
      if (dir == "F") { setDirecao1(true);  Serial.println("Ventoinha 1: Frente"); }
      else if (dir == "R") { setDirecao1(false); Serial.println("Ventoinha 1: Trás"); }
      else Serial.println("Direção inválida. Usa D1:F ou D1:R");
    }
    else if (input.startsWith("D2:")) {
      String dir = input.substring(3);
      if (dir == "F") { setDirecao2(true);  Serial.println("Ventoinha 2: Frente"); }
      else if (dir == "R") { setDirecao2(false); Serial.println("Ventoinha 2: Trás"); }
      else Serial.println("Direção inválida. Usa D2:F ou D2:R");
    }
    else {
      Serial.println("Comandos: V1:50  V2:75  D1:F  D1:R  D2:F  D2:R");
    }
  }

  // --- Leitura dos sensores a cada 2 segundos ---
  static unsigned long ultimaLeitura = 0;
  if (millis() - ultimaLeitura >= 2000) {
    ultimaLeitura = millis();

    digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);
    float distancia = pulseIn(ECHO_PIN, HIGH) * 0.0343 / 2;

    float temperatura = dht.readTemperature();
    float humidade    = dht.readHumidity();

    bool chama = !digitalRead(FLAME_D);
    int chama_analog = analogRead(FLAME_A);

    Serial.println("----------");
    Serial.print("Distância: ");    Serial.print(distancia);   Serial.println(" cm");
    if (!isnan(temperatura)) {
      Serial.print("Temperatura: "); Serial.print(temperatura); Serial.println(" °C");
      Serial.print("Humidade: ");    Serial.print(humidade);    Serial.println(" %");
    }
    Serial.print("Chama: ");        Serial.println(chama ? "DETETADA!" : "Sem chama");
    Serial.print("IR analógico: "); Serial.println(chama_analog);
    Serial.print("V1: "); Serial.print(velocidade1); Serial.print("%  V2: "); Serial.print(velocidade2); Serial.println("%");
  }
}