
#include <Arduino.h>

const int PIN_IN1 = 26;
const int PIN_IN2 = 25;
const int PIN_ENA = 27;   // вход ENA драйвера (джампер снят!)

const int SPEED_STEP = 10;       // шаг изменения скорости
const int SPEED_MIN  = 150;       // минимальная рабочая скорость
const int SPEED_MAX  = 255;      // максимум ШИМа
const int SPEED_START = 200;     // стартовая скорость после включения
int speed = SPEED_START;

void applySpeed() {
  ledcWrite(PIN_ENA, speed);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);
  pinMode(PIN_ENA, OUTPUT);
  ledcAttach(PIN_ENA, 20000, 8);  // 20 кГц, 8 бит — мотор не «пищит»
  ledcWrite(PIN_ENA, SPEED_START);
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
      speed += SPEED_STEP;
      if (speed > SPEED_MAX) speed = SPEED_MAX;
      applySpeed();
      Serial.printf("Скорость: %d/%d\n", speed, SPEED_MAX);
    }
    if (c == '-') {
      speed -= SPEED_STEP;
      if (speed < SPEED_MIN) speed = SPEED_MIN;   // ниже ~60 мотор может не стартовать под нагрузкой
      applySpeed();
      Serial.printf("Скорость: %d/%d\n", speed, SPEED_MAX);
    }
    if (c == '?') {
      Serial.printf("Скорость: %d/%d\n", speed, SPEED_MAX);
    }
  }
}
