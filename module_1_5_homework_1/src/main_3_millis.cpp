#include <Arduino.h>

#define BUTTON_IN 16

int count = 0;

// Стан кнопки
int buttonState = HIGH;

// Попереднє зчитане значення кнопки
int lastReading = HIGH;

// Час початку відліку антибрязкоту
unsigned long lastDebounceTime = 0;

// Час стабілізації (50 мс)
const unsigned long debounceDelay = 50;

void setup()
{
  Serial.begin(115200);
  delay(1000);

  pinMode(BUTTON_IN, INPUT_PULLUP);

  Serial.println("Millis");
}

void loop()
{
  // 1. Зчитуємо поточний стан кнопки
  int reading = digitalRead(BUTTON_IN);

  // 2. Якщо сигнал змінився — скидаємо таймер
  if (reading != lastReading)
  {
    lastDebounceTime = millis();
  }

  // 3. Перевіряємо, чи пройшов час антибрязкоту
  if ((millis() - lastDebounceTime) > debounceDelay)
  {

    // 4. Якщо стан кнопки стабільний — оновлюємо стан
    if (reading != buttonState)
    {
      buttonState = reading;

      // 5. Якщо кнопка натиснута (LOW) — збільшуємо лічильник
      if (buttonState == LOW)
      {
        count++;

        Serial.print("Button Pressed! Count: ");
        Serial.println(count);
      }
    }
  }

  // 6. Зберігаємо поточне зчитане
  lastReading = reading;
}
