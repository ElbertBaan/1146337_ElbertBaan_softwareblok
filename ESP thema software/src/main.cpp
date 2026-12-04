#include <Arduino.h>
#include <SPI.h>

#define SS_PIN   5
#define SCK_PIN  18
#define MISO_PIN 19
#define MOSI_PIN 23

SPISettings settings(100000, MSBFIRST, SPI_MODE0);

void setup() {
    Serial.begin(115200);
    SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);
    pinMode(SS_PIN, OUTPUT);
    digitalWrite(SS_PIN, HIGH); 
}
void loop() {
    SPI.beginTransaction(settings);
    digitalWrite(SS_PIN, LOW);
    delay(10); 

        byte startByte = SPI.transfer(0x00);
        byte Byte_een = SPI.transfer(0x00);
        byte Bytetwee= SPI.transfer(0x00);
        byte Bytedrie = SPI.transfer(0x00);
        byte Bytevier = SPI.transfer(0x00);

        byte gekregenBytes[4] = {Byte_een, Bytetwee, Bytedrie, Bytevier};
            digitalWrite(SS_PIN, HIGH);
            SPI.endTransaction();

if (startByte == 0xAA) {
    float spanning;
     memcpy(&spanning, gekregenBytes, 4);

     Serial.print(" | Spanning: ");
     Serial.print(spanning);
     Serial.println(" V |");
     
     }

    else {
    Serial.println("startbyte ontvangen: 0x");
     Serial.println(startByte, HEX);

    }

delay(333);
}