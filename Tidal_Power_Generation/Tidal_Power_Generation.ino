#include <LiquidCrystal.h>
LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

const int gate1aPin = 8;
const int gate1bPin = 9;
const int gate1Pin = 10;
const int gate2aPin = 12;
const int gate2bPin = 13;
const int gate2Pin = 11;

const int BuzPin = 14;
const int g1flootPin = A1;
const int g2flootPin = A2;
const int voltageSensorPin = A3;



 int BuzState = 1;
 int g1flootState = 1;
 int g2flootState = 1;

float vOUT = 0.0;
float vIN = 0.0;
float R1 = 30000.0;
float R2 = 7500.0;
int value = 0;
int flag=0;
int flag1=0;
int SPEED = 120;
int ZERO = 0;

void gateloweropen();
void gateupperopen();
void gatelowerclose();
void gateupperclose();

 void setup(){
    pinMode(gate1aPin, OUTPUT);
    pinMode(gate1bPin, OUTPUT);
    pinMode(gate1Pin, OUTPUT);
    pinMode(gate2aPin, OUTPUT);
    pinMode(gate2bPin, OUTPUT);
    pinMode(gate2Pin, OUTPUT);
     pinMode(BuzPin, OUTPUT);
    pinMode(g1flootPin, INPUT);
    pinMode(g2flootPin, INPUT);
pinMode(voltageSensorPin, INPUT);
 digitalWrite(BuzPin, HIGH);
      Serial.begin(9600);
  lcd.begin(16, 2);
 
  lcd.clear();
  lcd.setCursor(0,0); 
  lcd.print("     Tidal      ");  
  lcd.setCursor(0,1);  
  lcd.print("Power Generation");
  delay(4000);
gatelowerclose();
gateupperclose();
  delay(2000);
 }

 void loop()
{
int g1flootState = digitalRead(g1flootPin);
int g2flootState = digitalRead(g2flootPin);
  value = analogRead(voltageSensorPin);
  vOUT = (value * 5.0) / 1024.0;
  vIN = vOUT / (R2/(R1+R2));
  Serial.println(vIN);
 lcd.clear();
         lcd.setCursor(0,0);
         lcd.print("    Tidal power ");
         lcd.setCursor(0,1);
         lcd.print("Voltage="+String(vIN)+"V");
         delay(4000);
  delay(500);


if(g1flootState == HIGH && g2flootState == HIGH && flag==0)
         {
          value = analogRead(voltageSensorPin);
  vOUT = (value * 5.0) / 1024.0;
  vIN = vOUT / (R2/(R1+R2));
          flag=1;
         lcd.clear();
         lcd.setCursor(0,0);
         lcd.print(" NO Tidal power ");
        // lcd.setCursor(0,1);
         //lcd.print("Voltage="+String(vIN)+"V");
         delay(4000);
         }         

    
else if(g1flootState == LOW && g2flootState == HIGH && flag==1 )
        {
        flag=2;
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("High Tide V="+String(vIN)+"V");
        lcd.setCursor(0,1);
        lcd.print("LOWER GATE OPEN ");
        delay(4000);
        gateloweropen();
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("High Tide V="+String(vIN)+"V");
        lcd.setCursor(0,1);
        lcd.print("LOWER GATE OPEN ");
        
        }
else if(g1flootState == LOW && g2flootState == LOW && flag==2)
        {
          flag=3;
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print(" Power genration ");
        lcd.setCursor(0,1);
        lcd.print("Voltage="+String(vIN)+"V");
        delay(4000);
        gateupperopen();
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print(" Power genration ");
        lcd.setCursor(0,1);
        lcd.print("Voltage="+String(vIN)+"V");
        delay(4000);
        
        }

else if(g1flootState == LOW && g2flootState == HIGH && flag==3 )
        {
        flag=4;
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("LOW Tide  V="+String(vIN)+"V");
        lcd.setCursor(0,1);
        lcd.print("UPPER GATE CLOSE");
         delay(4000);
        gateupperclose();
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("LOW Tide  V="+String(vIN)+"V");
        lcd.setCursor(0,1);
        lcd.print("UPPER GATE CLOSE");
         delay(4000);
       
        }
   if(g1flootState == HIGH && g2flootState == HIGH && flag==4)
         {
          flag=0;
         lcd.clear();
         lcd.setCursor(0,0);
         lcd.print(" NO Tidal power ");
         lcd.setCursor(0,1);
         lcd.print("Voltage="+String(vIN)+"V");
         delay(4000);
         gatelowerclose();
                  lcd.clear();
         lcd.setCursor(0,0);
         lcd.print(" NO Tidal power ");
         lcd.setCursor(0,1);
         lcd.print("Voltage="+String(vIN)+"V");
         delay(4000);
         
         }     

}

void gateloweropen()
 { 
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("LOWER GATE OPEN ");
  lcd.setCursor(0,1);
  lcd.print("Voltage="+String(vIN)+"V");
  analogWrite(gate1Pin, SPEED);
  digitalWrite(gate1aPin, HIGH);
  digitalWrite(gate1bPin, LOW);
  digitalWrite(BuzPin, LOW);
  delay(3000);
  digitalWrite(BuzPin, HIGH);
  analogWrite(gate1Pin, ZERO);
  }

  void gateupperopen()
 { 
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("UPPER GATE OPEN ");
  lcd.setCursor(0,1);
  lcd.print("Voltage="+String(vIN)+"V");
  analogWrite(gate2Pin, SPEED);
  digitalWrite(gate2aPin, HIGH);
  digitalWrite(gate2bPin, LOW);
  digitalWrite(BuzPin, LOW);
  delay(3000);
  digitalWrite(BuzPin, HIGH);
  analogWrite(gate2Pin, ZERO);
  }

void gatelowerclose()
 { 
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("LOWER GATE CLOSE");
  lcd.setCursor(0,1);
 lcd.print("Voltage="+String(vIN)+"V");
  analogWrite(gate1Pin, SPEED);
  digitalWrite(gate1aPin, LOW);
  digitalWrite(gate1bPin, HIGH);
  digitalWrite(BuzPin, LOW);
  delay(3000);
  digitalWrite(BuzPin, HIGH);
  analogWrite(gate1Pin, ZERO);
  }

  void gateupperclose()
 { 
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("UPPER GATE CLOSE");
  lcd.setCursor(0,1);
  lcd.print("Voltage="+String(vIN)+"V");
  analogWrite(gate2Pin, SPEED);
  digitalWrite(gate2aPin, LOW);
  digitalWrite(gate2bPin, HIGH);
  digitalWrite(BuzPin, LOW);
  delay(3000);
  digitalWrite(BuzPin, HIGH);
  analogWrite(gate2Pin, ZERO);
  }
