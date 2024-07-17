#include <PS4Controller.h>
#include <ESP32Servo.h>  // Include the correct library

#define DZONE 15
#define MINANG 0

Servo myservo;  // Create servo object to control a servo

 // Variable to store the servo position

unsigned long lastTimeStamp = 0;



void notify()
{
  char messageString[200];
  sprintf(messageString, "%4d,%4d,%4d,%4d,%3d,%3d,%3d,%3d,%3d,%3d,%3d,%3d,%3d,%3d,%3d,%3d,%3d,%3d,%3d,%3d,%3d,%3d,%3d,%3d",
  PS4.LStickX(),
  PS4.LStickY(),
  PS4.RStickX(),
  PS4.RStickY(),
  PS4.Left(),
  PS4.Down(),
  PS4.Right(),
  PS4.Up(),
  PS4.Square(),
  PS4.Cross(),
  PS4.Circle(),
  PS4.Triangle(),
  PS4.L1(),
  PS4.R1(),
  PS4.L2(),
  PS4.R2(),  
  PS4.Share(),
  PS4.Options(),
  PS4.PSButton(),
  PS4.Touchpad(),
  PS4.Charging(),
  PS4.Audio(),
  PS4.Mic(),
  PS4.Battery());

  //Only needed to print the message properly on serial monitor. Else we dont need it.
  if (millis() - lastTimeStamp > 50)
  {
    Serial.println(messageString);
    lastTimeStamp = millis();
  }
}

void onConnect()
{
  Serial.println("Connected!.");
}

void onDisConnect()
{
  Serial.println("Disconnected!.");    
}

void setup() 
{
  Serial.begin(115200);
  PS4.attach(notify);
  PS4.attachOnConnect(onConnect);
  PS4.attachOnDisconnect(onDisConnect);
  PS4.begin();
  myservo.attach(2);  // Attach the servo on pin D2 (GPIO 2)
  Serial.println("Ready.");
}

//returns associated servo angle from joystick value
double ang(int x)
{
  return -((180.0 - 2 * MINANG) * x/255.0) + ((180.0 - 2 * MINANG)/2);
}

void loop()
{
  int x = PS4.LStickX();
  double angle = ang(x);
  if(x <= -DZONE){
    myservo.write(angle);
  }
  else if(x >= DZONE){
    myservo.write(angle);
  }
  else
  {
    myservo.write(90);
  }
  delay(3);
}
