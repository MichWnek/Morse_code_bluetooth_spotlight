#include "Morse os.h"
SoftwareSerial Comms(PD6,PD7);
Morse translator;

void setup() {
  // put your setup code here, to run once:
  Comms.begin(9600);
  pinMode(lampa,OUTPUT);
  digitalWrite(lampa,LOW);
}

void loop() {
  // put your main code here, to run repeatedly:
  translator.runtime = millis();
  translator.check_buffer(&Comms);
  translator.tell_msg(translator.translated, translator.sizeoftranslated);
 
}
