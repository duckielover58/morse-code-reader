#include "morse.h"

morse::morse(int letter, int length, int code[]) {
  _letter = letter;
  _length = length;
  _code = code;
}

int morse::getLetter() {
  return _letter;
}

int morse::getLength() {
  return _length;
}

int* morse::getCode() {
  return _code;
}