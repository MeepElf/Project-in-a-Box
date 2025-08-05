#include <Servo.h> //make sure to go to "Sketch" tab above then go to "Include Lib" then "manage lib" then search up servo should be the first one. Its by "Michael Margolis"


//completely irrelevant to the i2a2 project, but keeping it here in case you want to see how we incorporate this tab into our code. The buzzer will definitely be way simpler than this


int pos = 0;

class Slapping {
  public:
    bool off = true;
    int pin = 0;

  void setupSlap(int MotorpinPos) {
    pin = MotorpinPos;
    myservo.attach(MotorpinPos);
  }



  void startSlapping() {
    off = false;
    myservo.attach(pin);
    myservo.write(0);
    delay(700);
    myservo.write(200);
    delay(700);
    myservo.write(0);
    delay(700);
    myservo.write(200);
 
  }

  void stopSlapping() {
    myservo.detach();
    off = true;
  }
  
  private:
    Servo myservo;  
};
