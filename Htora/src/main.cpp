#include <Arduino.h>

#include <Arduino.h>

// ===== Пины =====
const int PIN_IN1 = 26;   // D26 -> IN1 драйвера (направление «вперёд»)
const int PIN_IN2 = 25;   // D25 -> IN2 драйвера (направление «назад»)
// ENA управляется джампером на плате — канал всегда включён, скорость максимальная

// ===== Состояние =====
String mode = "stop";

void motorStop() {
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, LOW);
  mode = "stop";
}

void motorOpen() {   // одна сторона вращения
  digitalWrite(PIN_IN1, HIGH);
  digitalWrite(PIN_IN2, LOW);
  mode = "open";
}

void motorClose() {  // другая сторона вращения
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, HIGH);
  mode = "close";
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);
  motorStop();
  Serial.println();
  Serial.println("=== Штора v1. Моторный тест ===");
  Serial.println("Команды: o=открыть, c=закрыть, s=стоп, ?=статус");
}

void loop() {
  // 1) принимаем команды из Serial Monitor
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'o') { motorOpen();  Serial.println("-> Вперед (open)"); }
    if (c == 'c') { motorClose(); Serial.println("-> Назад (close)"); }
    if (c == 's') { motorStop();  Serial.println("-> Стоп"); }
    if (c == '?') { Serial.printf("Режим: %s\n", mode.c_str()); }
  }

  // 2) раз в секунду печатаем «я жив» — удобно для диагностики
  static unsigned long lastBeat = 0;
  if (millis() - lastBeat > 1000) {
    lastBeat = millis();
    Serial.printf("тик... режим: %s\n", mode.c_str());
  }
}
