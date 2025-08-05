int pinOut = 5;
int pinIn = 2;
bool running = false;



void setup() {
  Serial.begin(9600);
  // put your setup code here, to run once:
  pinMode(pinOut,OUTPUT);
  pinMode(pinIn, INPUT);


}

void loop() {
  // put your main code here, to run repeatedly:
  if(pinIn == HIGH && !running)
  {
        running = true;
        daisy_bell();
        noTone();
  }
 


}
