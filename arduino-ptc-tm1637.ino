#include <TM1637Display.h>

// --- Пины ---
const int PIN_PTC = A0;

// --- Делитель: 5V -- R_FIXED -- A0 -- PTC -- GND ---
const float VCC = 5.0;
const float R_FIXED = 230.0;  // Ом, резистор делителя
const int ADC_MAX = 1023;

// --- Калибровка PTC (паяльник Lukey) ---
// Точка 1 (измерено)
const float R1 = 50.8;  // Ом
const float T1 = 23.0;  // °C
// Точка 2 (измерено)
const float R2 = 65.0;   // Ом
const float T2 = 200.0;  // °C

// --- TM1637 ---
#define CLK 2
#define DIO 3
TM1637Display display(CLK, DIO);

void setup() {
  Serial.begin(9600);
  display.setBrightness(7); // 0..7
  display.clear();
}

void loop() {
  // Усреднение
  long sum = 0;
  const int N = 30;
  for (int i = 0; i < N; i++) {
    sum += analogRead(PIN_PTC);
    delay(5);
  }
  float adc = sum / (float)N;
  float v = adc * VCC / ADC_MAX;

  if (v <= 0.02 || v >= VCC - 0.02) {
    Serial.println("Ошибка: напряжение вне диапазона");
    uint8_t dash[] = {0x40, 0x40, 0x40, 0x40}; // "----"
    display.setSegments(dash);
    delay(1000);
    return;
  }

  // 5V -- R_FIXED -- A0 -- PTC -- GND
  float rPtc = R_FIXED * v / (VCC - v);
  float tEst = T1 + (rPtc - R1) * (T2 - T1) / (R2 - R1);

  int tInt = (int)(tEst + (tEst >= 0 ? 0.5f : -0.5f)); // округление

  Serial.print("ADC="); Serial.print(adc, 1);
  Serial.print("  R=");  Serial.print(rPtc, 2); Serial.print(" Ом");
  Serial.print("  T~");  Serial.print(tEst, 1);
  Serial.print(" C  ("); Serial.print(tInt); Serial.println(")");

  display.showNumberDec(tInt, false); // температура на TM1637

  delay(500);
}
