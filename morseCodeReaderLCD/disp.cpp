#include "disp.h"
#include "Arduino.h"



disp::disp(int a1, int b1, int c1, int d1, int e1, int f1, int g1) {
  _a1 = a1;
  _b1 = b1;
  _c1 = c1;
  _d1 = d1;
  _e1 = e1;
  _f1 = f1;
  _g1 = g1;
}



void disp::letter() {

  digitalWrite(2, _a1);
  digitalWrite(3, _b1);
  digitalWrite(4, _c1);
  digitalWrite(5, _d1);
  digitalWrite(7, _e1);
  digitalWrite(8, _f1);
  digitalWrite(9, _g1);

}