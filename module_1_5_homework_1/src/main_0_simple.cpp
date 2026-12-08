#include <Arduino.h>

// Просте зчитування

#define BUTTON_IN 16

int count = 0;
int lastState = HIGH;

void setup()
{
  Serial.begin(115200);
  delay(1000);

  pinMode(BUTTON_IN, INPUT_PULLUP);

  Serial.println("Simple");
}

void loop()
{
  int currentState = digitalRead(BUTTON_IN);

  if (lastState == HIGH && currentState == LOW)
  {
    count++;

    Serial.print("Button Pressed! Count: ");
    Serial.println(count);
  }

  lastState = currentState;
}
