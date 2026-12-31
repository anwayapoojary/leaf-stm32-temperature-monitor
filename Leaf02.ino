#include <Arduino.h>
#include <math.h>

// STM32duino, STM32F103C8. HardwareSerial takes RX first, then TX.
HardwareSerial telemetry(PA10, PA9);

void setup() {
  analogReadResolution(12);
  pinMode(PA0, INPUT_ANALOG);
  telemetry.begin(115200);
  telemetry.println("ms,adc,temp_c,status");
}

void loop() {
  uint32_t sum = 0;
  for (int i = 0; i < 32; ++i) {
    sum += analogRead(PA0);
    delay(2);
  }
  const float adc = sum / 32.0f;
  telemetry.print(millis());
  telemetry.print(',');
  telemetry.print(adc, 1);
  if (adc <= 4 || adc >= 4091) {
    telemetry.println(adc <= 4 ? ",,LOW_RAIL" : ",,HIGH_RAIL");
  } else {
    const float ohms = 10000.0f * adc / (4095.0f - adc);
    const float c = 1.0f / (1.0f / 298.15f + logf(ohms / 10000.0f) / 3950.0f) - 273.15f;
    telemetry.print(',');
    telemetry.print(c, 2);
    telemetry.println(",OK");
  }
  delay(936);
}
