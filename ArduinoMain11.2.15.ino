#include "HX711.h"
//minimums
int minWeight = 0; 
int minLight = 500;
int metalWeight = minWeight*3;

//Sensor Pin Defintions
int sPin = 12;//Switch Pin
int cPin = 11;//Conductivity Pin
int lPin = A0;//Photoresistor Pin

int m1Pin = 5;//Mass Pin 1
int m2Pin = 6;//Mass Pin 2

//Output Pins
int rPin = 2;//Activation Pin
int mPin = 3;//Metal Pin
int pPin = 4;//Plastic Pin

//Load Cell Code
#define calibration_factor -103.664 //This value is obtained using the SparkFun_HX711_Calibration sketch
#define DOUT m1Pin
#define CLK  m2Pin
HX711 scale;

//Motor Class
class motor{
  public:
    String part;//Name
    int PWMPin;//Pulse Width Modulation Pin
    int fPin;//Forward Pin
    int bPin;//Backward Pin
};

//Motor Objects
motor m1;

//defining motor updater
void update(motor m, bool f, bool b, bool c){
    Serial.println("Updating:"+m.part+" to forward:"+f+", backward: "+b+ ", and on/off: "+c );
    pinMode(m.fPin, OUTPUT);
    pinMode(m.bPin, OUTPUT);
    pinMode(m.PWMPin, OUTPUT);
    digitalWrite(m.fPin, f);
    digitalWrite(m.bPin, b);
    digitalWrite(m.PWMPin, c);
    Serial.println("Updated");
}

//final output funciton
void response(bool conductivity, int light, int weight){
  int wait = 100;
  int pMetal = 0; // percent metal
  int pPlastic = 0;// percent plastic

  if(conductivity==1){
    pMetal = pMetal + 50;
    pPlastic = pPlastic -50;
  }
  if(light>minLight){
    pMetal = pMetal - 25;
    pPlastic = pPlastic + 50;
  }
  if(weight>metalWeight){
    pMetal = pMetal + 50;
    pPlastic = pPlastic - 50;
  }
  if(weight<metalWeight){
    pPlastic = pPlastic + 50;
  }
  if(pMetal>75){
    Serial.println("Probably Metal");
    pinMode(mPin, HIGH);
    delay(wait);
    pinMode(rPin, HIGH);
    delay(wait*10);
    pinMode(rPin, LOW);
    pinMode(mPin, LOW);
  }
  else if(pPlastic>75){
    Serial.println("Probably Plastic");
    pinMode(pPin, HIGH);
    delay(wait);
    pinMode(rPin, HIGH);
    delay(wait*10);
    pinMode(rPin, LOW);
    pinMode(pPin, LOW);
  }
  else{
    Serial.println("Probably Neither Metal or Plastic");
    pinMode(pPin, HIGH);
    pinMode(mPin, HIGH);
    delay(wait);
    pinMode(rPin, HIGH);
    delay(wait*10);
    pinMode(rPin, LOW);
    pinMode(pPin, LOW);
    pinMode(mPin, LOW);
  }
}

void setup() {
  //Setup
  Serial.begin(57600);
  
  //Probe Motor
  m1.part= "probe";
  m1.PWMPin = 9;
  m1.fPin = 8;
  m1.bPin = 7;

  //Defining Ouput Pins
  pinMode(mPin, OUTPUT);
  pinMode(pPin, OUTPUT);
  
  //Defining Sensor Pins
  pinMode(lPin, INPUT);
  pinMode(cPin, INPUT);
  pinMode(sPin, INPUT);

  //Scale Setup
  scale.begin(DOUT, CLK);
  scale.set_scale(calibration_factor);
  scale.tare();
}

void loop() {
  //physical tracking variables
  bool limit = 0;
  bool conduct = 0;
  int light = 0;
  int weight = 0;
  
  //state tracking vars
  bool extended = 0;
  bool objIDed = 0;
  
  //if mass detected
  if(scale.get_units()>minWeight){
    while(scale.get_units()>minWeight && objIDed == 0){
      weight = scale.get_units();//store the weight of the object

      //Object not IDed and limit switch not hit
      if(objIDed == 0 && limit == 0){
        update(m1,1,0,1); //push probe
        extended = 1;
      }

      //Object still not IDed but limit switch hit object
      else if(objIDed == 0 && limit == 1){
        update(m1,0,0,0);//stop probe
        
        //gather data
        conduct = analogRead(cPin);
        light = analogRead(lPin);
        objIDed = 1;
      }
    }
  }
  //if mass not detected
  else{
    Serial.println("no object detected");
    delay(1000);
  }

  while(extended == 1){
    update(m1,0,1,1);//retract probe
    delay(1000);
    extended = 0;
  }
  //if the object is identified
  if(objIDed == 1){
    Serial.println("Object IDed, Calculating...");
    response(conduct, light, weight);//finaly output based on the data gathered
  }
}