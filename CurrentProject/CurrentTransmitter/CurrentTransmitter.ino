int dataOut = 7;
int buttonPin = 9;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(dataOut, OUTPUT);
  pinMode(buttonPin, INPUT);
}

void loop() {
  Serial.println(digitalRead(buttonPin));
  // put your main code here, to run repeatedly:
if(digitalRead(buttonPin) == LOW)
{
  delay(1000);
  digitalWrite(dataOut, LOW);

Serial.println("Off");
delay(200);
}
else
{
  digitalWrite(dataOut, HIGH);
  
  Serial.println("On");
  delay(200);
}
}
