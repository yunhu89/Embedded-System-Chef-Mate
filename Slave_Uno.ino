#include "HX711.h"
#include <SPI.h>

#define DOUT_PIN  3
#define CLK_PIN   2
#define SET_BUTTON_PIN 4

#define CALIBRATION_FACTOR -11000.0

HX711 scale;

volatile int weightBuffer = 0;
volatile bool tareReq = false;
volatile bool buttonPressed = false;   // 마스터에게 알려줄 버튼 이벤트

void setup() {
  Serial.begin(9600);

  scale.begin(DOUT_PIN, CLK_PIN, 64);
  scale.set_scale(CALIBRATION_FACTOR);
  scale.tare();

  pinMode(MISO, OUTPUT);

  // 셋 버튼 입력
  pinMode(SET_BUTTON_PIN, INPUT_PULLUP);

  SPCR |= _BV(SPE);
  SPI.attachInterrupt();
}

ISR (SPI_STC_vect) {
  byte c = SPDR;

  // 마스터가 요청한 문자에 따라 동작
  if (buttonPressed) {
    // 버튼 눌림을 알려주는 특별 응답
    SPDR = 'B';
    buttonPressed = false;
  }
  else if (c == 'R') {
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
  // 셋 버튼 감지 (낮아지면 눌림)
  if (digitalRead(SET_BUTTON_PIN) == LOW) {

    // 바운싱 방지
    delay(40);
    if (digitalRead(SET_BUTTON_PIN) == LOW) {
      
      scale.tare();         // 영점 잡기
      noInterrupts();
      weightBuffer = 0;     // 즉시 마스터 디스플레이 0 표시 가능
      buttonPressed = true; // SPI 응답 시 'B' 보내기
      interrupts();

      // 버튼에서 손 뗄 때까지 대기 (중복 방지)
      while (digitalRead(SET_BUTTON_PIN) == LOW);
      delay(40);
    }
  }

  // 평상시 무게 측정
  const int samples = 10;

  if (scale.is_ready()) {
    float w = scale.get_units(samples);
    if (w < 0) w = 0.0;

    noInterrupts();
    weightBuffer = (int)(w * 100.0);  // 0.01g 단위
    interrupts();
  }

  // 마스터 요청으로 영점잡기
  if (tareReq) {
    scale.tare();
    tareReq = false;

    noInterrupts();
    weightBuffer = 0;
    interrupts();
  }
}
