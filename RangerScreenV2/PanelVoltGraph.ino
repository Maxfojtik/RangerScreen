
void putToDisplay(float avg)
{
  float min = 8;
  float max = 15;
  byte displayHeight = 31;
  if(avg<min)
  {
    avg = min;
  }
  if(avg>max)
  {
    avg = max;
  }
  byte toArray = (byte)((avg-min)/(max-min)*displayHeight);
  for(int i = numGraphPix-1; i > 0; i--)
  {
    voltGraph[i] = voltGraph[i-1];
//    Serial.print(voltGraph[i]);
//    Serial.print("\t");
  }
  //Serial.println();
  voltGraph[0] = toArray;
}
void drawVoltageGraph(U8G2 display)
{
  display.setDrawColor(1);
  for(int i = 0; i < numGraphPix; i++)
  {
    if(voltGraph[i]!=64)
    {
      display.drawPixel(numGraphPix-i, 31-voltGraph[i]);
    }
  }
  //volts = millis()%1000/50.0;
  String str =  String(volts, 2);
  display.setCursor(5, 31);
  display.setFont(u8g2_font_profont12_tf);
  display.print(str.c_str());
  if(volts<10)
  {
    display.setCursor(30, 31);
    display.setFont(u8g2_font_profont10_tf);
    display.print("v");
  }
  else
  {
    display.setCursor(36, 31);
    display.setFont(u8g2_font_profont10_tf);
    display.print("v");
  }
}