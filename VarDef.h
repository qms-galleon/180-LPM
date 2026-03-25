#include <WiFi.h>
#include "RTClib.h"
#include <time.h>
#include <EEPROM.h>
//#include <FS.h>
#include "SPI.h"
//#include <SD.h>
#include <SdFat.h>
#include <Adafruit_ADS1X15.h>
Adafruit_ADS1115 ads;
//RTC Variables
RTC_DS1307 rtc;
DateTime now1,Setnow,future,diff;
DateTime ProfileStart1, ProfileEnd1;

SdFat SD;

WiFiServer wifiServer(80);

char daysOfTheWeek[7][12] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};
int date_set=0,month_set=0,year_set=0;
int hour_set=0,minute_set=0;
int StartHour, EndHour, StartMin, EndMin;

// NTP config
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 19800;  // IST = GMT+5:30
const int daylightOffset_sec = 0;


unsigned long previousMillis = 0;
unsigned long previousMillis1 = 0;

bool Read_Err=false;

const long interval = 1000;
const long interval1 = 100;
int Power_Off_Timer=0;
int Logout_Timer=0;
int icount;

//LCD Variables
int i;
String OutString;
int Motor_Bits_h;
int Motor_Bits_l;
int bitArray[16];
int packetOK=0;
int Motor_PWM[4];
int Motor_PWM1[4];
int Cal_PWM;
//int Cal_PWM1;
int Start_Delay1=0;
int Start_Delay1_1=0;
int Between_Delay1=0;
int CalID=0;
String calDate="Not_Set";
String CalDueDate="Not_Set";
String calDateStr="";
String dueDateStr="";

byte temp_l;
byte temp_h;
byte Output_l;
byte Output_h;

int No_of_Runs=1;
int No_of_Runs1=1;
int Delay_between_Runs=0;
int Delay_between_Runs1=0;
//Motor Status
bool Motor_Status1=false;
//bool Motor_Status2=false;
//bool Motor_Status3=false;
//bool Motor_Status4=false;
bool Cal_Status1=false;
int Motor_Counter=0;
int Motor_Counter1=0;
int Motor_Counter2=0;
int Motor_Counter_Max=0;
int Motor_Counter_Perc;
unsigned int Motor_lts;
unsigned int Motor_lts1;

//ANALOG INPUTS
float average;
int tn;
int MTR_VTG;
//const int MTR_VTG_Pin_1 = A3;
int BAT_VTG;
int BAT_PER;
//const int BAT_VTG_Pin = A7;
int CHG_VTG;
//const int CHG_VTG_Pin = A6;

bool ChargerStatus=false;
byte LogInterval=0;

int MTR_CUR;

//Outputs
/*const int LED_Out = 41;
const int Power_Out = 17;
const int OUT1 = 15;
const int RL1 = 16;

const int BUZZ = 12;*/

//ADC
bool ADSErr=false;
int dewpoint1;

int writeback_h=0;
int writeback_l=0;

String SerailIn;

//Display Variables
String Str1, TempStr;

//SD Card
File myFile;
File tempFile;
File myFile1;
File userFile;
//ESP
#define SD_CS 5
SPIClass spi = SPIClass(VSPI);
//const int chipSelect = 45;

String strError;
//String Str1;
String Str2;
String Str3;

//Device Details
String ModelNo = "";
String SoftwareVer="";
String UnitName="";
String EquipmentId="";
String deviceID = "";
String currentDate = "";

//Report Variables
//Activity Log
String UserId1="";
String Password1="";
String UserId="NO_USER";
String Password="";
String Activity="DevicePowerOn";
String ActivityTime;
int UserSrNo;
String UserFirstName="";
String UserLastName="";
String UserDept="";
String UserGroup="";
String UserStatus="";
bool LoginBit=false;
byte RetryLimits=0;
String ExpDate="";

//
String line;
int pos1;
int pos2;
int pos3;
int pos4;
int pos5;
int pos6;
int pos7;
int pos8;
int pos9;
int pos10;
int pos11;
int pos12;
int pos13;
int pos14;
int pos15;

//Device Logs
String LastUserId="NA";
String LastSampleId="NA";
String LastSampleName="NA";
String LastSampleMode="NA";
String LastSampleStart="NA";
String LastSampleEnd="NA";
String LastSampleStatus="NA";
String LastSampleRemark="NA";
String LastSampleLocation="NA";
int LastVolume=0;
int LastStartDelay=0;
int LastNoofSamples=0;
int LastDelaybetwRuns=0;


String UserLastSampleMode="NA";
String UserLastSampleLocation="NA";
int UserLastVolume=0;
int UserLastStartDelay=0;
int UserLastNoofSamples=0;
int UserLastDelaybetwRuns=0;

//Sample Data Report
int SampleId=0;
String strSampleId;
String SampleName;
String Mode;
String SamplingStart;
String SamplingEnd;
String SamplingStatus;
String SamplingRemark="NO_RMK";
String SamplingLocation;
String SamplingErr;
String Strfile="/Login.csv";
String inputString;
bool stringComplete;

//ESP 
String IpAddress="";
bool IPEnable=false;

int Page_No=0;

//Config
int ParamId;
String strParam="";
int LocationId=0;
String strLocation="";
String LocationStatus="Active";

int RemarkId=0;
String strRemark="";
String RemarkStatus="Active";

int RecipeId=0;
String strRecipe="";
String RecipeLoc="NO_LOC";
String RecipeMode="";
int RecipeVolume=0;
int RecipeStartDelay=0;
int RecipeNoOfRuns=1;
int RecipeDelayBetRun=0;
String RecipeStatus="Active";

int GroupId=0;
String strGroup="";
String GroupStatus="Active";
String Group;

int GUserId=0;
String strGUser="";
String GUserStatus="Active";
String FirstName="";
String LastName="";
String GUserDept="";
String GUserGroup="";
String GUserPass1="";
String GUserPass2="";
String GUserPass3="";

byte adr_h2, adr_m2, adr_l2;

int RecordCount=1;
int MaxRecordCount=0;

bool RecordStatus=false;

int batPopCounter=0;

//Error Parameters
int ErrorCounter=0;
int ErrorCounter1=0;
int ErrorCounter2=0;
int Hblock_Min=100;
int Hblock_Max=300;
int Hopen_Min=450;
int Hopen_Max=800;

bool CalStatus=false;

//
String Company_Name="";
String City_Name="";
String State_Name="";
String UnitName1="";
String EquipmentId1="";

// All 6 File MAIL 

