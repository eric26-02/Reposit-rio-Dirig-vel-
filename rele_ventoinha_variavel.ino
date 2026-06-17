#define ENA 13
#define IN1 12
#define IN2 14

#define PWM_FREQ  5000
#define PWM_RES   8

void setup() {
  Serial.begin(115200);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  ledcAttach(ENA, PWM_FREQ, PWM_RES);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  Serial.println("Escreve a velocidade de 0 a 100:");
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input.length() > 0) {
      int percentagem = input.toInt();

      if (percentagem < 0)   percentagem = 0;
      if (percentagem > 100) percentagem = 100;

      int pwm = map(percentagem, 0, 100, 0, 255);
      ledcWrite(ENA, pwm);

      Serial.print("Velocidade: ");
      Serial.print(percentagem);
      Serial.println("%");
    }
  }
}