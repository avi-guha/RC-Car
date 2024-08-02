// Code for controlling a brushless motor and servo with a ps4 controller
#include <PS4Controller.h>
#include <ESP32Servo.h> 

//symbolic constants
#define ESC_PIN 4
#define SERVO 25
#define DZONE 15
#define MINANG 0

// defining servo objects for servo and esc
Servo esc;  
Servo myservo;

// Variable to store the servo position
unsigned long lastTimeStamp = 0;


//uncomment the section below to check if controller is giving readings in serial monitor 

/*void notify()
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
*/

//connection and disconnection of serial monitor 
void onConnect()
{
  Serial.println("Connected!.");
}

void onDisConnect()
{
  Serial.println("Disconnected!.");    
}

//returns associated servo angle from joystick value
double ang(int x)
{
  return -((180.0 - 2 * MINANG) * x/255.0) + ((180.0 - 2 * MINANG)/2);
}

//arduino setup function
void setup() 
{
  Serial.begin(115200);
  //PS4.attach(notify);
  PS4.attachOnConnect(onConnect);
  PS4.attachOnDisconnect(onDisConnect);
  PS4.begin();
  //setting pins for the esc and the servo 
  esc.attach(ESC_PIN,  1000, 2000);
  esc.writeMicroseconds(1500); //neutral position for the esc/bldc motor 
  myservo.attach(SERVO);

  //The ESP Is ready to take communication from external controller 
  delay(2000);  
  Serial.println("Ready.");
}

void loop() 
{
  int joystick_yValue = PS4.RStickY();
  joystick_yValue = constrain(joystick_yValue, -125, 125);  //Read upper half of joystick value from center.
  
  int mmotorSpeed = map(joystick_yValue, -125, 125, 1400, 1600); //1400 is max reverse, 1600 is max forward - these values can be changed later on for speed, handling etc. 

  //Sends a PWM signal at the frequency of mmotorspeed  
  esc.writeMicroseconds(mmotorSpeed); 
  Serial.println(mmotorSpeed); 

  int joystick_xValue = PS4.LStickX();
  joystick_xValue = constrain(joystick_xValue, -125, 125);
  double angle = ang(joystick_xValue);

  //moves the servo in accordance with the value generated from the ps4 controller 
  if(joystick_xValue <= -DZONE){
    myservo.write(angle);
  }
  else if(joystick_xValue >= DZONE){
    myservo.write(angle);
  }
  else
  {
    myservo.write(90);
  }
  delay(3); 
}
