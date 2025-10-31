void setup() {
  pinMode(blue_tr, OUTPUT);
  pinMode(relay_tr, OUTPUT);
  pinMode(soil_tr, OUTPUT);
  pinMode(pomp, OUTPUT);
  pinMode(lcd_tr, OUTPUT);
  pinMode(buzzer, OUTPUT);


  digitalWrite(lcd_tr, HIGH);
  digitalWrite(blue_tr, HIGH);
  tmr_4 = millis();
  while (millis() - tmr_4 < 1200) {}

  power.setSleepMode(POWERDOWN_SLEEP); // Режим Энергосбережения
  power.autoCalibrate();

  lcd.init();           // инициализация
  lcd.backlight();

  dht.begin();

  Serial.begin(9600);
  mySerial.begin(9600);

  attachInterrupt(0, PowerWakeUp_Blue, FALLING);
  attachInterrupt(1, PowerWakeUp, FALLING);

  pinMode(trans, INPUT_PULLUP);
  pinMode(gas_dig, INPUT_PULLUP);

  digitalWrite(lcd_tr, LOW);
  
}
void PowerWakeUp() {
  flag_isr = 1;
  power.wakeUp(); // Просыпаемся
}

void PowerWakeUp_Blue() {
  flag_blue = 1;
  power.wakeUp(); // Просыпаемся
}
