#ifndef morse_h
#define morse_h

#include <Arduino.h>

class morse {
  
  public:
    morse(int letter, int length, int code[]);
    int getLetter();
    int getLength();
    int* getCode();

  private:
    int _letter;
    int _length;
    int* _code;
};

#endif