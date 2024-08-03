// Code for controlling a brushless motor 
#include <PS4Controller.h>
#include <ESP32Servo.h> 

//symbolic constants
#define ESC_PIN 4
#define SERVO 25
#define DZONE 20
#define MINANG 30
#define MAXANG 150
#define MINFREQ 1400
#define MAXFREQ 1600
#define CNTRLMAX 125 

//global variables
double motorfreq = 1500; 
double angle = 90; 

unsigned long lastTimeStamp = 0; // Variable to store the servo position

// defining servo objects for servo and esc
Servo esc;  
Servo myservo;

//uncomment the section below to check if controller is giving readings in serial monitor 

/*void notify(){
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
void onConnect(){
  Serial.println("Connected!.");
}

void onDisConnect(){
  Serial.println("Disconnected!.");    
}

double var_map(int var, int min_mapVal, int max_mapVal){
  double remapped_var;
  
  var = constrain(var, -CNTRLMAX, CNTRLMAX);
  remapped_var = map(var, -CNTRLMAX, CNTRLMAX, min_mapVal, max_mapVal);

  return remapped_var; 
}


//arduino setup function
void setup(){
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

void loop(){
  int joystick_yValue = PS4.RStickY();
  double motorSpeed = var_map(joystick_yValue, MINFREQ, MAXFREQ);

  //Sends a PWM signal at the frequency of mmotorspeed, within deadzone restraints 
    if(joystick_yValue <= -DZONE){
    esc.writeMicroseconds(motorSpeed);
  }
  else if(joystick_yValue >= DZONE){
    esc.writeMicroseconds(motorSpeed);
  }
  else{
    esc.writeMicroseconds(1500);
  }

  int joystick_xValue = PS4.LStickX();
  double angle = var_map(joystick_xValue, MAXANG, MINANG);

  //moves the servo in accordance with the value generated from the ps4 controller, within deadzone restraints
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