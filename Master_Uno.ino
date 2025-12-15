#include "HX711.h"
#include <SPI.h>

#define DOUT_PIN  3
#define CLK_PIN   2
#define CALIBRATION_FACTOR -11000.0   // 감도 높인 새로운 값

HX711 scale;

volatile int weightBuffer = 0;
volatile bool tareReq = false;

void setup() {
  Serial.begin(9600);

  // 게인 64로 변경 → 민감도 증가
  scale.begin(DOUT_PIN, CLK_PIN, 64);  

  scale.set_scale(CALIBRATION_FACTOR);
  scale.tare();

  pinMode(MISO, OUTPUT);
  SPCR |= _BV(SPE);
  SPI.attachInterrupt();
}

ISR (SPI_STC_vect) {
  byte c = SPDR;

  if (c == 'R') {
    SPDR = highByte(weightBuffer);
  }
  else if (c == 'T') {
    tareReq = true;
  }
  else {
    SPDR = lowByte(weightBuffer);
  }
}

void loop() {

  // 이전보다 훨씬 부드럽고 예민한 값 얻기 위해 평균 샘플 수 증가
  const int samples = 10;

  if (scale.is_ready()) {
    float w = scale.get_units(samples);

    if (w < 0) w = 0.0;

    // 0.01g 단위까지 감지하도록 저장 정밀도 증가
    noInterrupts();
    weightBuffer = (int)(w * 100.0);   // 20.56g → 2056
    interrupts();
  }

  if (tareReq) {
    scale.tare();
    tareReq = false;
  }
}
