
#include <Arduino.h>

const int PIN_IN1 = 26;
const int PIN_IN2 = 25;
const int PIN_ENA = 27;   // вход ENA драйвера (джампер снят!)

int speed = 180;          // 0..255, стартовое значение

void applySpeed() {
  ledcWrite(PIN_ENA, speed);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_ENA, OUTPUT);
  ledcAttach(PIN_ENA, 20000, 8);  // 20 кГц, 8 бит — мотор не «пищит»
  ledcWrite(PIN_ENA, speed);
  Serial.println("=== Штора v1.5: скорость регулируется ===");
  Serial.println("o=вперёд, c=назад, s=стоп, +=быстрее, -=медленнее, ?=статус");
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'o') {
      digitalWrite(PIN_IN1, HIGH);
      digitalWrite(PIN_IN2, LOW);
      Serial.println("-> Вперед");
    }
    if (c == 'c') {
      digitalWrite(PIN_IN1, LOW);
      digitalWrite(PIN_IN2, HIGH);
      Serial.println("-> Назад");
    }
    if (c == 's') {
      digitalWrite(PIN_IN1, LOW);
      digitalWrite(PIN_IN2, LOW);
      Serial.println("-> Стоп");
    }
    if (c == '+') {
      speed += 25;
      if (speed > 255) speed = 255;
      applySpeed();
      Serial.printf("Скорость: %d/255\n", speed);
    }
    if (c == '-') {
      speed -= 25;
      if (speed < 60) speed = 60;   // ниже ~60 мотор может не стартовать под нагрузкой
      applySpeed();
      Serial.printf("Скорость: %d/255\n", speed);
    }
    if (c == '?') {
      Serial.printf("Скорость: %d/255\n", speed);
    }
  }
}
