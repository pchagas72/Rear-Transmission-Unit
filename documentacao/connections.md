# Rear Transmission Unit Connections

Main telemetry and datalogging unit — firmware de produto.

> **Fonte de pinagem:** `components/board/include/board_pins.h` (PCB comunicação nacional).  
> Sem GPS local (vem da FCU). UART1 = A7670 via TXS0108. A7670 ainda stub no FW.

## Components and connections

- LoRa (Ebyte E32) — VCC **5 V**
    - M0  => ESP32 GPIO**18**
    - M1  => ESP32 GPIO**5**
    - AUX => ESP32 GPIO**4**
    - RXD => ESP32 GPIO**17** (net `RXLora`, via R8)
    - TXD => ESP32 GPIO**16** (net `TXLora`, via R9)
    - VCC => +5V
    - GND => GND
- GPRS (A7670SA) — via TXS0108 1.8↔3.3
    - 1 (VCC)   => +5V
    - 2 (GND)   => GND
    - 3 (TXD)   => LLC → ESP32 GPIO**32** (net `TXGPRS`)
    - 4 (RXD)   => LLC → ESP32 GPIO**26** (net `RXGPRS`)
    - 5 (3.8EN) => NC
    - 6 (NET)   => NC
    - 7 (DTR)   => NC
- SD (SPI) — VCC **3.3 V**
    - MISO => ESP32 GPIO**19**
    - MOSI => ESP32 GPIO**22**
    - CLK  => ESP32 GPIO**21**
    - CS   => ESP32 GPIO**23**
    - VCC  => +3.3V
    - GND  => GND
- CAN (TJA1050) — VCC **5 V**
    - TXD => ESP32 GPIO**27**
    - RXD => ESP32 GPIO**14**
    - CANH / CANL => barramento
    - S => GND (via R7)
- LEDs
    - D1 (DebugLed)   => ESP32 GPIO**2**
    - D2 (DebugLedSD) => ESP32 GPIO**25**

## Main components and bridges

- Logic Level Converter (TXS0108e / U8)
    - VA => 1.8 V (lado A7670)
    - VB => 3.3 V (lado ESP)
- ESP32 (WROOM-32D / U5)
