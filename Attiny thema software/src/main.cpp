#include <string.h>
#include <Arduino.h>
#include "SPIslave.h"
#define potmeter A2

// De eerste byte is de startbyte (0xAA).
// De overige vier bytes bevatten straks de gemeten spanning.
byte pakket[5] = {0xAA, 0, 0, 0, 0};

// Deze functie wordt aangeroepen wanneer de SPI-slave gegevens moet versturen.
void mijnFunctie(){
    // Verstuur alle vijf bytes van het pakket een voor een via SPI.
    for (int i = 0; i < 5; i++) {
       SPIslave.transfer(pakket[i]);
    }
}
void setup() {
    pinMode(potmeter, INPUT);
    SPIslave.begin(mijnFunctie);
}

void loop() {

    float waarde = analogRead(potmeter) * (3.3 / 1023.0);
    // Kopieer de float-waarde naar vier bytes in het pakket.
    memcpy(&pakket[1], &waarde, sizeof(float));
    delay(67);
}
