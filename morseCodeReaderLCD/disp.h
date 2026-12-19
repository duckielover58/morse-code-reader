#ifndef disp_h
#define disp_h

#include <Arduino.h>

class disp {

  public:
    disp (int a1, int b1, int c1, int d1, int e1, int f1, int g1);
    void letter();

  private:
    int _a1;
    int _b1;
    int _c1;
    int _d1;
    int _e1;
    int _f1;
    int _g1;

};

#endif

