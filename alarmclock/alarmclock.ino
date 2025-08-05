#include "ringtone.h"
#include <DS3232RTC.h>      
#include <Streaming.h>
#include <TM1637Display.h> 

// Module connection pins (Digital Pins)
#define CLK 6
#define DIO 5

TM1637Display display(CLK, DIO);

typedef unsigned long long ull;

// hex codes for symbols to display for 7seg
uint8_t codeMapping[] = {
  0x00, 0xFF, // empty and full
  0x3F, 0x06, 0x5B, 0x4F, 0x66, // 0 - 4
  0x6D, 0x7D, 0x07, 0x7F, 0x6F, // 5 - 9
  0x77, 0x7C, 0x39, 0x5E, 0x79, // a - e
  0x71, 0x3D, 0x76, 0x30, 0x1E, // f - j
  0x75, 0x38, 0x2A, 0x54, 0x3F, // k - o
  0x73, 0x67, 0x50, 0x6D, 0x78, // p - t
  0x3E, 0x1C, 0x7E, 0x49, 0X6E, 0x57 // u - z
};

int BUTTON_PIN = 2;
int buzzer_pin = 4;

ull startTime;

volatile boolean snoozed = false;

const uint8_t SEG_DONE[] = {
  SEG_B | SEG_C | SEG_D | SEG_E | SEG_G,           // d
  SEG_C | SEG_D | SEG_E | SEG_G,                   // o
  SEG_C | SEG_E | SEG_G,                           // n
  SEG_A | SEG_D | SEG_E | SEG_F | SEG_G            // E
  };


void formatTime(char *buf, time_t t)
{
  char m[4];    // temporary storage for month string (DateStrings.cpp uses shared buffer)
  strcpy(m, monthShortStr(month(t)));
  sprintf(buf, "%.2d:%.2d:%.2d %s %.2d %s %d",
  hour(t), minute(t), second(t), dayShortStr(weekday(t)), day(t), m, year(t));

}


enum AlarmState {
  On,
  Idle
};

AlarmState currentState = Idle;

constexpr uint8_t RTC_INT_PIN {3};  // RTC provides an alarm signal on this pin
DS3232RTC myRTC;

char timestamp[32];

void setup() {
  uint8_t data[] = { 0xff, 0xff, 0xff, 0xff };
  uint8_t blank[] = { 0x00, 0x00, 0x00, 0x00 };
  display.setBrightness(0x0f);
  Serial.begin(115200);
  //button pins 0.o
  delay(1000);
  Serial << F( "\n" __FILE__ " " __DATE__ " " __TIME__ "\n" );
  pinMode(RTC_INT_PIN, INPUT_PULLUP);
  pinMode(buzzer_pin, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // initialize the alarms to known values, clear the alarm flags, clear the alarm interrupt flags
  myRTC.setAlarm(DS3232RTC::ALM1_MATCH_DATE, 0, 0, 0, 1);
  myRTC.setAlarm(DS3232RTC::ALM2_MATCH_DATE, 0, 0, 0, 1);
  myRTC.alarm(DS3232RTC::ALARM_1);
  myRTC.alarm(DS3232RTC::ALARM_2);
  myRTC.alarmInterrupt(DS3232RTC::ALARM_1, false);
  myRTC.alarmInterrupt(DS3232RTC::ALARM_2, false);
  myRTC.squareWave(DS3232RTC::SQWAVE_NONE);

  // print the current time
  Serial.begin(115200);
  myRTC.begin();
  setSyncProvider(myRTC.get);   // the function to get the time from the RTC
  if(timeStatus() != timeSet)
      Serial.println("Unable to sync with the RTC");
  else
      Serial.println("RTC has set the system time");
  time_t t = myRTC.get();
  formatTime(timestamp, t);
  Serial << millis() << F(" Current RTC time ") << timestamp << endl;

  // set alarm 1 to occur in 1-2 minutes
  // set alarm 2 to occur 1 minute after alarm 1

  timestamp[8] = 0;                   // keep just hh:mm:ss
    
  //Set your alarm
  int minu = 52;
  int hr = 8;

    
  myRTC.setAlarm(DS3232RTC::ALM1_MATCH_HOURS, minu, hr, 1);
  myRTC.alarm(DS3232RTC::ALARM_1);                 // ensure RTC interrupt flag is cleared
  myRTC.alarmInterrupt(DS3232RTC::ALARM_1, true);
  Serial << millis() << F(" Alarm 1 set to ") << hr <<":"<<minu << endl;

  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), snooze, RISING);
}

void snooze(){
  snoozed = true;
  onSwitch(false);
}

void loop() {
  switch(currentState) {
    case Idle:
      snoozed = false;
      display.showNumberDecEx(hour()*100 + minute(), 0b01000000, true); 
      delay(1);fOn
      
     
      if (!digitalRead(RTC_INT_PIN)) {
        formatTime(timestamp, myRTC.get());     // get current RTC time
        
        if (myRTC.alarm(DS3232RTC::ALARM_1)) {  // resets the alarm flag if set
          Serial << millis() << F(" Alarm 1 going off ") << endl;
          currentState=On;
        }
      }
      break;
     
    case On:
      Serial.print("On");
      
      snoozed = false;
      onSwitch(true);
      while(!snoozed){
        startTime = millis();
        display.setSegments(SEG_DONE);
        daisy_bell(buzzer_pin);
        
      }
      Serial.println("button pressed");
      currentState = Idle;    
          
      break;
  }
}
