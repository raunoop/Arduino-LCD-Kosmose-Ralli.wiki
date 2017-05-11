///>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

// Paint example specifically for the TFTLCD breakout board.
// If using the Arduino shield, use the tftpaint_shield.pde sketch instead!
// DOES NOT CURRENTLY WORK ON ARDUINO LEONARDO

// Modified for SPFD5408 Library by Joao Lopes
// Version 0.9.2 - Rotation for Mega

// *** SPFD5408 change -- Begin
#include <SPFD5408_Adafruit_GFX.h>    // Core graphics library
#include <SPFD5408_Adafruit_TFTLCD.h> // Hardware-specific library
#include <SPFD5408_TouchScreen.h>
// *** SPFD5408 change -- End
#include <stdio.h>      /* printf, scanf, puts, NULL */
#include <stdlib.h> 

#include <SD.h>

//#if defined(__SAM3X8E__)
//    #undef __FlashStringHelper::F(string_literal)
//    #define F(string_literal) string_literal
//#endif

// When using the BREAKOUT BOARD only, use these 8 data lines to the LCD:
// For the Arduino Uno, Duemilanove, Diecimila, etc.:
//   D0 connects to digital pin 8  (Notice these are
//   D1 connects to digital pin 9   NOT in order!)
//   D2 connects to digital pin 2
//   D3 connects to digital pin 3
//   D4 connects to digital pin 4
//   D5 connects to digital pin 5
//   D6 connects to digital pin 6
//   D7 connects to digital pin 7


#define BUFFPIXEL 20

#define YP A1  // must be an analog pin, use "An" notation!
#define XM A2  // must be an analog pin, use "An" notation!
#define YM 5   // can be a digital pin             ////////////////////   algselt oli 7, touch ei töötanud!!!
#define XP 6   // can be a digital pin

// Original values
//#define TS_MINX 150
//#define TS_MINY 120
//#define TS_MAXX 920
//#define TS_MAXY 940

// Calibrate values, sain kui kasutasin calibrate koodi, muutub punkti täpsus:::::::::
#define TS_MINX 130  //////////////peaks olema korras, alumine äär//////////////////////////////////////
#define TS_MINY 120  ///////////////////////////////////////////////////////////////////////////
#define TS_MAXX 920  /////////////korras, ülemine äär////////////////////////////////////
#define TS_MAXY 920  ///////////////////////////////////////////////////////////////////////////

// For better pressure precision, we need to know the resistance
// between X+ and X- Use any multimeter to read it
// For the one we're using, its 300 ohms across the X plate

TouchScreen ts = TouchScreen(XP, YP, XM, YM, 100);

#define LCD_CS A3
#define LCD_CD A2
#define LCD_WR A1
#define LCD_RD A0
// optional
#define LCD_RESET A4

#define SD_CS 10

// Assign human-readable names to some common 16-bit GREEN values:
#define	BLACK   0x0000
#define	BLUE    0x001F
#define	RED     0xF800
#define	GREEN   0x07E0
#define CYAN    0x07FF
#define MAGENTA 0xF81F
#define YELLOW  0xFFE0
#define WHITE   0xFFFF

Adafruit_TFTLCD tft(LCD_CS, LCD_CD, LCD_WR, LCD_RD, LCD_RESET);

#define BOXSIZE 40
#define PENRADIUS 3


#define MINPRESSURE 1
#define MAXPRESSURE 1000

#define RUUDULAIUS 40
#define PLAYERRUUDULAIUS 30
#define MOVEPIXEL 2
#define KUUBIKUIDKOKKU 6
#define PLAYERMOVEPIXEL 5

int oldGREEN, currentGREEN;

int analogPin = 5;
double button = 0;
int kontroller = 0;
File myFile;

int muutuja = 0;
void startMenu() {
  tft.fillScreen(BLACK);
  //bmpDraw("woof.bmp", 0, 0);
  
  tft.setCursor (20, 30);
  tft.setTextSize (4);
  tft.setTextColor(GREEN);
  tft.println("Start ");
  tft.setTextSize (4.5);
  tft.setTextColor(RED);
  tft.setCursor (80, 85);
  tft.println("Game");

 // tft.setCursor (100, 30);

  tft.drawRect (20, 180, 200, 60, WHITE);
  tft.setCursor (32, 200);
  tft.setTextSize (3);
  tft.setTextColor(WHITE);
  tft.println("Scoreboard");
  
  tft.drawRect (20, 250, 200, 60, WHITE);
  tft.setCursor (65, 265);
  tft.setTextSize (4);
  tft.setTextColor(WHITE);
  tft.println("START");

  bool vajutatudStart = false;
  bool vajutatudScoreboard = false;

  TSPoint p;
  
  do {
    p= ts.getPoint(); 
  
    pinMode(XM, OUTPUT); //Pins configures again for TFT control
    pinMode(YP, OUTPUT);
    
    if (p.z > MINPRESSURE && p.z < MAXPRESSURE && p.y > 600 && p.y < 780) {
      vajutatudScoreboard = true;
    } 
    if (p.z > MINPRESSURE && p.z < MAXPRESSURE && p.y > 800 && p.y < 900){
      vajutatudStart = true;
    }
  } while(vajutatudScoreboard == false && vajutatudStart == false);

  if (vajutatudScoreboard) {
    scoreBoard();
  }
  else {
    sliderOrButton();
  }
  
}

void scoreBoard(){
  
  tft.fillScreen(BLACK);
  tft.setCursor (30, 20);
  tft.setTextSize (3);
  tft.setTextColor(GREEN);
  tft.println("Scoreboard");
  int i = 60;
  int c = 30;
  // re-open the file for reading:
  myFile = SD.open("uusScore.txt");
  tft.setTextSize (2);
  tft.setTextColor(WHITE);
  if (myFile) {
    while (myFile.available()) {
      tft.setCursor (c, i);
      char asd = char(myFile.read());
      
      if (asd == '\n'){
        i += 20;
        c = 30;
      } else {
        c += 13;
        tft.print(asd);
      }    
    }
    // close the file:
    myFile.close();
  } else {
    // if the file didn't open, print an error:
    Serial.println("error opening test.txt");
  }

  tft.drawRect (20, 250, 200, 60, WHITE);
  tft.setCursor (75, 265);
  tft.setTextSize (4);
  tft.setTextColor(WHITE);
  tft.println("Back");
  
  bool vajutatudBack = false;

  TSPoint p;
  
  do {
    p= ts.getPoint(); 
  
    pinMode(XM, OUTPUT); //Pins configures again for TFT control
    pinMode(YP, OUTPUT);
    
    if (p.z > MINPRESSURE && p.z < MAXPRESSURE && p.y > 800 && p.y < 900){
      vajutatudBack = true;
    }
  } while(vajutatudBack == false);

  if (vajutatudBack) {
    startMenu();
  }
}

void setup(void) {
  
  Serial.begin(9600);
  
  tft.reset();
  
  tft.begin(0x9341); // SDFP5408
  
  SD.begin(SD_CS);
  //Serial.println("asdasd!");
  startMenu();
  
}

void liigu (int x, int y, int color) {
    tft.fillRect(x, y + RUUDULAIUS, RUUDULAIUS, MOVEPIXEL, color);
    tft.fillRect(x, y, RUUDULAIUS, MOVEPIXEL, BLACK);
  }

void liiguP (int x, int y) {

    tft.fillRect(x + 17, y + 6, PLAYERMOVEPIXEL, 8, BLUE);
    
    tft.fillRect(x + 17, y , PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x + 19, y + 2, PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x + 21, y + 4, PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x + 23, y + 6, PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x + 25, y + 8, PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x + 27, y + 10, PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x + 29, y + 12, PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x + 30, y + 14, PLAYERMOVEPIXEL, 5, WHITE);
    tft.fillRect(x + 22, y + 19, PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x + 24, y + 21, PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x + 26, y + 23, PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x + 28, y + 25, PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x + 30, y + 27, PLAYERMOVEPIXEL, 3, WHITE);
    tft.fillRect(x + 13, y + 6, PLAYERMOVEPIXEL, 8, WHITE);

    tft.fillRect(x + 11, y + 30, PLAYERMOVEPIXEL, 10, YELLOW);
    tft.fillRect(x + 23, y + 30, PLAYERMOVEPIXEL, 10, YELLOW);

    tft.fillRect(x + 13, y, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x + 11, y + 2, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x + 9, y + 4, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x + 7, y + 6, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x + 5, y + 8, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x + 3, y + 10, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x + 1, y + 12, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x, y + 14, PLAYERMOVEPIXEL, 5, BLACK);
    tft.fillRect(x + 8, y + 19, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x + 6, y + 21, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x + 4, y + 23, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x + 2, y + 25, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x, y + 27, PLAYERMOVEPIXEL, 3, BLACK);

    tft.fillRect(x + 7, y + 30, PLAYERMOVEPIXEL, 10, BLACK);
    tft.fillRect(x + 19, y + 30, PLAYERMOVEPIXEL, 10, BLACK);

  }



void liiguV (int x, int y) {
    tft.fillRect(x + 13 - PLAYERMOVEPIXEL, y + 6, PLAYERMOVEPIXEL, 8, BLUE);
  
    tft.fillRect(x + 13 - PLAYERMOVEPIXEL, y , PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x + 11 - PLAYERMOVEPIXEL, y + 2 , PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x + 9 - PLAYERMOVEPIXEL, y + 4 , PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x + 7 - PLAYERMOVEPIXEL, y + 6, PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x + 5 - PLAYERMOVEPIXEL, y + 8 , PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x + 3 - PLAYERMOVEPIXEL, y + 10, PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x + 1 - PLAYERMOVEPIXEL, y + 12, PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x - PLAYERMOVEPIXEL, y + 14 , PLAYERMOVEPIXEL, 5, WHITE);
    tft.fillRect(x + 8 - PLAYERMOVEPIXEL, y + 19, PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x + 6 - PLAYERMOVEPIXEL, y + 21, PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x + 4 - PLAYERMOVEPIXEL, y + 23, PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x + 2 - PLAYERMOVEPIXEL, y + 25, PLAYERMOVEPIXEL, 2, WHITE);
    tft.fillRect(x - PLAYERMOVEPIXEL, y + 27 , PLAYERMOVEPIXEL, 3, WHITE);
    tft.fillRect(x + 17 - PLAYERMOVEPIXEL, y + 6 , PLAYERMOVEPIXEL, 8, WHITE);
    
    tft.fillRect(x + 7 - PLAYERMOVEPIXEL, y + 30, PLAYERMOVEPIXEL, 10, YELLOW);
    tft.fillRect(x + 19 - PLAYERMOVEPIXEL, y + 30, PLAYERMOVEPIXEL, 10, YELLOW);

    tft.fillRect(x + 17 - PLAYERMOVEPIXEL, y , PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x + 19 - PLAYERMOVEPIXEL, y + 2, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x + 21 - PLAYERMOVEPIXEL, y + 4, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x + 23 - PLAYERMOVEPIXEL, y + 6, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x + 25 - PLAYERMOVEPIXEL, y + 8, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x + 27 - PLAYERMOVEPIXEL, y + 10, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x + 29 - PLAYERMOVEPIXEL, y + 12, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x + 30 - PLAYERMOVEPIXEL, y + 14, PLAYERMOVEPIXEL, 5, BLACK);
    tft.fillRect(x + 22 - PLAYERMOVEPIXEL, y + 19, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x + 24 - PLAYERMOVEPIXEL, y + 21, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x + 26 - PLAYERMOVEPIXEL, y + 23, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x + 28 - PLAYERMOVEPIXEL, y + 25, PLAYERMOVEPIXEL, 2, BLACK);
    tft.fillRect(x + 30 - PLAYERMOVEPIXEL, y + 27, PLAYERMOVEPIXEL, 3, BLACK);

    tft.fillRect(x + 11 - PLAYERMOVEPIXEL, y + 30, PLAYERMOVEPIXEL, 10, BLACK);
    tft.fillRect(x + 23 - PLAYERMOVEPIXEL, y + 30, PLAYERMOVEPIXEL, 10, BLACK);

    /*
    tft.fillRect(x  + 12 - PLAYERMOVEPIXEL, y , PLAYERMOVEPIXEL, 12, color);
    tft.fillRect(x - PLAYERMOVEPIXEL, y + 12, PLAYERMOVEPIXEL, PLAYERRUUDULAIUS - 12, color);
    tft.fillRect(x  + 18 - PLAYERMOVEPIXEL, y, PLAYERMOVEPIXEL, 12, BLACK);
    tft.fillRect(x  + PLAYERRUUDULAIUS  - PLAYERMOVEPIXEL, y + 12, PLAYERMOVEPIXEL, PLAYERRUUDULAIUS - 12, BLACK);
    */
  }
  
/*
void liiguP (int x, int y, int color) {
    tft.fillRect(x + PLAYERRUUDULAIUS, y , PLAYERMOVEPIXEL, PLAYERRUUDULAIUS, color);
    tft.fillRect(x, y, PLAYERMOVEPIXEL, PLAYERRUUDULAIUS, BLACK);
  }

void liiguV (int x, int y, int color) {
    tft.fillRect(x  - PLAYERMOVEPIXEL, y , PLAYERMOVEPIXEL, PLAYERRUUDULAIUS, color);
    tft.fillRect(x  + PLAYERRUUDULAIUS - PLAYERMOVEPIXEL, y, PLAYERMOVEPIXEL, PLAYERRUUDULAIUS, BLACK);
  }
*/

//void liigu2 (int x, int y, int color) {
//    tft.drawFastHLine(x,y + RUUDULAIUS,RUUDULAIUS,color);
//    tft.drawFastHLine(x,y,RUUDULAIUS,BLACK);
//  }

boolean kasElemOnListis (int *X, int randX, int *Y, int randY) {
  int i;
  for (i = 0; i < KUUBIKUIDKOKKU; i++){
    if (X[i] == randX && Y[i] == randY) {
      return true;
    }
  }
  return false;
}

void loop() 

{
  
  srand(2); //4 tuleb wall... pseudorandom
  unsigned long start, t;
  int           x1, y1, x2, y2,
                w = tft.width(),
                h = tft.height(),
                n, i, i2,
                cx = tft.width()  / 2,
                cy = tft.height() / 2;;

  int varvid[4] = {BLUE, GREEN, YELLOW, RED};
  
  int X[KUUBIKUIDKOKKU];
  int Y[KUUBIKUIDKOKKU];
  int kuubikuVarvid[KUUBIKUIDKOKKU] = { RED, RED, RED, RED, GREEN, BLUE};
  int mituHalli = 4;
  int randX;
  int randY;
  int playerX = 105;
  int playerY = 280;
  int score = 0;

  for (i = 0; i < KUUBIKUIDKOKKU; i++) {
    do {
      randX = RUUDULAIUS + (rand() % 3) * (RUUDULAIUS + 20);
      if (i < mituHalli) randY = -RUUDULAIUS - (rand() % 3) * 4 * RUUDULAIUS;
      else randY = -RUUDULAIUS - (rand() % 6) * 2 * RUUDULAIUS;
    } while (kasElemOnListis(X, randX, Y, randY));
    X[i] = randX;
    Y[i] = randY;
  }
    
    //kuubikuVarvid[i] = varvid[rand() % 4];
  
  tft.fillScreen(BLACK);
  tft.fillRect(playerX,playerY,30,30,WHITE);
  
  tft.setCursor (205, 10);
  tft.setTextSize (1);
  tft.setTextColor(WHITE);
  tft.print(score);
  boolean gameOver = false;
  while (!gameOver){
    //TSPoint p;
    button = analogRead(analogPin);
    Serial.println(button);

    for (i = 0; i < KUUBIKUIDKOKKU; i++) {

///////////////////////////////////////////////////////////////////////////////////
      
      if (kontroller == 2) {
       if (button !=0 && button != 1) {
         if ((button)/850*120 + 45 < playerX - 2.5 ){
          if (muutuja == 0){
            muutuja = PLAYERMOVEPIXEL - 1;
            if (playerX >= 45){
              liiguV(playerX, playerY);
              playerX -= PLAYERMOVEPIXEL;
            }
          }
          else {
            muutuja -= 1;
          }
        }

        else if (((button)/850)*120 + 45 > playerX + 2.5){
          if (button != 0 && button != 1)
          if (muutuja == 0){
            muutuja = PLAYERMOVEPIXEL - 1;
            if (playerX <= 165){
              liiguP(playerX, playerY);
              playerX += PLAYERMOVEPIXEL;
            }
          }
          else {
            muutuja -= 1;
          }
        }
      }
    }



/////////////////////////////////////////////////////////////////////////////////

      
      if (kontroller == 1) {
        if (button > 900 && button < 1040){
          if (muutuja == 0){
            muutuja = PLAYERMOVEPIXEL - 1;
            if (playerX >= 50){
              liiguV(playerX, playerY);
              playerX -= PLAYERMOVEPIXEL;
            }
          }
          else {
            muutuja -= 1;
          }
        }
        else if (button < 10 && button > 1){
          if (muutuja == 0){
            muutuja = PLAYERMOVEPIXEL - 1;
            if (playerX <= 165){
              liiguP(playerX, playerY);
              playerX += PLAYERMOVEPIXEL;
            }
          }
          else {
            muutuja -= 1;
          }
        } 
      }
      if((abs(((Y[i] + RUUDULAIUS/2)) - ((playerY + PLAYERRUUDULAIUS/2))) <= ((PLAYERRUUDULAIUS + RUUDULAIUS)/2)) && (abs(((X[i] + RUUDULAIUS/2)) - ((playerX + PLAYERRUUDULAIUS/2))) <= ((PLAYERRUUDULAIUS + RUUDULAIUS)/2))){
        if (kuubikuVarvid[i] == RED){
          //game over
          tft.setCursor (60, 90);
          tft.setTextSize (5);
          tft.setTextColor(WHITE);
          tft.println("Game");
          tft.setTextSize (5);
          tft.setTextColor(WHITE);
          tft.setCursor (60, 155);
          tft.println("Over");
          waitOneTouch();
  
          gameOver = true;
        }
        if (kuubikuVarvid[i] == BLUE){
        
          score += 25;
          tft.fillRect(205, 10, 40, 40, BLACK);
          tft.setCursor (205, 10);
          tft.setTextSize (1);
          tft.setTextColor(WHITE);
          tft.print(score);
          
          tft.fillRect(X[i],Y[i],40,40,BLACK);
          Y[i] += -480;
          do {
            randX = RUUDULAIUS + (rand() % 3)*(RUUDULAIUS+20);
          }while (kasElemOnListis(X, randX,Y,Y[i]));
          X[i] = randX;
        }
        if (kuubikuVarvid[i] == GREEN){
          score += 50;
          tft.fillRect(205, 10, 40, 40, BLACK);
          tft.setCursor (205, 10);
          tft.setTextSize (1);
          tft.setTextColor(WHITE);
          tft.print(score);
          tft.fillRect(X[i],Y[i],40,40,BLACK);
          Y[i] += -480;
          do {
            randX = RUUDULAIUS + (rand() % 3)*(RUUDULAIUS+20);
          } while (kasElemOnListis(X, randX,Y,Y[i]));
          X[i] = randX;
        }
      }
      liigu(X[i], Y[i], kuubikuVarvid[i]);
      Y[i] += MOVEPIXEL;
      delay(1);
    }
    for (i = 0; i < KUUBIKUIDKOKKU; i++) {
      if (Y[i] >= w + 2*RUUDULAIUS) {
        if (i < mituHalli) {
          n = 0;
          do {
            if (n<10) randY = -4*RUUDULAIUS;
            else randY = -4*RUUDULAIUS - (rand() % 3)*4*RUUDULAIUS;
            randX = RUUDULAIUS + (rand() % 3)*(RUUDULAIUS+20);
            ++n;
          } while(kasElemOnListis(X, randX,Y,randY));
        }
        else {
          do {
            randY = -4*RUUDULAIUS - (rand() % 2)*2*RUUDULAIUS;
            randX = RUUDULAIUS + (rand() % 3)*(RUUDULAIUS+20);
          } while (kasElemOnListis(X, randX,Y,randY));
        }
      X[i] = randX;
      Y[i] = randY;
      }
    }
  }

  vahepealne(score);
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////

void vahepealne(int score){
   drawBorder();    ////------------------koood on lõpus
  
  // Alguse screen //////////////////////////////////////////////////////////////////////
  
  tft.setCursor (20, 30);
  tft.setTextSize (4);
  tft.setTextColor(RED);
  tft.println("Game");
  tft.setTextSize (4);
  tft.setTextColor(RED);
  tft.setCursor (80, 85);
  tft.println("Over");
  tft.setTextSize (2);
  tft.setTextColor(WHITE);
  tft.setCursor (60, 135);
  tft.print("Score: ");
  tft.print(score);
  
  tft.drawRect (20, 180, 200, 60, WHITE);
  tft.setCursor (65, 200);
  tft.setTextSize (2);
  tft.setTextColor(WHITE);
  tft.println("SAVE SCORE");
  
  tft.drawRect (20, 250, 200, 60, WHITE);
  tft.setCursor (52, 270);
  tft.setTextSize (2);
  tft.setTextColor(WHITE);
  tft.println("BACK TO MENU");

  // Wait touch ////////// kood lõpus----------------------------
  bool vajutatudScore = false;
  bool vajutatudBack = false;

  TSPoint p;
  
  do {
    p= ts.getPoint(); 
  
    pinMode(XM, OUTPUT); //Pins configures again for TFT control
    pinMode(YP, OUTPUT);
    
    if (p.z > MINPRESSURE && p.z < MAXPRESSURE && p.y > 600 && p.y < 780) {
      Serial.println("asdasd");
      vajutatudScore = true;
    } 
    if (p.z > MINPRESSURE && p.z < MAXPRESSURE && p.y > 800 && p.y < 900){
      vajutatudBack = true;
    }
  } while(vajutatudScore == false && vajutatudBack == false);

  if (vajutatudScore) {
    scorePage(score);
  }
  else {
    startMenu();
  }
 
}

void sliderOrButton(){
   drawBorder();    ////------------------koood on lõpus
  
  // Alguse screen //////////////////////////////////////////////////////////////////////
  
  tft.setCursor (20, 30);
  tft.setTextSize (4);
  tft.setTextColor(RED);
  tft.println("Vali");
  tft.setTextSize (3);
  tft.setTextColor(RED);
  tft.setCursor (40, 85);
  tft.println("Kontroller");
  
  tft.drawRect (20, 180, 200, 60, WHITE);
  tft.setCursor (90, 200);
  tft.setTextSize (2);
  tft.setTextColor(WHITE);
  tft.println("NUPUD");
  
  tft.drawRect (20, 250, 200, 60, WHITE);
  tft.setCursor (82, 270);
  tft.setTextSize (2);
  tft.setTextColor(WHITE);
  tft.println("LIUGUR");

  // Wait touch ////////// kood lõpus----------------------------
  bool vajutatudScore = false;
  bool vajutatudBack = false;

  TSPoint p;
  
  do {
    p= ts.getPoint(); 
  
    pinMode(XM, OUTPUT); //Pins configures again for TFT control
    pinMode(YP, OUTPUT);
    
    if (p.z > MINPRESSURE && p.z < MAXPRESSURE && p.y > 600 && p.y < 780) {
      Serial.println("asdasd");
      vajutatudScore = true;
    } 
    if (p.z > MINPRESSURE && p.z < MAXPRESSURE && p.y > 800 && p.y < 900){
      vajutatudBack = true;
    }
  } while(vajutatudScore == false && vajutatudBack == false);

  if (vajutatudScore) {
    kontroller = 1;
    tft.setCursor (110, 140);
    tft.setTextSize (3);
    tft.setTextColor(WHITE);
    tft.println("3..");
    delay(1000);
    tft.setCursor (110, 140);
    tft.setTextSize (3);
    tft.setTextColor(BLACK);
    tft.println("3..");
    tft.setCursor (110, 140);
    tft.setTextSize (3);
    tft.setTextColor(WHITE);
    tft.println("2..");
    delay(1000);
    tft.setCursor (110, 140);
    tft.setTextSize (3);
    tft.setTextColor(BLACK);
    tft.println("2..");
    tft.setCursor (110, 140);
    tft.setTextSize (3);
    tft.setTextColor(WHITE);
    tft.println("1..");
    delay(1000);
    tft.setCursor (110, 140);
    tft.setTextSize (3);
    tft.setTextColor(BLACK);
    tft.println("1..");
    tft.setCursor (80, 140);
    tft.setTextSize (3);
    tft.setTextColor(WHITE);
    tft.println("START!");
    delay(1000);
    loop();
  }
  else {
    kontroller = 2;
    tft.setCursor (110, 140);
    tft.setTextSize (3);
    tft.setTextColor(WHITE);
    tft.println("3..");
    delay(1000);
    tft.setCursor (110, 140);
    tft.setTextSize (3);
    tft.setTextColor(BLACK);
    tft.println("3..");
    tft.setCursor (110, 140);
    tft.setTextSize (3);
    tft.setTextColor(WHITE);
    tft.println("2..");
    delay(1000);
    tft.setCursor (110, 140);
    tft.setTextSize (3);
    tft.setTextColor(BLACK);
    tft.println("2..");
    tft.setCursor (110, 140);
    tft.setTextSize (3);
    tft.setTextColor(WHITE);
    tft.println("1..");
    delay(1000);
    tft.setCursor (110, 140);
    tft.setTextSize (3);
    tft.setTextColor(BLACK);
    tft.println("1..");
    tft.setCursor (80, 140);
    tft.setTextSize (3);
    tft.setTextColor(WHITE);
    tft.println("START!");
    delay(1000);
    loop();
  }
}

void scorePage (int score) {
  String letters = "abcdefghijklmnopqrstuvwxyz";
  
  tft.fillScreen(BLACK);
  tft.setCursor (30, 20);
  tft.setTextSize (3.9);
  tft.setTextColor(GREEN);
  tft.println("Save Score");

  tft.drawRect (20, 90, 200, 2, WHITE);
  
  tft.setTextSize (2.5);
  tft.setTextColor(WHITE);
  int h = 100;
  int w = 0;
  for (int i = 0; i < 26; i++) {
    if(i >= 13){
      h = 130;
      w = (i-13)*15;
    } else {
      w = i*15;
    }
    tft.setCursor (25 + w, h);
    tft.println(letters[i]);
  }

  tft.setCursor (60, 155);
  tft.setTextSize (2);
  tft.setTextColor(GREEN);
  tft.print("Score: ");
  tft.print(score);
  
  tft.drawRect (20, 180, 200, 60, RED);
  tft.setCursor (75, 195);
  tft.setTextSize (4);
  tft.setTextColor(RED);
  tft.println("SAVE");
  
  tft.drawRect (20, 250, 200, 60, WHITE);
  tft.setCursor (65, 265);
  tft.setTextSize (4);
  tft.setTextColor(WHITE);
  tft.println("ENTER");
  
  bool vajutatudSave = false;
  bool vajutatudEnter = false;
  String nimi = "";
  TSPoint p;
  int count = 0;
  int hhh = 100;
  int www = 0;
  int ind = 40;
  int piir = 0;
  tft.setTextSize (2.5);
  tft.setTextColor(RED);
  tft.setCursor (25, hhh);
  tft.println(letters[count]);
  
  do {

    button = analogRead(analogPin);
    tft.setTextSize (2.5);
    if (button > 900 && button < 1010){
      if (count == 0){
        tft.setTextColor(WHITE);
        tft.setCursor (25, hhh);
        tft.println(letters[count]);
        www = 1;
        count = 26;
        hhh = 130;
      }
      if (count == 13) {
        tft.setTextColor(WHITE);
        tft.setCursor (25, 130);
        tft.println(letters[count]);

        www = 0;
        hhh = 100;
      }
      count -= 1;
      tft.setTextColor(RED);
      tft.setCursor (25 + count*15 - www*(11*15+30), hhh);
      tft.println(letters[count]);
      if(count != 12){
        tft.setTextColor(WHITE);
        tft.setCursor (25 + (count + 1)*15- www*(11*15+30), hhh);
        tft.println(letters[count + 1]);
      }
      delay(200);
    }
    if (button < 600 && button > 500){
      if (count == 12){
        tft.setTextColor(WHITE);
        tft.setCursor (25 + (count)*15, hhh);
        tft.println(letters[count]);
        www = 1;
        hhh = 130;
      }
      if (count == 25) {
        tft.setTextColor(WHITE);
        tft.setCursor (25 + 12*15, hhh);
        tft.println(letters[count]);
        count = -1;
        www = 0;
        hhh = 100;
      }
      count += 1;
      tft.setTextColor(RED);
      tft.setCursor (25 + count*15 - www*(11*15+30), hhh);
      tft.println(letters[count]);
      if(count != 13){
        tft.setTextColor(WHITE);
        tft.setCursor (25 + (count - 1)*15- www*(11*15+30), hhh);
        tft.println(letters[count - 1]);
      }
      delay(200);
    }
    
    p= ts.getPoint(); 
  
    pinMode(XM, OUTPUT); //Pins configures again for TFT control
    pinMode(YP, OUTPUT);
    
    if (p.z > MINPRESSURE && p.z < MAXPRESSURE && p.y > 600 && p.y < 780) {
      if(nimi != ""){
        vajutatudSave = true;
      } 
    } 
    if (p.z > MINPRESSURE && p.z < MAXPRESSURE && p.y > 800 && p.y < 900){
      if(piir != 8){
        tft.drawRect (20, 180, 200, 60, GREEN);
        tft.setCursor (75, 195);
        tft.setTextSize (4);
        tft.setTextColor(GREEN);
        tft.println("SAVE");
        
        tft.setCursor (ind, 63);
        tft.setTextSize (3);
        tft.setTextColor(WHITE);
        tft.println(letters[count]);
        nimi += letters[count];
        delay(400);
        ind += 20;
        piir += 1;
      } else {
          tft.drawRect (20, 250, 200, 60, RED);
          tft.setCursor (65, 265);
          tft.setTextSize (4);
          tft.setTextColor(RED);
          tft.println("ENTER");
      }
    }
  } while(vajutatudSave == false && vajutatudEnter == false);

  if (vajutatudSave) {
    myFile = SD.open("uusScore.txt", FILE_WRITE);
  
    if (myFile) {
      myFile.println(nimi + ":" + score);
      myFile.close();
    } else {
      Serial.println("error opening test.txt");
    }
    startMenu();
  } 
}

TSPoint waitOneTouch() {

  
  TSPoint p;
  button = analogRead(analogPin);
  do {
    p= ts.getPoint(); 
  
    pinMode(XM, OUTPUT); //Pins configures again for TFT control
    pinMode(YP, OUTPUT);
  
  } while((p.z < MINPRESSURE )|| (p.z > MAXPRESSURE));

  return p;
}

void drawBorder () {

  // Joone joonistamine taustale

  uint16_t width = tft.width() - 1;
  uint16_t height = tft.height() - 1;
  uint8_t border = 5;

  tft.fillScreen(BLACK);    
  tft.fillRect(20, 120, 200, 2, GREEN);  
  
}

void bmpDraw(char *filename, int x, int y) {

  File     bmpFile;
  int      bmpWidth, bmpHeight;   // W+H in pixels
  uint8_t  bmpDepth;              // Bit depth (currently must be 24)
  uint32_t bmpImageoffset;        // Start of image data in file
  uint32_t rowSize;               // Not always = bmpWidth; may have padding
  uint8_t  sdbuffer[3*BUFFPIXEL]; // pixel in buffer (R+G+B per pixel)
  uint16_t lcdbuffer[BUFFPIXEL];  // pixel out buffer (16-bit per pixel)
  uint8_t  buffidx = sizeof(sdbuffer); // Current position in sdbuffer
  boolean  goodBmp = false;       // Set to true on valid header parse
  boolean  flip    = true;        // BMP is stored bottom-to-top
  int      w, h, row, col;
  uint8_t  r, g, b;
  uint32_t pos = 0, startTime = millis();
  uint8_t  lcdidx = 0;
  boolean  first = true;

  if((x >= tft.width()) || (y >= tft.height())) return;

  Serial.println();
  progmemPrint(PSTR("Loading image '"));
  Serial.print(filename);
  Serial.println('\'');
  // Open requested file on SD card
  if ((bmpFile = SD.open(filename)) == NULL) {
    progmemPrintln(PSTR("File not found"));
    return;
  }

  // Parse BMP header
  if(read16(bmpFile) == 0x4D42) { // BMP signature
    progmemPrint(PSTR("File size: ")); Serial.println(read32(bmpFile));
    (void)read32(bmpFile); // Read & ignore creator bytes
    bmpImageoffset = read32(bmpFile); // Start of image data
    progmemPrint(PSTR("Image Offset: ")); Serial.println(bmpImageoffset, DEC);
    // Read DIB header
    progmemPrint(PSTR("Header size: ")); Serial.println(read32(bmpFile));
    bmpWidth  = read32(bmpFile);
    bmpHeight = read32(bmpFile);
    if(read16(bmpFile) == 1) { // # planes -- must be '1'
      bmpDepth = read16(bmpFile); // bits per pixel
      progmemPrint(PSTR("Bit Depth: ")); Serial.println(bmpDepth);
      if((bmpDepth == 24) && (read32(bmpFile) == 0)) { // 0 = uncompressed

        goodBmp = true; // Supported BMP format -- proceed!
        progmemPrint(PSTR("Image size: "));
        Serial.print(bmpWidth);
        Serial.print('x');
        Serial.println(bmpHeight);

        // BMP rows are padded (if needed) to 4-byte boundary
        rowSize = (bmpWidth * 3 + 3) & ~3;

        // If bmpHeight is negative, image is in top-down order.
        // This is not canon but has been observed in the wild.
        if(bmpHeight < 0) {
          bmpHeight = -bmpHeight;
          flip      = false;
        }

        // Crop area to be loaded
        w = bmpWidth;
        h = bmpHeight;
        if((x+w-1) >= tft.width())  w = tft.width()  - x;
        if((y+h-1) >= tft.height()) h = tft.height() - y;

        // Set TFT address window to clipped image bounds
        tft.setAddrWindow(x, y, x+w-1, y+h-1);

        for (row=0; row<h; row++) { // For each scanline...
          // Seek to start of scan line.  It might seem labor-
          // intensive to be doing this on every line, but this
          // method covers a lot of gritty details like cropping
          // and scanline padding.  Also, the seek only takes
          // place if the file position actually needs to change
          // (avoids a lot of cluster math in SD library).
          if(flip) // Bitmap is stored bottom-to-top order (normal BMP)
            pos = bmpImageoffset + (bmpHeight - 1 - row) * rowSize;
          else     // Bitmap is stored top-to-bottom
            pos = bmpImageoffset + row * rowSize;
          if(bmpFile.position() != pos) { // Need seek?
            bmpFile.seek(pos);
            buffidx = sizeof(sdbuffer); // Force buffer reload
          }

          for (col=0; col<w; col++) { // For each column...
            // Time to read more pixel data?
            if (buffidx >= sizeof(sdbuffer)) { // Indeed
              // Push LCD buffer to the display first
              if(lcdidx > 0) {
                tft.pushColors(lcdbuffer, lcdidx, first);
                lcdidx = 0;
                first  = false;
              }
              bmpFile.read(sdbuffer, sizeof(sdbuffer));
              buffidx = 0; // Set index to beginning
            }

            // Convert pixel from BMP to TFT format
            b = sdbuffer[buffidx++];
            g = sdbuffer[buffidx++];
            r = sdbuffer[buffidx++];
            lcdbuffer[lcdidx++] = tft.color565(r,g,b);
          } // end pixel
        } // end scanline
        // Write any remaining data to LCD
        if(lcdidx > 0) {
          tft.pushColors(lcdbuffer, lcdidx, first);
        } 
        progmemPrint(PSTR("Loaded in "));
        Serial.print(millis() - startTime);
        Serial.println(" ms");
      } // end goodBmp
    }
  }

  bmpFile.close();
  if(!goodBmp) progmemPrintln(PSTR("BMP format not recognized."));
}

uint16_t read16(File f) {
  uint16_t result;
  ((uint8_t *)&result)[0] = f.read(); // LSB
  ((uint8_t *)&result)[1] = f.read(); // MSB
  return result;
}

uint32_t read32(File f) {
  uint32_t result;
  ((uint8_t *)&result)[0] = f.read(); // LSB
  ((uint8_t *)&result)[1] = f.read();
  ((uint8_t *)&result)[2] = f.read();
  ((uint8_t *)&result)[3] = f.read(); // MSB
  return result;
}

void progmemPrint(const char *str) {
  char c;
  while(c = pgm_read_byte(str++)) Serial.print(c);
}

// Same as above, with trailing newline
void progmemPrintln(const char *str) {
  progmemPrint(str);
  Serial.println();
}


