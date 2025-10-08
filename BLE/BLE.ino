#include "BluetoothSerial.h"

// #define RXD2 16
// #define TXD2 17 

String device_name = "ESP32";
uint8_t data = 0;
uint8_t array_data[9] = {0};
uint8_t cnt = 0;

// Check if Bluetooth is available
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to and enable it
#endif

// Check Serial Port Profile
#if !defined(CONFIG_BT_SPP_ENABLED)
#error Serial Port Profile for Bluetooth is not available or not enabled. It is only available for the ESP32 chip.
#endif

BluetoothSerial SerialBT;

uint8_t search_cmd(uint8_t cmd);
uint8_t reset_speed(uint8_t speed);


void setup() {
  pinMode(2, OUTPUT);
  Serial.begin(921600);
  SerialBT.begin(device_name);
  delay(10);
  Serial.updateBaudRate(115200);
}

void loop() {
  if (Serial.available()) {
    SerialBT.write(Serial.read());
  }
  
  if (SerialBT.available()) {
    data = SerialBT.read();
    Serial.write(data);

    cnt += search_cmd(0x02);
    if(cnt == 3){
      reset_speed(array_data[2]);
      cnt = 0;
    }

    if(search_cmd(0x42))
  }
}
//==============================================================
uint8_t search_cmd(uint8_t cmd) {
  for(uint8_t i = 8; i > 0; i--) {
    array_data[i] = array_data[i-1];
  }
  array_data[0] = data;

  if(array_data[8] == 0xaf && array_data[7] == 0x55 && array_data[6] == 0xfa && array_data[4] == cmd) {
    return 1;
  }
  else {
    return 0;
  }
}

uint8_t reset_speed(uint8_t speed) {
  Serial.flush();
  if(speed == 0x07) {
    digitalWrite(2, LOW);
    Serial.updateBaudRate(115200);
  }
  else if(speed == 0x08) {
    digitalWrite(2, HIGH);
    Serial.updateBaudRate(230400);
  }
  else if(speed == 0x09) {
    digitalWrite(2, HIGH);
    Serial.updateBaudRate(460800);
  }
  else if(speed == 0x0a) {
    digitalWrite(2, HIGH);
    Serial.updateBaudRate(921600);
  }
  else {
    return 0;
  }

  return 1;
}

