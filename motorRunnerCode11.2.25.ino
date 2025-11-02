//defining a motor class
class motor{
  public:
    //Name
    String part;
    //Pin Tracking
    int PWMPin;
    int fPin;//Forward Pin
    int bPin;//Backward Pin
};

//defining 3 motor objects
motor m1;
motor m2;
motor m3;

//defining 3 listening pins
int rPin = 2; //reset pin
int mPin = 6; //listening for metals
int pPin = 10; //listening for plastics

//defining motor updater
void updater(motor m,bool f, bool b, bool c){
    Serial.println("Updating:"+m.part+" to forward:"+f+", backward: "+b+ ", and on/off: "+c );
    pinMode(m.fPin, OUTPUT);
    pinMode(m.bPin, OUTPUT);
    pinMode(m.PWMPin, OUTPUT);
    digitalWrite(m.fPin, f);
    digitalWrite(m.bPin, b);
    digitalWrite(m.PWMPin, c);
    Serial.println("Updated");
}

//defining a response funciton
void response(motor mp, motor mc, motor md, int mat){
  updater(mp,1,0,1);//begins pushing
  
  switch(mat){//selects case: 1-metal, 2-plastic, 3-neither
    case 0://rotates convayer tward metals
      updater(mc,1,0,1);
      break;
    case 1://rotates convayer twards plastics
      updater(mc,0,1,1);
      break;
    case 2://does not rotate convayer
      updater(mc,0,0,0);
      break;
  }
  updater(md,1,0,1);//begins dispensing
  
  delay(1000);
  updater(mp,0,1,1);//retracts pusher  
  updater(md,0,1,1);//retracts dispensing

  delay(1000);
  updater(mp,0,0,0);//stops pusher
  updater(md,0,0,0);//stops dispenser

  delay(1000);
  updater(mc,0,0,0);//stops convayer  
}

//General Setup
void setup() {
  //General setup
  Serial.begin(9600);
  
  //listening pin setup
  pinMode(mPin, INPUT);
  pinMode(pPin, INPUT);
  pinMode(rPin, INPUT);
  
  //motor 1 setup
  m1.part = "pusher";
  m1.PWMPin = 11;
  m1.fPin = 12;
  m1.bPin = 13;

  //motor 2 setup
  m2.part = "convayer";
  m2.PWMPin = 9;
  m2.fPin = 8;
  m2.bPin = 7;

  //motor 3 setup
  m3.part = "dispenser";
  m3.PWMPin = 5;
  m3.fPin = 4;
  m3.bPin = 3;

  Serial.println("SETUP DONE!");
}

void loop() {
  delay(1000);
  
  if(digitalRead(rPin)==1){//activated by pin 2
    //response selecter
    Serial.println("started");
    if(digitalRead(mPin)==1 && digitalRead(pPin)==0){
      Serial.println("Metal");
      response(m1,m2,m3,0);
    }
    else if(digitalRead(mPin)==0 && digitalRead(pPin)==1){
      Serial.println("Plastic");
      response(m1,m2,m3,1);
    }
    else if(digitalRead(mPin)==1 && digitalRead(pPin)==1){
      Serial.println("Other");
      response(m1,m2,m3,2); 
    }
  } 
  else{//idle
    Serial.println("listening");
  }
}