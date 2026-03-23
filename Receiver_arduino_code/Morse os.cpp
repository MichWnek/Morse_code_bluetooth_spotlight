#include "Morse os.h"
#define DOT 150
#define LINE 750


Morse::Morse(){
  translated = 0;
  sizeoftranslated= 0;
}

int Morse::translate(char in){
  int char_nr = 0;
  if((int)in < 140 && in > 100){
    char_nr = (int)in - 100;
  }else if(in < 172 && in > 140){
    char_nr = (int)in - 140;  
  }else{
    return 0;
  }

  int sizeoftransalted = sizeof(code[char_nr]);
  translated = new char [sizeoftranslated];
  for(int i=0; i<sizeoftranslated; i++){
    translated[i] = code[char_nr][i];
  }
  return 1; 
}

int  Morse::check_buffer(SoftwareSerial* buff){
  char msg;
  Commstocheck = buff;
  int bytes = buff->available();
  if(bytes){
    while(buff->available()){
      msg = buff->read();
      translate(msg);
    }
  }else{
    return 0;
  }
  return 1;
}

int  Morse::check_buffer(){
  char msg;
  int bytes = Commstocheck->available();
  if(bytes){
    while(Commstocheck->available()){
      msg = Commstocheck->read();
      translate(msg);
    }
  }else{
    return 0;
  }
  return 1;
}

int Morse::tell_msg(char*src,int lgth){
  for(int i=0; i<lgth; i++){
    if(src[i] == 1){
      runtime = millis();
      digitalWrite(lampa,HIGH);
      while(millis()<runtime+DOT){
       check_buffer(); 
      }
      digitalWrite(lampa,LOW);
    }else if(src[i] == 2){
      digitalWrite(lampa,HIGH);
      while(millis()<runtime+LINE){
       check_buffer(); 
      }
      digitalWrite(lampa,LOW);
    }
  }
}



  



  
