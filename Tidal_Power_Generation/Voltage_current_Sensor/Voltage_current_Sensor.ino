const int sig_pin=A3;
int sensi=66;
int analog_value=0;
int ofstvol=2500;
double a_val = 0;
double curr_val=0;
void setup() 
{
  Serial.begin(9600);
}

void loop() 
{
  analog_value=analogRead(sig_pin);
  a_val=(analog_value / 1024.0)*5000;
  curr_val=((a_val - ofstvol) / sensi);
  delay(5000);

Serial.print("\t current = ");
Serial.println(curr_val,3);
Serial.print("Amps");
delay(5000);
}
