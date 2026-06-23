/*
*******************************************************************************
* Copyright (c) 2021 by M5Stack
* Tyler Gangestad
* Lab4.1
* Date: 2026/6/22
* tgangestad93142@uat,edu
*******************************************************************************
*/
#include <M5Core2.h>

float accX = 0.0F;
float accY = 0.0F;
float accZ = 0.0F;

float gyroX = 0.0F;
float gyroY = 0.0F;
float gyroZ = 0.0F;

float pitch = 0.0F;
float roll  = 0.0F;
float yaw   = 0.0F;
//Angles if screen faced up with buttions facing south
//X = Left and Right
//Y = foward and backwards
//Z = Up and down
float maxX = 0.0F;
float maxY = 0.0F;
float maxZ = 0.0F;
float accMag;
float AccMagMax;

void setup() {
    M5.begin();
    M5.IMU.Init();
    M5.Lcd.fillScreen(BLACK);
    M5.Lcd.setTextColor(GREEN,BLACK);
    M5.Lcd.setTextSize(2);
}

void loop() {
    M5.IMU.getGyroData(&gyroX, &gyroY, &gyroZ);
    M5.IMU.getAccelData(&accX, &accY,  &accZ);
    M5.IMU.getAhrsData(&pitch, &roll,  &yaw);

    if (accX >= maxX){
      maxX = accX;
      }
    if (accY >= maxY){
      maxY = accY;
      }
    if (accZ >= maxZ){
      maxZ = accZ;
      }
  accMag = sqrt(sq(accX)+sq(accY)+sq(accZ));
    if (accMag >= AccMagMax){
      AccMagMax = accMag;
      }

  //If left bution press Sets max to 0.
  M5.update();
  if (M5.BtnA.wasReleased() || M5.BtnA.pressedFor(1000,200)){
    maxX = 0.0F;
    maxY = 0.0F;
    maxZ = 0.0F;
    AccMagMax = 0.0F;
    }
  if (accX >= 2.5F){
    int i = 0;
    while (i < 5) {
      i += 1;
    M5.Lcd.fillScreen(RED);
    delay(250);
    M5.Lcd.fillScreen(WHITE);
    delay(250);
    }
    M5.Lcd.fillScreen(BLACK);
  }

    M5.Lcd.setCursor(0, 20);
    M5.Lcd.printf("gyroX,  gyroY, gyroZ");
    M5.Lcd.setCursor(0, 42);
    M5.Lcd.printf("%6.2f %6.2f%6.2f o/s", gyroX, gyroY, gyroZ);
    M5.Lcd.setCursor(0, 70);
    M5.Lcd.printf("accX,   accY,  accZ");
    M5.Lcd.setCursor(0, 92);
    M5.Lcd.printf("%5.2f  %5.2f  %5.2f G", accX, accY, accZ);
    M5.Lcd.setCursor(0, 120);
    M5.Lcd.printf("pitch,  roll,  yaw");
    M5.Lcd.setCursor(0, 142);
    M5.Lcd.printf("%5.2f  %5.2f  %5.2f deg", pitch, roll, yaw);
    M5.Lcd.setCursor(0, 170);    
    M5.Lcd.printf("MaxX,  MaxY, MaxZ, MaxAcc");
    M5.Lcd.setCursor(0, 192);
    M5.Lcd.printf("%5.2f  %5.2f  %5.2f  %5.2f",maxX, maxY, maxZ, AccMagMax);

    delay(10);
}
