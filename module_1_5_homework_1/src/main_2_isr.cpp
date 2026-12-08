#include <Arduino.h>

// Лічильник брязкоту кнопки за допомогою переривань (ISR) --

#define BUTTON_IN 16

// volatile обов'язковий для змінних, які змінюються всередині ISR
volatile uint32_t button_counter = 0;

// Змінна для відслідковування змін у головному циклі
uint32_t last_count = 0;

// Швидка функція обробки переривань (ISR), яка розміщується в оперативній пам'яті (IRAM)
void IRAM_ATTR button_isr()
{
  button_counter++;
}

void setup()
{
  Serial.begin(115200);
  delay(1000);

  pinMode(BUTTON_IN, INPUT_PULLUP);

  // Прив'язка переривання. FALLING означає спрацьовування при натисканні (перехід з 1 в 0)
  attachInterrupt(digitalPinToInterrupt(BUTTON_IN), button_isr, FALLING);

  Serial.println("ISR");
}

void loop()
{
  if (button_counter != last_count)
  {
    last_count = button_counter;
    Serial.print("Button Pressed! Count: ");
    Serial.println(last_count);
  }

  delay(10);
}
