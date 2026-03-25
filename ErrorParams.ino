void getMotorErrorParams() {
  myFile = SD.open("/Motor.CSV", FILE_READ);
  if (!myFile) {
//    WriteString(0x00,0x06,0x80,UserId);
    WriteTopway(0x00,0xce,Hblock_Min);
    WriteTopway(0x00,0xd0,Hblock_Max);
    WriteTopway(0x00,0xd2,Hopen_Min);
    WriteTopway(0x00,0xd4,Hopen_Max);
    return;
  }
  while (myFile.available()) {
    String line = myFile.readStringUntil('\n');  // Read a line from the file
    line.trim();  // Remove any trailing whitespace or newline characters

    // Split line into values using comma as a delimiter
    pos1 = line.indexOf(',');
    pos2 = line.indexOf(',', pos1 + 1);
    pos3 = line.indexOf(',', pos2 + 1);

    if (pos1 == -1 || pos2 == -1 || pos3 == -1) {
      continue;  // Skip malformed lines
    }
    Hblock_Min = line.substring(0, pos1).toInt();
    Hblock_Max = line.substring(pos1 + 1, pos2).toInt();
    Hopen_Min = line.substring(pos2 + 1, pos3).toInt();
    Hopen_Max = line.substring(pos3 + 1).toInt();
  }
  myFile.close();
  
  WriteTopway(0x00,0xce,Hblock_Min);
  WriteTopway(0x00,0xd0,Hblock_Max);
  WriteTopway(0x00,0xd2,Hopen_Min);
  WriteTopway(0x00,0xd4,Hopen_Max);
}

void WriteMotorDetails() {
  ReadTopway(0x00,0xce);if(Read_Err==false) {Hblock_Min = (temp_h << 8) | temp_l;}
  ReadTopway(0x00,0xd0);if(Read_Err==false) {Hblock_Max = (temp_h << 8) | temp_l;}
  ReadTopway(0x00,0xd2);if(Read_Err==false) {Hopen_Min = (temp_h << 8) | temp_l;}
  ReadTopway(0x00,0xd4);if(Read_Err==false) {Hopen_Max = (temp_h << 8) | temp_l;}
  
  if (SD.exists("/Motor.CSV")) {
    SD.remove("/Motor.CSV");
  }

  // Create a new file (or overwrite)
  myFile = SD.open("/Motor.CSV", O_WRITE | O_CREAT | O_TRUNC);
//  WriteTopway(0x00,0x72,0);
  if (myFile) {
    myFile.print(Hblock_Min); myFile.print(",");
    myFile.print(Hblock_Max); myFile.print(",");
    myFile.print(Hopen_Min); myFile.print(",");
    myFile.println(Hopen_Max);
    myFile.close();
  }
  LogActivity("MotorDetailsUpdated");WriteTopway(0x00,0x72,4);
}

/*void SetBG(int PageNo, int strID, int ColorID) { //0 - Black, 1 - White, 2 - Red, 3 - Green, 4 - Orange
  BGCmd();
  Serial.write((byte) PageNo);
  Serial.write((byte) strID);
  if(ColorID==0) {Serial.write((byte) 0xff);Serial.write((byte) 0xff);Serial.write((byte) 0xff);}
  else if(ColorID==1) {Serial.write((byte) 0x00);Serial.write((byte) 0x00);Serial.write((byte) 0x00);}
  else if(ColorID==2) {Serial.write((byte) 0x00);Serial.write((byte) 0xf0);Serial.write((byte) 0x00);}
  else if(ColorID==3) {Serial.write((byte) 0x00);Serial.write((byte) 0x0f);Serial.write((byte) 0x00);}
  else if(ColorID==4) {Serial.write((byte) 0x00);Serial.write((byte) 0xff);Serial.write((byte) 0x00);}
  EndPacket();
}

void SetFG(int PageNo, int strID, int ColorID) { //0 - Black, 1 - White, 2 - Red, 3 - Green, 4 - Orange
  FGCmd();
  Serial.write((byte) PageNo);
  Serial.write((byte) strID);
  if(ColorID==0) {Serial.write((byte) 0xff);Serial.write((byte) 0xff);Serial.write((byte) 0xff);}
  else if(ColorID==1) {Serial.write((byte) 0x00);Serial.write((byte) 0x00);Serial.write((byte) 0x00);}
  else if(ColorID==2) {Serial.write((byte) 0x00);Serial.write((byte) 0xf0);Serial.write((byte) 0x00);}
  else if(ColorID==3) {Serial.write((byte) 0x00);Serial.write((byte) 0x0f);Serial.write((byte) 0x00);}
  else if(ColorID==4) {Serial.write((byte) 0x00);Serial.write((byte) 0xff);Serial.write((byte) 0x00);}
  EndPacket();
}

void BGCmd() {
  Serial.write(0xaa);
  Serial.write(0x7e);// write command
  Serial.write((byte) 0x00); //00 - Str, 01 - N16/N32
  Serial.write((byte) 0x00);
}

void FGCmd() {
  Serial.write(0xaa);
  Serial.write(0x7f);// VP_N16 write command
  Serial.write((byte) 0x00);
  Serial.write((byte) 0x00);
}*/
