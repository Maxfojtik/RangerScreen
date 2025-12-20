void rotatePoint(float* xy, float* origin, float* returnArr, double degrees)
{
  float xold = xy[0];
  float yold = xy[1];
  float xori = origin[0];
  float yori = origin[1];
  float sinval = sin(degrees*0.0174533);//PI/180
  float cosval = cos(degrees*0.0174533);//PI/180
  float xnew = (xold-xori)*cosval-(yold-yori)*sinval+xori;
  float ynew = (xold-xori)*sinval+(yold-yori)*cosval+yori;
  returnArr[0] = xnew;
  returnArr[1] = ynew;
}
void drawRotatedLine(U8G2 display, float* xy1, float* xy2, float* origin, double degrees)
{
  int x1 = 0;
  int y1 = 0;
  int x2 = 0;
  int y2 = 0;
  float ret[] = {0, 0};
  rotatePoint(xy1, origin, ret, degrees);
  x1 = int(ret[0]);
  y1 = int(ret[1]);
  rotatePoint(xy2, origin, ret, degrees);
  x2 = int(ret[0]);
  y2 = int(ret[1]);
  display.drawLine(x1,y1,x2,y2);
}
void drawHeading(U8G2 display, float heading)
{
  float origin[] = {20,16};
  float stemBottom[] = {origin[0], origin[1]+10};//stem bottom
  float stemTop[] = {origin[0], origin[1]-10};//stem top
  drawRotatedLine(display, stemTop, stemBottom, origin, heading);
  //rightSide top covered by stemtop
  float rightBottom[] = {stemTop[0]+5, stemTop[1]+5};//rightSide bottom
  drawRotatedLine(display, stemTop, rightBottom, origin, heading);
  //leftSide top covered by stemtop
  float leftBottom[] = {stemTop[0]-5, stemTop[1]+5};//rightSide bottom
  drawRotatedLine(display, stemTop, leftBottom, origin, heading);
  //display.drawCircle(origin[0], origin[1], 12, U8G2_DRAW_ALL);
}
long lastDrawNoGPS = 0;
int randomGPSNumber = 0;
long timerGPSAnimation = 0;
byte drawRemember = 0;
#define timeGPSAni 3000
void drawSpeed(U8G2 display)
{
  display.setDrawColor(1);
  if(GPSError || millis()-lastGPSComm>5000)
  {
    display.setCursor(15, 24);
    display.setFont(u8g2_font_logisoso16_tf);
    display.print("GPS Error!");
  }
  else if(timeInvalid==0 || millis()-timerGPSAnimation<timeGPSAni || timerGPSAnimation==0)//timeInvalid gets set to -1 when we have a fix, and gets set positive when we loose a fix, so 0 everytime else (which is when we dont have a fix to start)
  {
    if(timeInvalid!=0 && timerGPSAnimation==0)
    {
      timerGPSAnimation = millis();
    }
    if(millis()-lastDrawNoGPS>200)
    {
      lastDrawNoGPS = millis();
      int oldRandom = randomGPSNumber;
      while(oldRandom == randomGPSNumber)
      {
        randomGPSNumber = random(4);
      }
    }
    if(timerGPSAnimation!=0)
    {
//      Serial.print(drawRemember);
//      Serial.print("\t");
//      Serial.print((drawRemember & 1) == 1);
//      Serial.print("\t");
//      Serial.print((drawRemember & 2) == 2);
//      Serial.print("\t");
//      Serial.print((drawRemember & 4) == 4);
//      Serial.print("\t");
//      Serial.println((drawRemember & 8) == 8);
      if(randomGPSNumber==0 || (drawRemember & 1) == 1)
      {
        drawRemember |= 1;
        display.drawDisc(16, 16, 12, U8G2_DRAW_UPPER_RIGHT);
      }
      if(randomGPSNumber==1 || (drawRemember & 2) == 2)
      {
        drawRemember |= 2;
        display.drawDisc(16, 16, 12, U8G2_DRAW_LOWER_LEFT);
      }
      if(randomGPSNumber==2 || (drawRemember & 4) == 4)
      {
        drawRemember |= 4;
        display.drawDisc(16, 16, 12, U8G2_DRAW_LOWER_RIGHT);
      }
      if(randomGPSNumber==3 || (drawRemember & 8) == 8)      
      {
        drawRemember |= 8;
        display.drawDisc(16, 16, 12, U8G2_DRAW_UPPER_LEFT);
      }
      display.setCursor(32, 24);
      display.setFont(u8g2_font_logisoso16_tf);
      //display.print("No GPS Fix");
      display.print("Signal Get");
      for(int i = 0; i < GPSSats && i < 12 && millis()%500>250; i++)
      {
        display.drawDisc(35+i*8, 2, 2);
      }
    }
    else
    {
      if(randomGPSNumber==0)
      {
        display.drawDisc(16, 16, 12, U8G2_DRAW_UPPER_RIGHT);
      }
      else if(randomGPSNumber==1)
      {
        display.drawDisc(16, 16, 12, U8G2_DRAW_LOWER_LEFT);
      }
      else if(randomGPSNumber==2)
      {
        display.drawDisc(16, 16, 12, U8G2_DRAW_LOWER_RIGHT);
      }
      else
      {
        display.drawDisc(16, 16, 12, U8G2_DRAW_UPPER_LEFT);
      }
      display.setCursor(32, 24);
      display.setFont(u8g2_font_logisoso16_tf);
      display.print("No GPS Fix");
      for(int i = 0; i < GPSSats && i < 12; i++)
      {
        display.drawDisc(35+i*8, 2, 2);
      }
    }
  }
  else
  {
    float mySpeed = speedMPH;
    //mySpeed = (millis()/100)%19;
    if(mySpeed<1)
    {
      mySpeed = 0;
    }
    if(mySpeed>99)
    {
      mySpeed = 99;
    }
    String str =  String(mySpeed,0);
    if(mySpeed<10)
    {
      display.setCursor(28, 31);
      display.setFont(u8g2_font_logisoso28_tf);
      display.print(str.c_str());
      display.setCursor(70, 31);
      display.setFont(u8g2_font_logisoso16_tf);
      display.print("MPH");
    }
    else
    {
      display.setCursor(35, 31);
      display.setFont(u8g2_font_logisoso28_tf);
      display.print(str.c_str());
      display.setCursor(77, 31);
      display.setFont(u8g2_font_logisoso16_tf);
      display.print("MPH");
    }
    //Serial.println(heading);
    if(heading>0)
    {
      drawHeading(display, heading);
    }
  }
  //drawHeading(display, (millis()/10)%360);
}