void func_power() {             //Настройка сна
  int8_t valu2 = 0;
  while (flag_isr = 1) {
    if (enc.tick()) {
      if (enc.left()) valu2--;
      if (enc.right()) valu2++;
      if (enc.click()) {
        if (valu2 == 1) {       //Если да, все оставляем на своих местах
          lcd.setCursor(12, 0);
          lcd.print("   ");
          return;
        }
        if (valu2 == 0) {
          flag_isr = 0;         //Если нет, уходим в сон
          return;
        }
      }
      lcd.setCursor(12, 0);
      if (valu2 > 1) valu2 = 0;
      if (valu2 < 0) valu2 = 1;
      if (valu2 == 0) lcd.print("OFF");
      if (valu2 == 1) {
        lcd.print("ON");
        lcd.print(" ");
      }
    }
  }
}
void func_blue() {              //Функция блютуз
  int8_t valu2 = 0;
  while (1) {
    if (enc.tick()) {
      if (enc.left()) valu2--;
      if (enc.right()) valu2++;
      if (enc.click()) {
        if (valu2 == 0) {       //Если нет, выключаем блютуз
          digitalWrite(blue_tr, LOW);
          lcd.setCursor(12, 1);
          lcd.print("   ");
          return;
        }
        if (valu2 == 1) {       //Если да, включаем блютуз
          digitalWrite(blue_tr, HIGH);
          lcd.setCursor(12, 1);
          lcd.print("   ");
          return;
        }
      }
      lcd.setCursor(12, 1);
      if (valu2 > 1) valu2 = 0;
      if (valu2 < 0) valu2 = 1;

      if (valu2 == 1) {         //Отображать Да
        lcd.print("ON");
        lcd.print(" ");
      }
      if (valu2 == 0)
        lcd.print("OFF");       //Отображать Нет


    }
  }
  lcd.setCursor(12, 1);
  lcd.print("   ");             //Выходим из функции блютуз
}
