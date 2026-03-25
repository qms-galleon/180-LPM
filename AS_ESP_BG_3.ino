//Modified 24/06/2025
//AIR_SAMPLER - TOPWAY SMART LCD - 3.5"
//Modified 15/05/2025
//1-BG - Single Channel, Basic, Graphical UI

#include "VarDef.h"

void setup() {
  Serial.begin(115200);
  Serial2.begin(115200);
  Serial2.setTimeout(100);
  EEPROM.begin(64);
  /*DeclareIO();
  InitIO();*/
  rtcin();
  now1 = rtc.now();
  
  //StartADS();
  delay(5000);//digitalWrite(BUZZ,LOW);
  SDCard_init();
  LogActivity("DevicePowerOn");ReadVtg();LogBatParameters();
  ProcessScreen();
  ReadEEP();
}

/*void StartADS() {
  if (!ads.begin()) {
    ADSErr=true;
  }
}*/

void rtcin() {
  if (! rtc.begin()) {
    //lcd.print("Couldn't find RTC");
    //abort();
    //strerr="Error";
  }
  if (! rtc.isrunning()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
}

void loop(void) {
  ReadSerial();
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis1 >= interval1) {
    previousMillis1 = currentMillis;
    Read_Disp_Params();
  }
  
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    now1 = rtc.now();
    WriteTime();
    ReadVtg();
//    Read_Disp_Params();
    Motor_On_Off();
    CheckWiFi();
    LogInterval++;
    if(LogInterval==60) {
      LogBatParameters();
      LogInterval=0;
    }
    if(UserId=="NO_USER") {
      if(Power_Off_Timer<600) {
        Power_Off_Timer=Power_Off_Timer+1;
      } else if(Power_Off_Timer<630) {
        Power_Off_Timer=Power_Off_Timer+1;
        WriteTopway(0x00,0x68,2);
        WriteTopway(0x00,0x56,(630-Power_Off_Timer));
      } else {
        ShutDown("AutoShutDown");
      }
    } else {
      if(Logout_Timer<600) {
        Logout_Timer=Logout_Timer+1;
      } else if(Logout_Timer<630) {
        Logout_Timer=Logout_Timer+1;
        WriteTopway(0x00,0x68,3);
        WriteTopway(0x00,0x56,(630-Logout_Timer));
      } else {
        LogOut("AutoLogout");
      }
    }
  }
}

void ShutDown(String Act1) {
  LogActivity(Act1);LogBatParameters();
  EEPROM.write(0,0);EEPROM.commit();
  Serial2.print("SHUTDOWN");
//  Buzz_Blink(3);
//  digitalWrite(Power_Out,LOW);
}

void LogOut(String Act1) {
  WriteTopway(0x00,0x68,0);
  WriteTopway(0x00,0xcc,0); //Disable Setting 2 touch button
  Logout_Timer=0;
  LogActivity(Act1);
  Set_In_Bit(6,0);
  DisplayPage(1);
  UserId="NO_USER";
  Power_Off_Timer=0;
}

void Buzz_Blink(int i) {
  while(i>0) {
    //digitalWrite(BUZZ,HIGH);
    delay(1000);
    //digitalWrite(BUZZ,LOW);
    delay(1000);
    i=i-1;
  }
}

/*void DeclareIO() {
  pinMode(LED_Out,OUTPUT);
  pinMode(Power_Out,OUTPUT);
  pinMode(OUT1,OUTPUT);

  pinMode(RL1,OUTPUT);
  
  pinMode(BUZZ,OUTPUT);
}

void InitIO() {
  digitalWrite(LED_Out,HIGH);
  digitalWrite(Power_Out,HIGH);
  digitalWrite(OUT1,LOW);
  
  digitalWrite(RL1,HIGH);
  
  digitalWrite(BUZZ,HIGH);
}*/

/*void ReadEEP() {
  if(EEPROM.read(0)>1) {EEPROM.update(0,0);}
  if(EEPROM.read(0)==1) {LogActivity("AbruptShutdown");}
  EEPROM.update(0,1);
  if(EEPROM.read(10)<20 || EEPROM.read(10)>100) {EEPROM.update(10,70);}
  Motor_PWM[0]=EEPROM.read(10);
  WriteTopway(0x00,0x00,Motor_PWM[0]);
  Cal_PWM=Motor_PWM[0];
  WriteTopway(0x00,0x10,Cal_PWM);
  if(EEPROM.read(11)>100) {EEPROM.update(11,70);}
  Start_Delay1=EEPROM.read(11);

  if(EEPROM.read(3)>0 || EEPROM.read(4)>0) {
    EEPROM.update(1,0);
    EEPROM.update(2,0);
    EEPROM.update(3,0);
    EEPROM.update(4,0);
  }
}*/

void ReadEEP() {
    // Initialize EEPROM

  uint8_t e0 = EEPROM.read(0);
  if (e0 > 1) {
    EEPROM.write(0, 0);
  }
  if (e0 == 1) {
    LogActivity("AbruptShutdown");
  }
  EEPROM.write(0, 1);

  uint8_t pwmVal = EEPROM.read(10);
  if (pwmVal < 20 || pwmVal > 100) {
    pwmVal = 70;
    EEPROM.write(10, pwmVal);
  }
  Motor_PWM[0] = pwmVal;
  WriteTopway(0x00, 0x00, Motor_PWM[0]);
  Cal_PWM = Motor_PWM[0];
  WriteTopway(0x00, 0x10, Cal_PWM);

  uint8_t delayVal = EEPROM.read(11);
  if (delayVal > 100) {
    delayVal = 70;
    EEPROM.write(11, delayVal);
  }
  Start_Delay1 = delayVal;

//  if (EEPROM.read(3) > 0 || EEPROM.read(4) > 0) {
//    EEPROM.write(1, 0);
//    EEPROM.write(2, 0);
//    EEPROM.write(3, 0);
//    EEPROM.write(4, 0);
//  }

  EEPROM.commit();  // Commit all changes
}
