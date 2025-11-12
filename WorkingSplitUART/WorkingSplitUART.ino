#include <HardwareSerial.h>
HardwareSerial MySerial(0);

#define RCSPLIT_PACKET_HEADER    0x55
#define RCSPLIT_PACKET_CMD_CTRL  0x01
#define RCSPLIT_PACKET_TAIL      0xaa

void setup() {
  Serial.begin(9600);
  MySerial.begin(115200, SERIAL_8N1,  RX, TX);
  // put your setup code here, to run once:

}

void loop() {
  uint8_t buffer[5];

  // Send command 0x03 ("ON")
  runcamSplitSendCommand(0x02, buffer);
  MySerial.write(buffer, 5);
  Serial.println("ON");
  delay(5000);

  while (MySerial.available()) {
    Serial.println(MySerial.read(), HEX); // Print in HEX
  }

  // Send command 0x04 ("OFF")
  runcamSplitSendCommand(0x02, buffer);
  MySerial.write(buffer, 5);
  Serial.println("OFF");
  delay(5000);

  while (MySerial.available()) {
    Serial.println(MySerial.read(), HEX);
  }
}

static uint8_t crc8HighFirst(uint8_t *ptr, uint8_t len)
{
    uint8_t crc = 0x00;
    while (len--) {
        crc ^= *ptr++;
        for (unsigned i = 8; i > 0; --i) {
            if (crc & 0x80)
                crc = (crc << 1) ^ 0x31;
            else
                crc = (crc << 1);
        }
    }
    return (crc);
}


void runcamSplitSendCommand(uint8_t argument, uint8_t *uart_buffer)
{
    uint8_t crc = 0;

    uart_buffer[0] = RCSPLIT_PACKET_HEADER;
    uart_buffer[1] = RCSPLIT_PACKET_CMD_CTRL;
    uart_buffer[2] = argument;
    uart_buffer[3] = RCSPLIT_PACKET_TAIL;

    crc = crc8HighFirst(uart_buffer, 4);

    uart_buffer[3] = crc;
    uart_buffer[4] = RCSPLIT_PACKET_TAIL;
}

uint8_t crc8_dvb_s2(uint8_t crc, unsigned char a)
{
    crc ^= a;
    for (int ii = 0; ii < 8; ++ii) {
        if (crc & 0x80) {
            crc = (crc << 1) ^ 0xD5;
        } else {
            crc = crc << 1;
        }
    }

    return crc;
}
