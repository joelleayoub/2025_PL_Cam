#include <Arduino.h>
#include <Wire.h>

#include "2024_C_AV_INTRANET/intranet_commands.h"

#define DEBUG

#define CAMERA_SERIAL     Serial1

#define AVIONIC_I2C       Wire  // Wire or Wire1 ?

#define MY_I2C_ADDRESS    AV_NET_ADDR_CAM_SEP  // TODO change the address here ! should be in platformio.ini -D ADDRESS

int tensionPin = A0;

// ================== I2C communication variables =================
volatile uint8_t received_buff[4];
volatile uint8_t received_cmd = 0;
volatile float resp_val_float = 0.0;
volatile uint32_t resp_val_int = 0x00;
volatile bool is_resp_int = false;

// ================= I2C event handlers =================
void receiveEvent(int numBytes) {
    Serial.println("Call back receiveEvent");
    for (int i = 0; i < 4; ++i)
        received_buff[i] = 0;
    int bytesRead = 0;

    if (numBytes >= 1) {
        if (AVIONIC_I2C.available()) {
            received_cmd = AVIONIC_I2C.read();
            bytesRead++;
        }

#ifdef DEBUG
        Serial.print("Received I2C command, nb bytes:");
        Serial.println(numBytes);
        Serial.print("(receiveEvent) Received command: ");
        Serial.println(received_cmd);
#endif

        if (numBytes == 1)
            return;

        for (int i = 0; i < 4 && bytesRead < numBytes && AVIONIC_I2C.available(); ++i) {
            received_buff[i] = AVIONIC_I2C.read();
            bytesRead++;
        }

#ifdef DEBUG
        Serial.print("Received I2C bytes: 0x");
        for (int i = 0; i < 4; ++i) {
            Serial.print(received_buff[i], HEX);
            if (i < 3)
                Serial.print(", ");
        }
// Serial.println();
#endif

        // Set responseValue according to command, but do not write here
        switch (received_cmd) {
            case AV_NET_CAM_RECORDING: {
                Serial.println("receiveEvent: AV_NET_CAM_RECORDING");
                break;
            }
            case AV_NET_CAM_POWER: {
                Serial.println("receiveEvent: AV_NET_CAM_POWER");
                break;
            }
        }
        // Serial.println("End of command processing");
        // AVIONIC_I2C.flush(); // Ensure all data is sent
    }
}

void requestEvent() {
    Serial.println("Call back requestEvent");
    if (AVIONIC_I2C.available()) {
        received_cmd = AVIONIC_I2C.read();  // Read the command
        switch (received_cmd) {
            case AV_NET_CAM_RECORDING: {
                Serial.println("requestEvent: AV_NET_CAM_RECORDING");
                break;
            }
            case AV_NET_CAM_POWER: {
                Serial.println("requestEvent: AV_NET_CAM_POWER");
                break;
            }
        }
    }
}

void setup() {
    // put your setup code here, to run once:
    Serial.begin(9600);
    // CAMERA_SERIAL.begin(9600);
    // pinMode(A0, OUTPUT);

    // I2C with Raspberry Pi (use default AVIONIC_I2C)
    AVIONIC_I2C.begin(MY_I2C_ADDRESS);    // Set as I2C slave
    AVIONIC_I2C.onReceive(receiveEvent);  // Register receive handler
    AVIONIC_I2C.onRequest(requestEvent);  // Register request handler
}

void loop() {
    // put your main code here, to run repeatedly:
    // Serial.println("Hello Joker");
    // delay(1000);
    if (CAMERA_SERIAL.available()) {
        Serial.write(CAMERA_SERIAL.read());
    }

    // uint16_t tensionValue = analogRead(tensionPin);
    // // Serial.printf("Tension %hu\n");
    // Serial.println("Tension  " + String(tensionValue));

    // if (tensionValue <= 1000)
    // {
    //   Serial.println("Camera Off");
    // }
    // else if (tensionPin > 0.300 & tensionPin <= 0.375)
    // {
    //   Serial.println("Camera not Recording");
    // }
    // else
    // {
    //   Serial.println("Camera Recording");
    // }

    Serial.println("[" + String(millis()) + "] Ready to receive I2C command");

    // digitalWrite(A0, HIGH);
    // delay(3000);
    //   digitalWrite(A0, LOW);
    delay(1000);
}