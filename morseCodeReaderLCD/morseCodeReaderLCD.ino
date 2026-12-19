/*
  LiquidCrystal Library - Hello World

 Demonstrates the use a 16x2 LCD display.  The LiquidCrystal
 library works with all LCD displays that are compatible with the
 Hitachi HD44780 driver. There are many of them out there, and you
 can usually tell them by the 16-pin interface.

 This sketch prints "Hello World!" to the LCD
 and shows the time.

  The circuit:
 * LCD RS pin to digital pin 12
 * LCD Enable pin to digital pin 11
 * LCD D4 pin to digital pin 5
 * LCD D5 pin to digital pin 4
 * LCD D6 pin to digital pin 3
 * LCD D7 pin to digital pin 2
 * LCD R/W pin to ground
 * LCD VSS pin to ground
 * LCD VCC pin to 5V
 * 10K resistor:
 * ends to +5V and ground
 * wiper to LCD VO pin (pin 3)

 Library originally added 18 Apr 2008
 by David A. Mellis
 library modified 5 Jul 2009
 by Limor Fried (http://www.ladyada.net)
 example added 9 Jul 2009
 by Tom Igoe
 modified 22 Nov 2010
 by Tom Igoe
 modified 7 Nov 2016
 by Arturo Guadalupi

 This example code is in the public domain.

 https://docs.arduino.cc/learn/electronics/lcd-displays

*/

// include the library code:
#include <LiquidCrystal.h>
#include "disp.h"
#include "morse.h"

// initialize the library by associating any needed LCD interface pin
// with the arduino pin number it is connected to
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2, button = 8, clr = 9, del = 6, spacebar = 7;

int codeA[] = {0, 1};
int codeB[] = {1, 0, 0, 0};
int codeC[] = {1, 0, 1, 0};
int codeD[] = {1, 0, 0};
int codeE[] = {0};
int codeF[] = {0, 0, 1, 0};
int codeG[] = {1, 1, 0};
int codeH[] = {0, 0, 0, 0};
int codeI[] = {0, 0};
int codeJ[] = {0, 1, 1, 1};
int codeK[] = {1, 0, 1};
int codeL[] = {0, 1, 0, 0};
int codeM[] = {1, 1};
int codeN[] = {1, 0};
int codeO[] = {1, 1, 1};
int codeP[] = {0, 1, 1, 0};
int codeQ[] = {1, 1, 0, 1};
int codeR[] = {0, 1, 0};
int codeS[] = {0, 0, 0};
int codeT[] = {1};
int codeU[] = {0, 0, 1};
int codeV[] = {0, 0, 0, 1};
int codeW[] = {0, 1, 1};
int codeX[] = {1, 0, 0, 1};
int codeY[] = {1, 0, 1, 1};
int codeZ[] = {1, 1, 0, 0};

morse mA(0, 2, codeA);
morse mB(1, 4, codeB);
morse mC(2, 4, codeC);
morse mD(3, 3, codeD);
morse mE(4, 1, codeE);
morse mF(5, 4, codeF);
morse mG(6, 3, codeG);
morse mH(7, 4, codeH);
morse mI(8, 2, codeI);
morse mJ(9, 4, codeJ);
morse mK(10, 3, codeK);
morse mL(11, 4, codeL);
morse mM(12, 2, codeM);
morse mN(13, 2, codeN);
morse mO(14, 3, codeO);
morse mP(15, 4, codeP);
morse mQ(16, 4, codeQ);
morse mR(17, 3, codeR);
morse mS(18, 3, codeS);
morse mT(19, 1, codeT);
morse mU(20, 3, codeU);
morse mV(21, 4, codeV);
morse mW(22, 3, codeW);
morse mX(23, 4, codeX);
morse mY1(24, 4, codeY);
morse mZ(25, 4, codeZ);

String alphabet[] = {"A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z", "0"};
morse mCodes[] = {mA, mB, mC, mD, mE, mF, mG, mH, mI, mJ, mL, mM, mN, mO, mP, mQ, mR, mS, mT, mU, mV, mW, mX, mY1, mZ};
int userCode[] = {0, 0, 0, 0};

int counter = 0;
int spaceCount = 0;
int spaceLength = 10;
int uCodeLength = 0;
int val = 0;
int lcdCol = 0;
int lcdRow = 0;
int mCodesLength = sizeof(mCodes) / sizeof(mCodes[0]);
int alphabetLength = sizeof(alphabet) / sizeof(alphabet[0]);
int decodedLetter;
bool decoded = false;

LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

void setup() {

  pinMode(button, INPUT_PULLUP);
  pinMode(del, INPUT_PULLUP);
  pinMode(spacebar, INPUT_PULLUP);
  pinMode(clr, INPUT_PULLUP);

  lcd.begin(16, 2);
  lcd.cursor();
  lcd.home();
}

void loop() {
  reader();
  lcdChecks();
}

int but() {
  if (digitalRead(button) == 0) {
    return 1; 
  } else {
    return 0;
  }
}

void lcdChecks() {
  enterCheck();
  manualClearCheck();
  checkForSpace();
  deleteLetterCheck();
}
void enterCheck() {
  if (lcdCol == 16) {
    if (lcdRow == 1) {
      lcd.clear();
      lcd.home();
    } else {
      lcdRow ++;
      lcdCol = 0;
      lcd.setCursor(lcdCol, lcdRow);
    }
  }
}

void manualClearCheck() {
  if (digitalRead(clr) == LOW) {
    lcd.clear();
    lcd.home();
    lcdCol = 0;
    lcdRow = 0;
  }
}

void checkForSpace() {
  if (digitalRead(spacebar) == LOW) {
    lcd.print(" ");
    lcdCol ++;
    delay(150);
  }
}

void deleteLetterCheck() {
  if (digitalRead(del) == LOW) {
    if (lcdCol == 0) {
      delay(150);
    } else {
      lcdCol --;
      lcd.setCursor(lcdCol, lcdRow);
      lcd.print(" ");
      lcd.setCursor(lcdCol, lcdRow);
      delay(150);
    }
  }
}

int reader() {
  checkForOutOfBounds();
  if (but() == 0) {
    if (!decoded) {
      spaceCount ++;
      if (spaceCount > 4) {
        decodedLetter = compareCodes(userCode);
        lcd.print(alphabet[decodedLetter]);
        lcdCol ++;
        decoded = true;
        uCodeLength = 0;
        clearUserCode();
      }
    }
  }
  if (but() == 1) {
    decoded = false;
    spaceCount = 0;
    counter ++;
  } else {
    if (counter >= 3) {
      Serial.println("dash");
      checkForOutOfBounds();
      userCode[uCodeLength] = 1;
      uCodeLength++;
      counter = 0;
      spaceCount = -20;
      return 1;
    } else if (counter < 3 && counter != 0) {
      Serial.println("dot");
      checkForOutOfBounds();
      userCode[uCodeLength] = 0;
      uCodeLength++;
      spaceCount = -20;
      counter = 0;
      return 0;
    }
  }
  delay(100);
}

void clearUserCode () {
  for (int i = 0; i < 4; i++) {
    userCode[i] = 0;
  }
  uCodeLength = 0;
}

void checkForOutOfBounds() {
  if (uCodeLength >= 5) {
    clearUserCode();
  }
}

int compareCodes(int uCode[]) {
  for (int i = 0; i < mCodesLength; i++) {
    if (mCodes[i].getLength() == uCodeLength) {
      for (int j = 0; j<uCodeLength; j++) {
        int* mCodeTemp = mCodes[i].getCode();
        if (mCodeTemp[j] == uCode[j]) {
          if (j == uCodeLength-1) {
            return mCodes[i].getLetter();
          }
          continue;
        } else {
          break;
        }
      }
    }
  }
  return alphabetLength-1;
}