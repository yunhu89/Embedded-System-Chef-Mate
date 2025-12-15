#include <SoftwareSerial.h>

// 사용자 정의 통신 핀 설정
#define RX_PIN 2
#define TX_PIN 3

// 가상 시리얼 포트 생성 (이름: mySerial)
SoftwareSerial mySerial(RX_PIN, TX_PIN); // (RX, TX) 순서 중요

#define TILT_PIN 4  // 기울기 센서 핀 (예: 4번으로 변경)

void setup() {
  Serial.begin(9600);    // PC와 디버깅용 (시리얼 모니터 확인 가능)
  mySerial.begin(9600);  // 상대 아두이노와 통신용
  
  pinMode(TILT_PIN, INPUT);
}

void loop() {
  int tiltState = digitalRead(TILT_PIN);

  if (tiltState == HIGH) { // 기울어짐 감지 (센서에 따라 다름)
    mySerial.write('1');   // 상대방에게 '1' 전송
    Serial.println("Send: 1 (Tilted)"); // 내 PC 모니터에 출력
  } else {
    mySerial.write('0');   // 상대방에게 '0' 전송
    // Serial.println("Send: 0"); // 너무 많이 출력되면 주석 처리
  }
  
  delay(100);
}