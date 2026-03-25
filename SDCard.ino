void SDCard_init() {
  //SD CARD
  SdSpiConfig config(SD_CS, DEDICATED_SPI, 4000000, &spi);
//  spi.begin(18, 19, 23, SD_CS);
  if (!SD.begin(config)) {
    strError="Err";
    WriteString(0x00,0x00,0x80,"ERR");
    delay(2000);
    return;
  }

  String ssid, password2;
  if (!readWiFiCredentials("/WIFICRED.csv", ssid, password2)) {
    Serial.println("Failed to read WiFi credentials.");
    return;
  }

  WiFi.begin(ssid.c_str(), password2.c_str());
//  Serial.printf("Connecting to %s...\n", ssid.c_str());
//  WriteString(0x00,0x00,0x80,ssid + " " + password2);
//  WriteString(0x00,0x01,0x00,"1234");
  unsigned long startAttemptTime = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 10000) {
    delay(500);
//    Serial.print(".");
  }

  if (WiFi.status() != WL_CONNECTED) {
    //Serial.println("\nWiFi connection failed.");
    return;
  }
  

//  Serial.println("\nWiFi connected.");
//  Serial.println(WiFi.localIP());
  WriteString(0x00,0x02,0x00,WiFi.localIP().toString().c_str());
  Set_Bit_Icons(1,1);LogActivity("WIFI Connected");
//  wifiServer.begin();
  // Get time from NTP and sync to RTC
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  struct tm timeinfo;
  if (getLocalTime(&timeinfo)) {
    Serial.println("Time from NTP:");
    Serial.printf("%02d/%02d/%04d %02d:%02d:%02d\n",
                  timeinfo.tm_mday, timeinfo.tm_mon + 1, timeinfo.tm_year + 1900,
                  timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec);

    rtc.adjust(DateTime(timeinfo.tm_year + 1900, timeinfo.tm_mon + 1,
                        timeinfo.tm_mday, timeinfo.tm_hour,
                        timeinfo.tm_min, timeinfo.tm_sec));

    wifiServer.begin();

//    Serial.println("Time synced to RTC.");
  } else {
//    Serial.println("Failed to get NTP time.");
  }

  // Display RTC time
//  DateTime now = rtc.now();
//  Serial.printf("RTC Time: %02d/%02d/%04d %02d:%02d:%02d\n",
//                now.day(), now.month(), now.year(),
//                now.hour(), now.minute(), now.second());

  
  
}

void CheckWiFi() {
  if (WiFi.status() != WL_CONNECTED) {
    //Serial.println("\nWiFi connection failed.");
    Set_Bit_Icons(1,0);
  } else {
    handleRequest();
  }
}

bool readWiFiCredentials(const char* path, String& ssid, String& password2) {
  File file = SD.open(path);
  if (!file) {
//    Serial.println("Could not open WiFi credentials file.");
    return false;
  }

  String line = file.readStringUntil('\n');
  file.close();

  int commaIndex = line.indexOf(',');
  if (commaIndex == -1) return false;

  ssid = line.substring(0, commaIndex);
  password2 = line.substring(commaIndex + 1);
  password2.trim();  // Remove any trailing newlines or spaces

//  Serial.printf("Read SSID: %s, Password: %s\n", ssid.c_str(), password.c_str());
  return true;
}

void CheckLogin() {
  Read_String(0x00,0x80);UserId1=Str2;
  Read_String(0x01,0x00);Password1=Str2;

  if(UserId1=="GService") {
    UserId=UserId1;
    Password=generatePassword();
//    WriteString(0x00, 0x0E, 0x80, Password);
//    WriteString(0x00, 0x01, 0x00, Password);
    if(Password==Password1) {
      WriteString(0x00,0x21,0x00,UserId1);DisplayPage(2);
      myFile.close();
      Group="GService"; //Enable Setting 2 for GService
      WriteTopway(0x00,0xcc,1);WriteTopway(0x00,0xee,0);
      //WriteString(0x00,0x00,0x80,"");
      //WriteString(0x00,0x01,0x00,"");
      LogActivity("UserLogin");
      getLastUserLogs();
      return;
    }
    LogActivity("InvalidLoginDetails");
    WriteTopway(0x00,0x68,1);
  } else if(UserId1=="SAdmin" && Password1=="1234") {
    UserId=UserId1;
    WriteString(0x00,0x21,0x00,UserId1);DisplayPage(2);
    myFile.close();
//    WriteTopway(0x00,0xcc,1);
    Group="SuperAdmin";WriteTopway(0x00,0xee,0);
    LogActivity("UserLogin");
    getLastUserLogs();
    return;
  } else if(UserId1=="SIIV" && Password1=="1234") {
    UserId=UserId1;
    WriteString(0x00,0x21,0x00,UserId1);DisplayPage(2);
    myFile.close();
    WriteTopway(0x00,0xcc,1);
    Group="SuperAdmin";WriteTopway(0x00,0xee,0);
    LogActivity("UserLogin");
    getLastUserLogs();
    return;
  } else {
    myFile = SD.open("/USR.csv", FILE_READ);
    if (!myFile) {
      
    }
  
    while (myFile.available()) {
      line = myFile.readStringUntil('\n');  // Read a line from the file
      line.trim();  // Remove any trailing whitespace or newline characters
  
      // Split line into username and password
      pos1 = line.indexOf(',');
      pos2 = line.indexOf(',', pos1 + 1);
      pos3 = line.indexOf(',', pos2 + 1);
      pos4 = line.indexOf(',', pos3 + 1);
      pos5 = line.indexOf(',', pos4 + 1);
      pos6 = line.indexOf(',', pos5 + 1);
      pos7 = line.indexOf(',', pos6 + 1);
      pos8 = line.indexOf(',', pos7 + 1);
      pos9 = line.indexOf(',', pos8 + 1);
      pos10 = line.indexOf(',', pos9 + 1);
      
      if (pos1 == -1 || pos2 == -1 || pos3 == -1 || pos4 == -1 || pos5 == -1 || pos6 == -1 || pos7 == -1 || pos8 == -1 || pos9 == -1 || pos10 == -1) {
        continue;  // Skip malformed lines
      }
      UserId = line.substring(pos1 + 1, pos2);
      Password = line.substring(pos2 + 1, pos3);
      Group = line.substring(pos6 + 1, pos7);
      String STATUS = line.substring(pos7 + 1, pos8);
      if(UserId==UserId1 && Password==Password1) {
        if(STATUS=="Active") {
          CheckFirstLogin();
          CheckPrevil();
          WriteString(0x00,0x21,0x00,UserId1);DisplayPage(2);
          myFile.close();
          LogActivity("UserLogin");
          getLastUserLogs();
          return;
        } else {
          LogActivity("LoginFailedUserDiscarded");
          WriteTopway(0x00,0x68,11);
        }
      }
    }
    myFile.close();
    LogActivity("InvalidLoginDetails");
    WriteTopway(0x00,0x68,1);
  }
}

void Reset_User_Cred() {
  WriteString(0x00, 0x00, 0x80, "");
  WriteString(0x00, 0x01, 0x00, "");
}

void Reset_User_Cred1() {
  WriteString(0x00, 0x1d, 0x00, "");
  WriteString(0x00, 0x1d, 0x80, "");
  WriteString(0x00, 0x1e, 0x00, "");
}

void CheckLogin1() {
  Read_String(0x1d,0x00);UserId1=Str2;
  Read_String(0x1d,0x80);Password1=Str2;
  Read_String(0x1e,0x00);SamplingRemark=Str2;
  
  if(UserId1=="GService") {
    UserId=UserId1;
    Password=generatePassword();
    if(Password==Password1) {
      Sample_Abort();SamplingRemark="NO_RMK";
      return;
    }
    LogActivity("InvalidLoginDetails");
    WriteTopway(0x00,0x68,1);
  } else if(UserId1=="SIIV") {
    UserId=UserId1;
    Password="1234";
    if(Password==Password1) {
      Sample_Abort();SamplingRemark="NO_RMK";
      return;
    }
    LogActivity("InvalidLoginDetails");
    WriteTopway(0x00,0x68,1);
  } else if(UserId1=="SAdmin") {
    UserId=UserId1;
    Password="1234";
    if(Password==Password1) {
      Sample_Abort();SamplingRemark="NO_RMK";
      return;
    }
    LogActivity("InvalidLoginDetails");
    WriteTopway(0x00,0x68,1);
  } else {
    myFile = SD.open("/USR.csv", FILE_READ);
    if (!myFile) {
      
    }
  
    while (myFile.available()) {
      line = myFile.readStringUntil('\n');  // Read a line from the file
      line.trim();  // Remove any trailing whitespace or newline characters
  
      // Split line into username and password
      pos1 = line.indexOf(',');
      pos2 = line.indexOf(',', pos1 + 1);
      pos3 = line.indexOf(',', pos2 + 1);
      pos4 = line.indexOf(',', pos3 + 1);
      pos5 = line.indexOf(',', pos4 + 1);
      pos6 = line.indexOf(',', pos5 + 1);
      pos7 = line.indexOf(',', pos6 + 1);
      pos8 = line.indexOf(',', pos7 + 1);
      pos9 = line.indexOf(',', pos8 + 1);
      pos10 = line.indexOf(',', pos9 + 1);
      
      if (pos1 == -1 || pos2 == -1 || pos3 == -1 || pos4 == -1 || pos5 == -1 || pos6 == -1 || pos7 == -1 || pos8 == -1 || pos9 == -1 || pos10 == -1) {
        continue;  // Skip malformed lines
      }
      UserId = line.substring(pos1 + 1, pos2);
      Password = line.substring(pos2 + 1, pos3);
      Group = line.substring(pos6 + 1, pos7);
      
      if(UserId==UserId1 && Password==Password1) {
        Sample_Abort();SamplingRemark="NO_RMK";
        return;
      }
    }
    myFile.close();
    LogActivity("InvalidLoginDetails");
    WriteTopway(0x00,0x68,1);
  }
  SamplingRemark="NO_RMK";
  Set_In_Bit(2,0);
}

void CheckPrevil() {
  bool UserCreation;
  bool UserEdit;
  bool UserView;
  WriteTopway(0x00,0xee,0);
  if(Group=="Admin") {
    UserCreation=true;
    UserEdit=true;
  } else if(Group=="Operator") {
    WriteTopway(0x00,0xee,1);
  } else if(Group=="Manager") {
    WriteTopway(0x00,0xee,1);
  }
}

void CheckFirstLogin() {
  UserSrNo = line.substring(0, pos1).toInt();
  UserFirstName = line.substring(pos3 + 1, pos4);
  UserLastName = line.substring(pos4 + 1, pos5);
  UserDept = line.substring(pos5 + 1, pos6);
  UserGroup = line.substring(pos6 + 1, pos7);
  UserStatus = line.substring(pos7 + 1, pos8);
  LoginBit = (line.substring(pos8 + 1, pos9) == "1");
  RetryLimits = (byte) line.substring(pos9 + 1, pos10).toInt();
  ExpDate = line.substring(pos10 + 1, pos11);
}

void getDeviceDetails() {
  myFile = SD.open("/DevInf.CSV", FILE_READ);
  if (!myFile) {
    WriteString(0x00,0x06,0x80,UserId);
    return;
  }
  while (myFile.available()) {
    String line = myFile.readStringUntil('\n');  // Read a line from the file
    line.trim();  // Remove any trailing whitespace or newline characters

    // Split line into values using comma as a delimiter
    pos1 = line.indexOf(',');
    pos2 = line.indexOf(',', pos1 + 1);
    pos3 = line.indexOf(',', pos2 + 1);
    pos4 = line.indexOf(',', pos3 + 1);

    if (pos1 == -1 || pos2 == -1 || pos3 == -1 || pos4 == -1) {
      continue;  // Skip malformed lines
    }
    ModelNo = line.substring(0, pos1);
    SoftwareVer = line.substring(pos1 + 1, pos2);
    UnitName = line.substring(pos2 + 1, pos3);
    EquipmentId = line.substring(pos3 + 1, pos4);
    deviceID = line.substring(pos4 + 1);
    
  }
  myFile.close();
  if(ModelNo=="" || SoftwareVer=="") {
    ModelNo = "AMS-G100-1BG";
    SoftwareVer="AMS-V00";
    UnitName="UNIT-1";
    EquipmentId="250001";
    deviceID = "G00250001";
  }
  WriteString(0x00,0x06,0x80,ModelNo);
  WriteString(0x00,0x07,0x00,SoftwareVer);
  WriteString(0x00,0x07,0x80,UnitName);
  WriteString(0x00,0x08,0x00,EquipmentId);
  WriteString(0x00,0x08,0x80,deviceID);
  WriteString(0x00,0x20,0x00,UnitName);
  WriteString(0x00,0x20,0x80,EquipmentId);
}

void getLastDeviceLogs() {
  myFile = SD.open("/DLS.csv", FILE_READ);
  if (!myFile) {
    return;
  }

  String line = myFile.readStringUntil('\n');  // Read a line from the file
  line.trim();  // Remove any trailing whitespace or newline characters

  // Split line into values using comma as a delimiter
  pos1 = line.indexOf('/');
  pos2 = line.indexOf(',', pos1 + 1);
  pos3 = line.indexOf(',', pos2 + 1);
  pos4 = line.indexOf(',', pos3 + 1);
  pos5 = line.indexOf(',', pos4 + 1);
  pos6 = line.indexOf(',', pos5 + 1);
  pos7 = line.indexOf(',', pos6 + 1);
  pos8 = line.indexOf(',', pos7 + 1);
  pos9 = line.indexOf(',', pos8 + 1);
  pos10 = line.indexOf(',', pos9 + 1);
  pos11 = line.indexOf(',', pos10 + 1);
  pos12 = line.indexOf(',', pos11 + 1);

//  if (pos1 == -1 || pos2 == -1 || pos3 == -1 || pos4 == -1 || pos5 == -1 || pos6 == -1 || pos7 == -1 || pos8 == -1 || pos9 == -1 || pos10 == -1 || pos11 == -1 || pos1 == -1 || pos13 == -1) {
//    return;  // Skip malformed lines
//  }

  LastSampleId = (pos1 != -1) ? line.substring(0, pos1) : "";
  LastSampleName = (pos2 != -1) ? line.substring(pos1 + 1, pos2) : "";
  LastUserId = (pos3 != -1) ? line.substring(pos2 + 1, pos3) : "";
  LastSampleMode = (pos4 != -1) ? line.substring(pos3 + 1, pos4) : "";
  LastSampleStart = (pos5 != -1) ? line.substring(pos4 + 1, pos5) : "";
  LastSampleEnd = (pos6 != -1) ? line.substring(pos5 + 1, pos6) : "";
  LastSampleStatus = (pos7 != -1) ? line.substring(pos6 + 1, pos7) : "";
  LastSampleRemark = (pos8 != -1) ? line.substring(pos7 + 1, pos8) : "NO_RMK";
  LastSampleLocation = (pos9 != -1) ? line.substring(pos8 + 1, pos9) : "NO_LOC";
  LastVolume = (pos10 != -1) ? line.substring(pos9 + 1, pos10).toInt() : 0;
  LastStartDelay = (pos11 != -1) ? line.substring(pos10 + 1, pos11).toInt() : 0;
  LastNoofSamples = (pos12 != -1) ? line.substring(pos11 + 1, pos12).toInt() : 0;
  LastDelaybetwRuns = line.substring(pos12 + 1).toInt();
  
  myFile.close();
  WriteString(0x00,0x09,0x00,LastUserId);
  WriteString(0x00,0x09,0x80,LastSampleId);
  WriteString(0x00,0x0A,0x00,LastSampleName);
  WriteString(0x00,0x0A,0x80,LastSampleMode);
  WriteString(0x00,0x0B,0x00,LastSampleStart);
  WriteString(0x00,0x0B,0x80,LastSampleEnd);
  WriteString(0x00,0x0C,0x00,LastSampleStatus);
}

void getLastUserLogs() {
  String UserFileName="/" + UserId + "-LS.csv";
  myFile = SD.open(UserFileName, FILE_READ);
  if (!myFile) {
    return;
  }

  String line = myFile.readStringUntil('\n');  // Read a line from the file
  line.trim();  // Remove any trailing whitespace or newline characters

  // Split line into values using comma as a delimiter
  pos1 = line.indexOf('/');
  pos2 = line.indexOf(',', pos1 + 1);
  pos3 = line.indexOf(',', pos2 + 1);
  pos4 = line.indexOf(',', pos3 + 1);
  pos5 = line.indexOf(',', pos4 + 1);
  pos6 = line.indexOf(',', pos5 + 1);
  pos7 = line.indexOf(',', pos6 + 1);
  pos8 = line.indexOf(',', pos7 + 1);
  pos9 = line.indexOf(',', pos8 + 1);
  pos10 = line.indexOf(',', pos9 + 1);
  pos11 = line.indexOf(',', pos10 + 1);
  pos12 = line.indexOf(',', pos11 + 1);

//  if (pos1 == -1 || pos2 == -1 || pos3 == -1 || pos4 == -1 || pos5 == -1 || pos6 == -1 || pos7 == -1 || pos8 == -1 || pos9 == -1 || pos10 == -1 || pos11 == -1 || pos1 == -1 || pos13 == -1) {
//    return;  // Skip malformed lines
//  }

  UserLastSampleMode = (pos4 != -1) ? line.substring(pos3 + 1, pos4) : "";
  UserLastSampleLocation = (pos9 != -1) ? line.substring(pos8 + 1, pos9) : "NO_LOC";
  UserLastVolume = (pos10 != -1) ? line.substring(pos9 + 1, pos10).toInt() : 0;
  UserLastStartDelay = (pos11 != -1) ? line.substring(pos10 + 1, pos11).toInt() : 0;
  UserLastNoofSamples = (pos12 != -1) ? line.substring(pos11 + 1, pos12).toInt() : 0;
  UserLastDelaybetwRuns = line.substring(pos12 + 1).toInt();
  myFile.close();
}

void getTime() {
  Str1="";
  if(now1.day()<10) {Str1='0';}
  Str1=Str1+now1.day()+"/";
  if(now1.month()<10) {Str1+='0';}
  Str1=Str1+now1.month()+"/"+now1.year();
  currentDate=Str1;
  Str1+=" ";
  if(now1.hour()<10) {Str1+='0';}
  Str1=Str1+now1.hour()+":";
  if(now1.minute()<10) {Str1+='0';}
  Str1=Str1+now1.minute()+":";
  if(now1.second()<10) {Str1+='0';}
  Str1=Str1+now1.second();
}

void getTime1() {
  DateTime futureTime = now1 + TimeSpan(Motor_Counter_Max);
  Str3 = "";
  if(futureTime.day() < 10) Str3 += '0';
  Str3 += String(futureTime.day()) + "/";
  if(futureTime.month() < 10) Str3 += '0';
  Str3 += String(futureTime.month()) + "/";
  Str3 += String(futureTime.year()) + " ";
  if(futureTime.hour() < 10) Str3 += '0';
  Str3 += String(futureTime.hour()) + ":";
  if(futureTime.minute() < 10) Str3 += '0';
  Str3 += String(futureTime.minute()) + ":";
  if(futureTime.second() < 10) Str3 += '0';
  Str3 += String(futureTime.second());
}

void LogActivity(String strAct) {
  getTime();
  ActivityTime=Str1;
  Activity=strAct;
  myFile = SD.open("/ActLog.csv", O_RDWR | O_CREAT | O_APPEND);
//  if (!SD.exists("/ActLog.csv")) {
//    myFile = SD.open("/ActLog.csv", FILE_WRITE);
//  } else {
//    myFile = SD.open("/ActLog.csv", O_RDWR);
//  }
  
  if (myFile) {
    myFile.print(UserId);myFile.print(",");
    myFile.print(Activity);myFile.print(",");
    myFile.println(ActivityTime);
    myFile.close();
  } else {
    //Serial.println("error opening dataLog.csv");
  }
}

void LogBatParameters() {
  getTime();
  ActivityTime=Str1;
  myFile = SD.open("/BatParam.csv", O_RDWR | O_CREAT | O_APPEND);
//  if (!SD.exists("/BatParam.csv")) {
//    myFile = SD.open("/BatParam.csv", FILE_WRITE);
//  } else {
//    myFile = SD.open("/BatParam.csv", O_RDWR);
//  }
  
  if (myFile) {
    myFile.print(ActivityTime);myFile.print(",");
    myFile.print(BAT_VTG);myFile.print(",");
    myFile.print(BAT_PER);myFile.print(",");
    myFile.println(CHG_VTG);
    myFile.close();
  } else {
    //Serial.println("error opening dataLog.csv");
  }
}

void Log_Report(String Status1) {
  SamplingStatus=Status1;
  
  if(SamplingStatus=="OK") {
    SamplingEnd=Str3;
  } else {
    getTime();SamplingEnd=Str1;
  }
  myFile = SD.open("/FR.csv", O_RDWR | O_CREAT | O_APPEND);
//  if (!SD.exists("/FR.csv")) {
//    myFile = SD.open("/FR.csv", FILE_WRITE);
//  } else {
//    myFile = SD.open("/FR.csv", O_RDWR);
//  }
  
  if (myFile) {
    myFile.print(SampleId);myFile.print("/");
    myFile.print(SampleName);myFile.print(",");
    myFile.print(UserId);myFile.print(",");
    myFile.print(Mode);myFile.print(","); //LogParams
    myFile.print(SamplingStart);myFile.print(","); //LogParams
    myFile.print(SamplingEnd);myFile.print(","); //
    myFile.print(SamplingStatus);myFile.print(","); //
    myFile.print(SamplingRemark);myFile.print(",");
    myFile.print(SamplingLocation);myFile.print(",");
    myFile.print(Motor_lts);myFile.print(",");//LogParams
    myFile.print(Start_Delay1_1);myFile.print(","); //LogParams
    myFile.print(No_of_Runs1);myFile.print(","); //LogParams
    myFile.println(Delay_between_Runs1);//myFile.print(",");
    //myFile.println(ActivityTime); //Samplnig Error
    myFile.close();
    //Serial.println("done.");
  }
  Log_DLS();
  Log_ULS();
  updateSampleID();
}

void Log_DLS() { 
  // Delete the file if it exists
  if (SD.exists("/DLS.csv")) {
    SD.remove("/DLS.csv");
  }

  // Create a new file (or overwrite)
  myFile = SD.open("/DLS.csv", O_WRITE | O_CREAT | O_TRUNC);

  if (myFile) {
    myFile.print(SampleId); myFile.print("/");
    myFile.print(SampleName); myFile.print(",");
    myFile.print(UserId); myFile.print(",");
    myFile.print(Mode); myFile.print(",");
    myFile.print(SamplingStart); myFile.print(",");
    myFile.print(SamplingEnd); myFile.print(",");
    myFile.print(SamplingStatus); myFile.print(",");
    myFile.print(SamplingRemark); myFile.print(",");
    myFile.print(SamplingLocation); myFile.print(",");
    myFile.print(Motor_lts); myFile.print(",");
    myFile.print(Start_Delay1_1); myFile.print(",");
    myFile.print(No_of_Runs1); myFile.print(",");
    myFile.println(Delay_between_Runs1);
    myFile.close();
  }
  getLastDeviceLogs();
}

void Log_ULS() { 
  // Build file name
  String UserFileName = "/" + UserId + "-LS.csv";

  // Delete existing file
  if (SD.exists(UserFileName)) {
    SD.remove(UserFileName);
  }

  // Always create a new file (truncate if exists)
  myFile = SD.open(UserFileName, O_WRITE | O_CREAT | O_TRUNC);

  if (myFile) {
    myFile.print(SampleId); myFile.print("/");
    myFile.print(SampleName); myFile.print(",");
    myFile.print(UserId); myFile.print(",");
    myFile.print(Mode); myFile.print(",");
    myFile.print(SamplingStart); myFile.print(",");
    myFile.print(SamplingEnd); myFile.print(",");
    myFile.print(SamplingStatus); myFile.print(",");
    myFile.print(SamplingRemark); myFile.print(",");
    myFile.print(SamplingLocation); myFile.print(",");
    myFile.print(Motor_lts); myFile.print(",");
    myFile.print(Start_Delay1_1); myFile.print(",");
    myFile.print(No_of_Runs1); myFile.print(",");
    myFile.println(Delay_between_Runs1); 

    myFile.close();
  }
  getLastUserLogs();
}

void ReadSampleId() {
//  SampleId=0;
//  SampleId = EEPROM.read(1) | (EEPROM.read(2) << 8);
  SampleId = ReadConfigParam("/FR.csv");
//  SampleId |= (long)EEPROM.read(1) << 0;  // Lower byte
//  SampleId |= (long)EEPROM.read(2) << 8;  // Next byte
//  SampleId |= (long)EEPROM.read(3) << 16; // Next byte
//  SampleId |= (long)EEPROM.read(4) << 24; // Upper byte
  if(SampleId>99999) {SampleName="S000" + String(SampleId);}
  else if(SampleId>9999) {SampleName="S0000" + String(SampleId);}
  else if(SampleId>999) {SampleName="S00000" + String(SampleId);}
  else if(SampleId>99) {SampleName="S000000" + String(SampleId);}
  else if(SampleId>9) {SampleName="S0000000" + String(SampleId);}
  else {SampleName="S00000000" + String(SampleId);}
  
  WriteTopway(0x00,0x32,SampleId);
  WriteString(0x00,0x01,0x80,SampleName);
}

void updateSampleID() {
  SampleId+=1;
  if(SampleId>99999) {SampleName="S000" + String(SampleId);}
  else if(SampleId>9999) {SampleName="S0000" + String(SampleId);}
  else if(SampleId>999) {SampleName="S00000" + String(SampleId);}
  else if(SampleId>99) {SampleName="S000000" + String(SampleId);}
  else if(SampleId>9) {SampleName="S0000000" + String(SampleId);}
  else {SampleName="S00000000" + String(SampleId);}
//  EEPROM.write(1, SampleId & 0xFF);  // Lower byte
//  EEPROM.write(2, (SampleId >> 8) & 0xFF);  // Next byte
//  EEPROM.commit();
  WriteTopway(0x00,0x32,SampleId);
  WriteString(0x00,0x01,0x80,SampleName);
}

String generatePassword() {
  String data = deviceID + currentDate;
  String password = "";

  unsigned long hash = 5381;  // Simple hash function
  for (int i = 0; i < data.length(); i++) {
    hash = ((hash << 5) + hash) + data[i];  // hash * 33 + char
  }

  // Generate a 6-character alphanumeric password
  for (int i = 0; i < 6; i++) {
    char c = (hash >> (i * 5)) % 62;  // Use bits from hash to get values
    if (c < 10) {
      password += char('0' + c);  // Numbers 0-9
    } else if (c < 36) {
      password += char('A' + (c - 10));  // Uppercase A-Z
    } else {
      password += char('a' + (c - 36));  // Lowercase a-z
    }
  }

  return password;
}

void ReadCal() {
//  now1 = rtc.now();

  File myFile = SD.open("/CAL.csv", FILE_READ);
  if (!myFile) {
//    Serial.println("Failed to open CAL.csv");
    return;
  }

  String lastLine = "";
  while (myFile.available()) {
    lastLine = myFile.readStringUntil('\n');  // Store the last line
  }
  myFile.close();

  if (lastLine.length() == 0) {
//    Serial.println("CAL.csv is empty.");
    return;
  }

  // Split the line by comma
  pos1 = lastLine.indexOf(',');
  pos2 = lastLine.indexOf(',', pos1 + 1);
  pos3 = lastLine.indexOf(',', pos2 + 1);

  String paramIdStr = lastLine.substring(0, pos1);
//  String calPwmStr  = lastLine.substring(pos1 + 1, pos2);
  calDateStr = lastLine.substring(pos2 + 1, pos3);
  dueDateStr = lastLine.substring(pos3 + 1);
  WriteString(0x00,0x1a,0x00,calDateStr);
  WriteString(0x00,0x1a,0x80,dueDateStr);
}

void ReadCalValidity() {
  // Convert DueDate to DateTime
  int d = dueDateStr.substring(0, 2).toInt();
  int m = dueDateStr.substring(3, 5).toInt();
  int y = dueDateStr.substring(6).toInt();

  DateTime dueDate(y, m, d);
  TimeSpan diff = dueDate - now1;

  if (diff.totalseconds() < 0) {
    WriteTopway(0x00,0x98,2); //Calibration Expired Popup
    
  } else if (diff.days() < 10) {
    WriteTopway(0x00,0x9a,diff.days());
    WriteTopway(0x00,0x98,3); //Calibration will expire in X days Popup
    CalStatus=true;
  } else {
    CalStatus=true;
  }
}

