#include <SoftwareSerial.h>

// 사용자 정의 통신 핀 설정
#define RX_PIN 2
#define TX_PIN 3

// 가상 시리얼 포트 생성
SoftwareSerial mySerial(RX_PIN, TX_PIN); // (RX, TX)

#define BUZZER_PIN 5 // 부저 핀 (예: 5번)

void setup() {
  Serial.begin(9600);    // PC 디버깅용
  mySerial.begin(9600);  // 송신부와 통신용
  
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  // 가상 시리얼 포트로 들어온 데이터가 있는지 확인
  if (mySerial.available() > 0) {
    char receivedChar = mySerial.read();

    if (receivedChar == '1') {
      digitalWrite(BUZZER_PIN, HIGH); // 부저 켜기
      Serial.println("Received: 1 -> Buzzer ON");
    } 
    else if (receivedChar == '0') {
      digitalWrite(BUZZER_PIN, LOW);  // 부저 끄기
      Serial.println("Received: 0 -> Buzzer OFF");
    }
  }
}