void ProcessScreen() {
  DisplayPage(1); //Login Page
  WriteTopway(0x00,0xcc,0); //Disable Setting 2 touch screen
  WriteTime();
//  WriteString(0x00,0x00,0x80,"SAdmin");
//  WriteString(0x00,0x01,0x00,"1234");
  getDeviceDetails();
  getCompanyDetails();
//  getEquipmentDetails();
  getLastDeviceLogs();
  getMotorErrorParams();
  ReadSampleId();
  WriteClockParams();
  LocationId=ReadConfigParam("/LOC.csv");WriteTopway(0x00,0x6e,LocationId); //LOCATION
  RemarkId=ReadConfigParam("/RMK.csv");WriteTopway(0x00,0x70,RemarkId);  //REMARK
  RecipeId=ReadConfigParam("/RECP.csv");WriteTopway(0x00,0x7a,RecipeId);  
//  GroupId=ReadConfigParam("/GRP.csv");WriteTopway(0x00,0x7c,GroupId);WriteTopway(0x00,0xc2,GroupId-1);
  GUserId=ReadConfigParam("/USR.csv");WriteTopway(0x00,0x7e,GUserId);
  ShowMemoryInfo();
  CalID=ReadConfigParam("/CAL.csv");
  if(CalID==1) {
     WriteTopway(0x00,0x98,1);
  } else {
    ReadCal();
    ReadCalValidity();
  }
  
  WriteTemp();
}

void ShowMemoryInfo() {
  WriteTopway(0x00,0xc6,LocationId-1);
  WriteTopway(0x00,0xca,RemarkId-1);
  WriteTopway(0x00,0xc8,RecipeId-1);
  WriteTopway(0x00,0xc4,GUserId-1);
  WriteTopway(0x00,0xc2,SampleId);
}

void getCompanyDetails() {
  myFile = SD.open("/CompDet.CSV", FILE_READ);
  
  while (myFile.available()) {
    String line = myFile.readStringUntil('\n');  // Read a line from the file
    line.trim();  // Remove any trailing whitespace or newline characters

    // Split line into values using comma as a delimiter
    pos1 = line.indexOf(',');
    pos2 = line.indexOf(',', pos1 + 1);
//    pos3 = line.indexOf(',', pos2 + 1);
//    pos4 = line.indexOf(',', pos3 + 1);

    if (pos1 == -1 || pos2 == -1) {
      continue;  // Skip malformed lines
    }
    Company_Name = line.substring(0, pos1);
    City_Name = line.substring(pos1 + 1, pos2);
    State_Name = line.substring(pos2 + 1);
  }
  myFile.close();
  WriteString(0x00,0x1b,0x00,Company_Name);WriteString(0x00,0x1e,0x80,Company_Name);
  WriteString(0x00,0x1b,0x80,City_Name);WriteString(0x00,0x1f,0x00,City_Name);
  WriteString(0x00,0x1c,0x00,State_Name);WriteString(0x00,0x1f,0x80,State_Name);
}

void getEquipmentDetails() {
  myFile = SD.open("/EqpDet.CSV", FILE_READ);
  
  while (myFile.available()) {
    String line = myFile.readStringUntil('\n');  // Read a line from the file
    line.trim();  // Remove any trailing whitespace or newline characters

    // Split line into values using comma as a delimiter
    pos1 = line.indexOf(',');
//    pos2 = line.indexOf(',', pos1 + 1);

    if (pos1 == -1) {
      continue;  // Skip malformed lines
    }
    UnitName1 = line.substring(0, pos1);
    EquipmentId1 = line.substring(pos1 + 1);
  }
  myFile.close();
  WriteString(0x00,0x06,0x80,ModelNo);
  WriteString(0x00,0x07,0x00,SoftwareVer);
  WriteString(0x00,0x07,0x80,UnitName);
  WriteString(0x00,0x08,0x00,EquipmentId);
  WriteString(0x00,0x08,0x80,deviceID);
}

void WriteTemp() {
  WriteString(0x00,0x14,0x00,"");
  WriteString(0x00,0x14,0x80,"");
  WriteString(0x00,0x15,0x00,"");
  WriteString(0x00,0x15,0x80,"");
  WriteString(0x00,0x16,0x00,"");
  WriteString(0x00,0x16,0x80,"");
  WriteString(0x00,0x17,0x00,"");
  WriteString(0x00,0x17,0x80,"");
  WriteString(0x00,0x18,0x00,"");
  WriteString(0x00,0x18,0x80,"");
  
}

void WriteClockParams() {
  date_set=now1.day();
  month_set=now1.month();
  year_set=now1.year();
  hour_set=now1.hour();
  minute_set=now1.minute();
  WriteTopway(0x00,0x3C,date_set);
  WriteTopway(0x00,0x3E,month_set);
  WriteTopway(0x00,0x40,year_set);
  WriteTopway(0x00,0x42,hour_set);
  WriteTopway(0x00,0x44,minute_set);
}

/*int ReadConfigParam(String Strfile1) {
  int ParamId;
  if (SD.exists(Strfile1)) {
    myFile = SD.open(Strfile1, FILE_READ);  // Open CSV file
    String lastLine = readLastLine();
    myFile.close();
    int commaIndex = lastLine.indexOf(',');
    ParamId = (commaIndex != -1) ? lastLine.substring(0, commaIndex).toInt()+1 : lastLine.toInt()+1;
  } else {
    ParamId=1;
  }
  return ParamId;
}*/

int ReadConfigParam(String Strfile1) {
  int ParamId = 1;  // Default to 1 if the file doesn't exist or is empty

  if (SD.exists(Strfile1)) {
    myFile = SD.open(Strfile1, O_RDONLY);  // Open file for reading
    if (myFile) {
      String lastLine = readLastLine();
      myFile.close();

      // Parse the first field from the last line
      int commaIndex = lastLine.indexOf(',');
      ParamId = (commaIndex != -1) 
                ? lastLine.substring(0, commaIndex).toInt() + 1 
                : lastLine.toInt() + 1;
    }
  }

  return ParamId;
}

String readLastLine() {
  int fileSize = myFile.size();
  if (fileSize == 0) return "";  // Return empty string if file is empty

  String line = "";
  int pos = fileSize - 1;
  
  // Seek backward from the last byte to find the last line
  while (pos >= 0) {
    myFile.seek(pos);
    char c = myFile.read();

    // Stop when a newline is found, but avoid reading a trailing empty line
    if (c == '\n' && pos != fileSize - 1) {
      break; 
    }

    // Prepend the character (as we are reading backwards)
    line = c + line;
    pos--;
  }

  return line;  // Return the last line
}

/*String readLastLine() {
  int fileSize = myFile.size();
  if (fileSize == 0) return "";

  String line = "";
  for (int i = fileSize - 2; i >= 0; i--) { // Start near end
    myFile.seek(i);
    char c = myFile.read();
    if (c == '\n') break; // Found last newline, start reading next line
    line = c + line;
  }
  return line;
}*/
