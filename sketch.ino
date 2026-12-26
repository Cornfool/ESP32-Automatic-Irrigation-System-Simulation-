#include <Wire.h>
#include <RTClib.h>
#include <LiquidCrystal_I2C.h>

const int PIN_SOIL = 34, PIN_BUZZER = 19, PIN_RELAY = 27;
const int PIN_R = 26, PIN_G = 25, PIN_B = 33;

const int SOIL_KERING = 3365;
const int SOIL_BASAH  = 0;

const int BATAS_NYALA = 35;   
const int BATAS_MATI  = 60;  
const unsigned long MAKS_NYALA = 5UL * 60 * 1000;
const unsigned long JEDA       = 10UL * 60 * 1000;
const bool ABAIKAN_JADWAL = false;  

RTC_DS3231 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2);

bool pompa = false, alarmAktif = false, pernahSiram = false, sukses = false;
unsigned long mulai = 0, selesai = 0, bacaTerakhir = 0, bipTerakhir = 0;

void warna(bool r, bool g, bool b) {
  digitalWrite(PIN_R, r);
  digitalWrite(PIN_G, g);
  digitalWrite(PIN_B, b);
}

void setPompa(bool nyala) {
  pompa = nyala;
  digitalWrite(PIN_RELAY, nyala ? HIGH : LOW);
  if (nyala) mulai = millis();
  else { selesai = millis(); pernahSiram = true; }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_RELAY, OUTPUT);
  digitalWrite(PIN_RELAY, LOW);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_R, OUTPUT);
  pinMode(PIN_G, OUTPUT);
  pinMode(PIN_B, OUTPUT);

  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  if (!rtc.begin()) {
    lcd.print("RTC ERROR");
    Serial.println("RTC tidak terdeteksi");
    while (true) delay(1000);   
  }
  if (rtc.lostPower()) rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
}

void loop() {
  if (alarmAktif && millis() - bipTerakhir >= 5000) {
    bipTerakhir = millis();
    tone(PIN_BUZZER, 2000, 300);
  }


  if (pompa && millis() - mulai >= MAKS_NYALA) {
    setPompa(false);
    alarmAktif = true;
    sukses = false;
    Serial.println("TIMEOUT: cek air, selang, atau sensor");
  }

  if (millis() - bacaTerakhir < 3000) return;
  bacaTerakhir = millis();

  int raw = analogRead(PIN_SOIL);
  int lembap = constrain(map(raw, SOIL_KERING, SOIL_BASAH, 0, 100), 0, 100);
  DateTime now = rtc.now();
  int jam = now.hour();
  bool jadwal = ABAIKAN_JADWAL || (jam >= 6 && jam < 9) || (jam >= 16 && jam < 18);
  bool bolehJeda = !pernahSiram || millis() - selesai >= JEDA;

  if (lembap >= BATAS_MATI) alarmAktif = false;

  if (pompa && lembap >= BATAS_MATI) {
    setPompa(false);
    sukses = true;
  } else if (!pompa && !alarmAktif && lembap < BATAS_NYALA && jadwal && bolehJeda) {
    setPompa(true);
    sukses = false;
  }

  if (pompa) warna(0, 0, 1);
  else if (sukses && !bolehJeda && !alarmAktif) warna(0, 1, 0);
  else warna(1, 0, 0);

  char baris1[17], baris2[17];
  snprintf(baris1, sizeof(baris1), "%02d:%02d Lembap%3d%%", jam, now.minute(), lembap);
  snprintf(baris2, sizeof(baris2), "%-16s",
           pompa ? "Pompa: ON" : alarmAktif ? "Cek air/sensor!" : "Pompa: OFF");
  lcd.setCursor(0, 0);
  lcd.print(baris1);
  lcd.setCursor(0, 1);
  lcd.print(baris2);

  Serial.printf("%02d:%02d:%02d raw=%d lembap=%d%% jadwal=%d pompa=%s\n",
                jam, now.minute(), now.second(), raw, lembap, jadwal, pompa ? "ON" : "OFF");
}