void poch_tmr(int8_t val) {     //Работа помпы
  Serial.println("Pochva");
  uint32_t tmr_1 = millis();
  uint32_t tmr_2 = millis();
  uint8_t valu = val;
  while (millis() - tmr_1 < val * 1000) {
    digitalWrite(pomp, HIGH);   //Включить помпу
    if (millis() - tmr_2 > 1000) {
      valu--;
      tmr_2 = millis();
    }
  }
  digitalWrite(pomp, LOW);      //Выключить помпу
}

void no_water() {               //Отсутствие воды в емкости
  Serial.println("no water");
  uint32_t tmr = millis();
  for (uint8_t i = 0; i < 16; i++) {
    digitalWrite(6, !digitalRead(6));
    tmr = millis();
    while (millis() - tmr < 500) {}
  }
}

void func() {                   //Полив почвы через меню
  int val = 0;
  while (1) {
    if (enc.tick()) {
      if (enc.left()) val--;
      if (enc.right()) val++;   //Регулируем время
      if (enc.click()) {
        if (val > 0) {          //Если время больше 0
          fu_tmr(val);          //По установленному таймеру в меню включать помпу
          return;
        }
        else {
          lcd.setCursor(9, 1);  //Если ноль и меньше - стираем цифры
          lcd.print("   ");
          return;
        }
      }
      lcd.setCursor(9, 1);      //Стираем цифры по истечанию таймера
      lcd.print(val, DEC);
      lcd.print("  ");
    }
  }
}
void fu_tmr(int8_t val) {       //Работа помпы через меню
  uint32_t tmr_1 = millis();
  uint32_t tmr_2 = millis();
  uint8_t valu = val;
  Serial.println("Pomp Started");
  while (millis() - tmr_1 < val * 1000) {
    digitalWrite(pomp, HIGH);   //включить помпу
    if (millis() - tmr_2 > 1000) {
      lcd.setCursor(9, 1);
      lcd.print(valu - 1, DEC);
      lcd.print(" ");
      valu--;
      tmr_2 = millis();         //Уменьшаем действие таймера и цифры в меню
    }
    if (enc.tick()) {
      if (enc.click()) {
        lcd.setCursor(9, 1);
        lcd.print("   ");
        digitalWrite(pomp, LOW);//Выключить помпу
        return;
      }
    }
  }
  lcd.setCursor(9, 1);
  lcd.print("   ");
  digitalWrite(pomp, LOW);     //Выключить помпу
  Serial.println("Pomp ending");
}

void func_2() {                //Включить увлажнитель
  int8_t valu2 = 0;
  while (1) {
    if (enc.tick()) {          //Выбираем включать или нет
      if (enc.left()) valu2--;
      if (enc.right()) valu2++;
      if (enc.click()) {
        if (valu2 == 0) {      //Если нет - выходим
          lcd.setCursor(13, 0);
          lcd.print("   ");
          digitalWrite(9, LOW); //Выключить увлажнитель
          digitalWrite(10, LOW); //Выключить транзистор реле
          return;
        }
        if (valu2 == 1) {      //Если да - запускаем на установленный таймер
          fu2_tmr();
          return;
        }
      }
      lcd.setCursor(13, 0);
      if (valu2 > 1) valu2 = 0;
      if (valu2 < 0) valu2 = 1;
      if (valu2 == 1)
        lcd.print("YES");
      if (valu2 == 0) {
        lcd.print("NO");
        lcd.print(" ");
      }
    }
  }
}

void fu2_tmr() {        //Таймер Увлажнителя
  tmr_5 = millis();
  digitalWrite(10, HIGH); //Включить транзистор реле
  if (millis() - tmr_5 < 20000) {
    digitalWrite(9, HIGH); //Включить увлажнитель
    Serial.println("UVL");
    if (enc.tick()) {
      if (enc.click()) {
        lcd.setCursor(13, 0);
        lcd.print("   ");
        digitalWrite(9, LOW); //Выключить увлажнитель
        digitalWrite(10, LOW); //Выключить транзистор реле
        return;
      }
      }
  }
  else {
    digitalWrite(9, LOW); //Выключить увлажнитель
    digitalWrite(10, LOW); //Выключить транзистор реле
  }
  lcd.setCursor(13, 0);
  lcd.print("   ");

}
