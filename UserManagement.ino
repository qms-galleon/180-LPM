void UserId_Bits() {
  ReadTopway(0x00,0x66);
  if(Read_Err==false) {
    for (i = 7; i >= 0; i--) {
      bitArray[i] = (temp_l >> i) & 1;  // Extract each bit from the low byte
    }
    for (int i = 7; i >= 0; i--) {
      bitArray[i + 8] = (temp_h >> i) & 1;  // Extract each bit from the high byte
    }
    if(bitArray[0]==1) {CheckUserConfig(1);Reset_User_Bit();} //1      Add User Next Button
    if(bitArray[1]==1) {CheckUserConfig(2);Reset_User_Bit();} //2      User Setting1 First Name Length Popup
    if(bitArray[2]==1) {CheckUserConfig(3);Reset_User_Bit();} //4      User Setting2 Department Name Length Popup
    if(bitArray[3]==1) {CheckUserPassword();Reset_User_Bit();} //8      User Setting3 Password Length Popup
    if(bitArray[5]==1) {AddUser();Reset_User_Bit();} //32      User Setting3 Password Length Popup
    if(bitArray[6]==1) {CheckUserAccess();Reset_User_Bit();} //64      User Management Add Button
    if(bitArray[7]==1) {WriteTopway(0x00,0x74,1);Reset_User_Bit();} //128      Discard User button
    if(bitArray[8]==1) {Manage_User(3, "/USR.csv");Reset_User_Bit();} //256      Discard User Confirm button
    if(bitArray[9]==1) {CheckUserPassword1();Reset_User_Bit();} //512      Change Password
    if(bitArray[10]==1) {Manage_User(5, "/USR.csv");Reset_User_Bit();} //1024      Change Password
    
  }
}

void CheckUserAccess() {
  if(Group=="Admin" || Group=="SuperAdmin")  {
    DisplayPage(17);
  } else {
    WriteTopway(0x00,0xC0,1);
  }
}

void CheckUserConfig(byte ConfigParam) {
  if(ConfigParam==1) {Read_String(0x0f,0x80);if(Read_Err==false) {strGUser=Str2;}}
  else if(ConfigParam==2) {Read_String(0x10,0x00);}
  else if(ConfigParam==3) {Read_String(0x11,0x00);}
  if(Read_Err==false) {
    if(Str2.length() < 4 || Str2.length() > 15) {
      WriteTopway(0x00,0x72,1); //Length Warning Popup
    } else {
      if(ConfigParam==1) {CheckUser();}
      else if(ConfigParam==2) {DisplayPage(69);}
      else if(ConfigParam==3) {DisplayPage(70);}
    }
  }
}

void CheckUser() {
  // Check if user already exists
  bool userExists = false;
  myFile = SD.open("/USR.csv", FILE_READ);
  if (myFile) {
    String line;
    while (myFile.available()) {
      line = myFile.readStringUntil('\n');
      
      // Extract second field (username)
      int firstComma = line.indexOf(',');
      int secondComma = line.indexOf(',', firstComma + 1);
      if (firstComma != -1 && secondComma != -1) {
        String existingUser = line.substring(firstComma + 1, secondComma);
        existingUser.trim(); // Remove spaces/newlines

        if (existingUser == strGUser) {
          userExists = true;
          break;
        }
      }
    }
    myFile.close();
  }

  if (userExists) {
    //Serial.println("User already exists. Cannot add duplicate.");
    WriteTopway(0x00,0x76,1);
    return; // Stop execution if user already exists
  } else {
    DisplayPage(68);
  }

  //End Check
}

void CheckUserPassword() {
  Read_String(0x12,0x00);if(Read_Err==false) {GUserPass1=Str2;}
  Read_String(0x12,0x80);if(Read_Err==false) {GUserPass2=Str2;}
  if(GUserPass1.length() < 4 || GUserPass1.length() > 15) {
    WriteTopway(0x00,0x72,1);
  } else if(GUserPass1==GUserPass2) {
    DisplayPage(71);
  } else {
    WriteTopway(0x00,0x72,2);
  }
}

void CheckUserPassword1() {
  Read_String(0x23,0x00);if(Read_Err==false) {GUserPass1=Str2;}
  Read_String(0x23,0x80);if(Read_Err==false) {GUserPass2=Str2;}
  Read_String(0x24,0x00);if(Read_Err==false) {GUserPass3=Str2;}
  if(GUserPass1==Password1) {
    if(GUserPass2.length() < 4 || GUserPass2.length() > 15) {
      WriteTopway(0x00,0x72,1); //Length Popup
    } else if(GUserPass2==GUserPass3) {
      Manage_User(4, "/USR.csv"); //Change Password
      WriteTopway(0x00,0x72,3); //Password Changed Popup
    } else {
      WriteTopway(0x00,0x72,2); //Passowd do not match Popup
    }
  } else {
    WriteTopway(0x00,0x72,4); //Wrong Password
  }
}

void AddUser() {
  Read_String(0x0f,0x80);if(Read_Err==false) {strGUser=Str2;}
  Read_String(0x10,0x00);if(Read_Err==false) {FirstName=Str2;}
  Read_String(0x10,0x80);if(Read_Err==false) {LastName=Str2;}
  Read_String(0x11,0x00);if(Read_Err==false) {GUserDept=Str2;}
  Read_String(0x11,0x80);if(Read_Err==false) {GUserGroup=Str2;}
  Read_String(0x12,0x00);if(Read_Err==false) {GUserPass1=Str2;}

  myFile = SD.open("/USR.csv", O_RDWR | O_CREAT | O_APPEND);
  
  if (myFile) {
//    myFile.seekEnd();
    now1 = rtc.now();

    String strDate = "";
    if (now1.day() < 10) strDate += '0';
    strDate += String(now1.day()) + "/";
    if (now1.month() < 10) strDate += '0';
    strDate += String(now1.month()) + "/";
    strDate += String(now1.year());
    
    myFile.print(GUserId); myFile.print(",");
    myFile.print(strGUser); myFile.print(",");
    myFile.print(GUserPass1); myFile.print(",");
    myFile.print(FirstName); myFile.print(",");
    myFile.print(LastName); myFile.print(",");
    myFile.print(GUserDept); myFile.print(",");
    myFile.print(GUserGroup); myFile.print(",");
    myFile.print("Active"); myFile.print(",");
    myFile.print("1"); myFile.print(",");
    myFile.print("0"); myFile.print(",");
    myFile.println(strDate);
    myFile.close();
  }

  if (!SD.exists("/" + GUserGroup + ".csv")) {
    myFile = SD.open("/" + GUserGroup + ".csv", FILE_WRITE);
  } else {
    myFile = SD.open("/" + GUserGroup + ".csv", O_RDWR);
  }
  
  if (myFile) {
    myFile.print(GUserId); myFile.print(",");
    myFile.print(strGUser); myFile.print(",");
    myFile.println("Active");
    myFile.close();
  }

  //User File
  if (!SD.exists("/" + strGUser + ".csv")) {
    myFile = SD.open("/" + strGUser + ".csv", FILE_WRITE);
  } else {
    myFile = SD.open("/" + strGUser + ".csv", O_RDWR);
  }
  
  if (myFile) {
    myFile.print(GUserId); myFile.print(",");
    myFile.print(strGUser); myFile.print(",");
    myFile.println("Active");
    myFile.close();
  }
  
  LogActivity("UserCreated");
  GUserId++;
  WriteTopway(0x00,0x7e,GUserId);
  WriteTopway(0x00,0x76,1);
}

void Manage_User(byte ConfigParam, String Strfile1) {
  String STRLOC1;
  if(ConfigParam==1) {Read_String(0x04,0x80);}
  else if(ConfigParam==2) {Read_String(0x1e,0x00);}
  else if(ConfigParam==3) {Read_String(0x22,0x80);}
  else if(ConfigParam==4) {Read_String(0x21,0x00);}
  else if(ConfigParam==5) {Read_String(0x22,0x80);}
  if(Read_Err==false) {
    STRLOC1=Str2;
    WriteString(0x00,0x21,0x80,STRLOC1);
    tempFile = SD.open("/temp.csv", O_WRITE | O_CREAT | O_TRUNC);
    myFile = SD.open(Strfile1, O_READ);
    
    char line[128];
    while (myFile.fgets(line, sizeof(line))) {
      String row = String(line);
      row.trim();  // Remove \n or \r\n
  
      // Split the CSV row
      pos1 = row.indexOf(',');
      pos2 = row.indexOf(',', pos1 + 1);
      if(ConfigParam==3 || ConfigParam==4 || ConfigParam==5) {
        pos3 = row.indexOf(',', pos2 + 1);
        pos4 = row.indexOf(',', pos3 + 1);
        pos5 = row.indexOf(',', pos4 + 1);
        pos6 = row.indexOf(',', pos5 + 1);
        pos7 = row.indexOf(',', pos6 + 1);
        pos8 = row.indexOf(',', pos7 + 1);
        pos9 = row.indexOf(',', pos8 + 1);
        pos10 = row.indexOf(',', pos9 + 1);
      }
      if (pos1 == -1 || pos2 == -1) {
        // Malformed row, write it as is
        tempFile.println(row);
        continue;
      }
  
      String ID = row.substring(0, pos1);
      String STRLOC = row.substring(pos1 + 1, pos2);
      String STATUS; // = row.substring(pos2 + 1);
      String STRPWD;
      String STRNAME;
      String STRLN;
      String STRDEPT;
      String STRGRP;
      String STRFLOG;
      String STRRETRY;
      String STRDT;
      if(ConfigParam==3 || ConfigParam==4 || ConfigParam==5) {
        STRPWD = row.substring(pos2 + 1, pos3);
        STRNAME = row.substring(pos3 + 1, pos4);
        STRLN = row.substring(pos4 + 1, pos5);
        STRDEPT = row.substring(pos5 + 1, pos6);
        STRGRP = row.substring(pos6 + 1, pos7);
        STATUS = row.substring(pos7 + 1, pos8);
        STRFLOG = row.substring(pos8 + 1, pos9);
        STRRETRY = row.substring(pos9 + 1, pos10);
        STRDT = row.substring(pos10 + 1);
      } else {
        STATUS = row.substring(pos2 + 1);
      }
//      if (STRLOC == STRLOC1 && STATUS == "Active") {
//        STATUS = "Discard";
//      }
      if(ConfigParam==4) {
        if(STRLOC == STRLOC1) {STRPWD=GUserPass2;}
      } else if(ConfigParam==5) {
        if(STRLOC == STRLOC1) {STRPWD="1234";STRFLOG="0";} //Default Password
      } else if(STRLOC == STRLOC1 && STATUS == "Active") {
        STATUS = "Discard";
      }
      String newRow = ID + "," + STRLOC + "," + STRPWD + "," + STRNAME + "," + STRLN + "," + STRDEPT + "," + STRGRP + "," + STATUS + "," + STRFLOG + "," + STRRETRY + "," + STRDT;
      tempFile.println(newRow);
    }
    myFile.close();
    tempFile.close();
    
    SD.remove(Strfile1);
    SD.rename("/temp.csv", Strfile1);
    WriteTopway(0x00,0x74,2);  
  }
}

void Reset_User_Bit() {
  WriteTopway(0x00, 0x66, 0);
}

void Set_User_Bit(byte j, byte val) { 
    ReadTopway(0x00, 0x66); // Read current values into temp_h and temp_l
    if(Read_Err==false) {
      if (j < 8) {
          if (val == 1) {Output_l = temp_l | (1 << j);} else {Output_l = temp_l & ~(1 << j);}
          Output_h = temp_h;
      } else {
          j = j - 8;
          if (val == 1) {Output_h = temp_h | (1 << j);} else {Output_h = temp_h & ~(1 << j);}
          Output_l = temp_l;
      }
      WriteTopway_byte(0x00, 0x66, Output_h, Output_l);
    }
}
