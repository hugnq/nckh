#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>
#include <PMS.h>

#define red 8
#define yellow 9
#define green 10
LiquidCrystal_I2C lcd(0x27, 16, 2);
SoftwareSerial dustSerial(4, 5);
PMS pms(dustSerial);
PMS::DATA data;

long getdustdata();
void lcdinit();

void setup() {
  Serial.begin(9600);
  dustSerial.begin(9600);
  lcdinit();
  pinMode(green, OUTPUT);
  pinMode(red, OUTPUT);
  pinMode(yellow, OUTPUT);
}

void loop() {
  long bui25 = getdustdata();
  if(bui25 >= 0 && bui25 <= 30) {
    digitalWrite(green, HIGH);
    digitalWrite(red, LOW);
    digitalWrite(yellow, LOW);
  }
  else if ( bui25 >30 && bui25 <= 40) {
    digitalWrite(green, LOW);
    digitalWrite(red, LOW);
    digitalWrite(yellow, HIGH);
  }
  else if ( bui25 > 40) {
    digitalWrite(green, LOW);
    digitalWrite(red, HIGH);
    digitalWrite(yellow, LOW);
  }
}

long getdustdata() {
  if (pms.read(data)) {
    Serial.println(data.PM_AE_UG_10_0);
    Serial.println(data.PM_AE_UG_2_5);
    Serial.println(data.PM_AE_UG_1_0);

    char pm10Char[5];
    char pm25Char[5];
    char pm1Char[5];

    float pm10Float = data.PM_AE_UG_10_0;
    float pm25Float = data.PM_AE_UG_2_5;
    float pm1Float = data.PM_AE_UG_1_0;

    pm25Float = 1.33 * pow(pm25Float, 0.85);
    pm10Float = 1.06 * pm10Float;
    pm1Float = 0.66776 * pow(pm1Float, 1.1);

    uint16_t pm10Int = pm10Float + 0.5;
    uint16_t pm25Int = pm25Float + 0.5;
    uint16_t pm1Int = pm1Float + 0.5;

    sprintf(pm25Char, "%4d", pm25Int);
    lcd.setCursor(6, 0);
    lcd.print(pm25Char);

    sprintf(pm10Char, "%3d", pm10Int);
    lcd.setCursor(5, 1);
    lcd.print(pm10Char);

    sprintf(pm1Char, "%3d", pm1Int);
    lcd.setCursor(13, 1);
    lcd.print(pm1Char);

    return pm25Int;
  }
  return -1;
}

void lcdinit() {
  lcd.init();
  lcd.setCursor(0, 0);
  lcd.backlight();
  lcd.print("PM2.5:---- ug/m3");
  lcd.setCursor(0, 1);
  lcd.print("PM10:---");
  lcd.setCursor(9, 1);
  lcd.print("PM1:---");
}