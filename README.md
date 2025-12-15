# 👨‍🍳 Chef Mate (스마트 쿠킹 스케일 & 레시피 어시스턴트)

> **"요리에 즐거움을 더하다"**
> 스마트폰 없이 요리에만 집중할 수 있게 돕는 1인 가구/자취생 맞춤형 스마트 조리 보조 디바이스

![Arduino](https://img.shields.io/badge/Hardware-Arduino_Uno_x4-00979D?style=flat-square&logo=arduino)
![Language](https://img.shields.io/badge/Language-C++-00599C?style=flat-square&logo=c%2B%2B)
![Communication](https://img.shields.io/badge/Communication-SPI_&_UART-orange?style=flat-square)

## ⚠️ 프로젝트 제약 사항 및 개발 환경 (Constraints)

본 프로젝트는 **'임베디드 시스템 기초'** 교과목 프로젝트로, 다음과 같은 하드웨어적 제약 사항을 준수하여 개발되었습니다.

1.  **순수 아두이노(ATmega328P) 활용:** 라즈베리 파이, ESP32 등 고성능 MCU 사용을 배제하고 오직 **Arduino Uno** 보드만을 활용해야 함.
2.  **웹 서버 통신 제한:** Wi-Fi, Bluetooth 등 외부 네트워크/웹 서버 통신을 허용하지 않음.

**💡 해결 방안: 분산 처리 시스템 (Distributed Processing)**
단일 아두이노의 핀 부족 및 연산 부하 문제를 해결하기 위해 **총 4개의 아두이노 우노**를 사용하여 기능을 모듈화하였으며, **SPI**와 **UART** 통신 프로토콜을 직접 구현하여 MCU 간 유기적인 데이터 처리 시스템을 구축하였습니다.

---

## 📖 프로젝트 개요 (Overview)

**Chef Mate**는 요리에 익숙하지 않은 자취생과 1인 가구를 위해 개발되었습니다. 배달 음식 의존도를 낮추고, 조리 중 스마트폰을 만지며 발생하는 위생 문제와 복잡한 계량의 어려움을 해결하는 것이 목표입니다.

### 💡 주요 기능 (Key Features)
* **Phone-Free 레시피 가이드:** 스마트폰 없이 LCD 화면을 통해 단계별 조리법을 안내.
* **정밀 계량 시스템:** 로드셀(Load Cell) 센서를 통해 실시간 재료 무게 측정 및 표시.
* **기울기 경고 시스템:** 조리 환경의 수평이 맞지 않을 경우 즉각적인 부저 알림.
* **Tare (영점) 기능:** 용기 무게를 제외하고 재료만의 무게를 측정하는 기능.

---

## 🛠 시스템 아키텍처 (System Architecture)

시스템은 기능별로 역할을 분담한 4개의 아두이노로 구성되어 있습니다.

### 1. 무게 측정 및 디스플레이 모듈 (SPI 통신)
* **통신 방식:** SPI (Serial Peripheral Interface)
* **Master (Main Logic):** 사용자 입력을 처리하고 LCD에 레시피 및 무게 정보를 출력합니다.
* **Slave (Sensor Unit):** 로드셀(HX711) 데이터를 읽어 무게 값을 정밀하게 변환 후 Master로 전송합니다.

### 2. 수평 감지 및 알림 모듈 (UART 통신)
* **통신 방식:** UART (SoftwareSerial)
* **Sender (Tilt Unit):** 기울기 센서 값을 실시간 모니터링하여 이상 감지 시 신호를 송신합니다.
* **Receiver (Alert Unit):** 신호를 수신하면 즉시 부저(Buzzer)를 울려 사용자에게 경고합니다.

---

## 🚀 향후 개선 계획 (Future Roadmap)

현재 버전은 아두이노의 기본 하드웨어 제약 내에서 영문 텍스트 기반의 인터페이스를 제공하고 있습니다. 추후 기능을 확장한다면 다음과 같은 UI/UX 개선을 목표로 하고 있습니다.

* **한글 지원 (Korean Language Support):**
    * 기존 2004 Character LCD를 **OLED** 또는 **Graphic LCD**로 교체.
    * `u8g2` 라이브러리를 활용하여 한글 폰트를 비트맵 방식으로 렌더링, 직관적인 레시피 안내 제공.
* **그래픽 인터페이스 강화:**
    * 단순 텍스트 수치가 아닌, 게이지(Gauge)나 그래프 형태의 그래픽 요소를 추가하여 무게 및 진행 상황을 시각화.
    * 사용자 친화적인 아이콘 및 애니메이션 효과 적용.

---

## 🔌 회로 구성 및 핀맵 (Hardware & Pinmap)

### 1. SPI 통신 그룹 (Weight & Display)

**Slave (무게 측정)**
* **Load Cell (HX711):** `DOUT` → D3, `CLK` → D2
* **Set Button (Tare):** D4 (Input Pull-up)
* **SPI Pins:** `MISO` → D12, `MOSI` → D11, `SCK` → D13, `SS` → D10

**Master (메인 로직 & LCD)**
* **LCD (I2C 2004):** `SDA` → A4, `SCL` → A5
* **SPI Pins:** Slave와 1:1 매핑 연결

### 2. UART 통신 그룹 (Tilt & Alert)

**Sender (기울기 감지)**
* **Tilt Sensor:** D4
* **SoftwareSerial:** `RX` → D2, `TX` → D3

**Receiver (부저 알림)**
* **Buzzer:** D5
* **SoftwareSerial:** `RX` → D2, `TX` → D3

---

## 💻 소스 코드 설명 (Code Description)

### 📡 SPI 통신 구현 (Weight System)
마스터가 무게 데이터를 요청('R')하면 슬레이브는 측정된 무게 값을 상위/하위 바이트로 나누어 전송합니다. 'Set' 버튼을 누르면 인터럽트가 발생하여 영점(Tare)을 잡고 이를 마스터에게 알립니다.

```cpp
// Slave Code Snippet (SPI Interrupt Routine)
ISR (SPI_STC_vect) {
  byte c = SPDR;
  if (c == 'R') { // Read request from Master
    SPDR = highByte(weightBuffer);
  } else if (c == 'T') { // Tare request
    tareReq = true;
  } else {
    SPDR = lowByte(weightBuffer);
  }
}
```

### 📡 UART 통신 구현 (Tilt System)
기울기 센서가 기울어짐(HIGH)을 감지하면 시리얼 통신으로 문자 '1'을 전송하고, 수신부에서는 이를 파싱하여 부저를 제어합니다.

```cpp
// Sender Code Snippet
if (tiltState == HIGH) {
    mySerial.write('1'); // Send Alert Signal
}

// Receiver Code Snippet
if (mySerial.available() > 0) {
    char receivedChar = mySerial.read();
    if (receivedChar == '1') digitalWrite(BUZZER_PIN, HIGH);
}
```
