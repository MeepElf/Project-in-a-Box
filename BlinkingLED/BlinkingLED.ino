int led = 9;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);

  // initialize the digital pin assigned to the LED as OUTPUT
  pinMode(led, OUTPUT);

}

void loop() {
  // put your main code here, to run repeatedly:
// Turn ON the LED
  digitalWrite(led, HIGH);  // Turn the LED ON
  Serial.println("LED ON"); // Print LED ON in serial monitor
  delay(2000);			   // Wait for 2 seconds

  // Turn OFF the LED
  digitalWrite(led, LOW);   // Turn the LED OFF
  Serial.println("LED OFF");// Print LED OFF in serial monitor
  delay(1000);			   // Wait for 1 second

}
