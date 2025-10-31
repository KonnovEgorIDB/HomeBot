void Menu_LCD () {                       //Включение меню по прерыванию
  digitalWrite(lcd_tr, HIGH);            //Включаем дисплей
  digitalWrite(soil_tr, HIGH);            //Включаем датчики

  tmr_4 = millis();
  while (millis() - tmr_4 < 1000) {}

  lcd.init();           // инициализация
  lcd.backlight();

  lcd.clear();

  int8_t i = 0;

  while (flag_isr == 1) {   
    soil_gas();
    
    if (enc.tick()) {
      if (enc.left()) i--;
      if (enc.right()) i++;
      if (enc.click()) {
        switch (i) {
          case 5: func(); break;        //Функция почвы
          case 4: func_2(); break;      //Функция увлажнителя
          case 6: func_power(); break;  //Функция ухода в сон
          case 7: func_blue(); break;   //Функция выключения блютуз
        }
      }
    }
    if (i > 7) i = 0;                   //Дописать
    if (i < 0) i = 7;

    if (i == 0 or i == 1) {             //1-е меню
      if (millis() - tmr > 2000) {
        h = dht.readHumidity(); //Показания датчиков температуры
        t = dht.readTemperature();
        lcd.setCursor(1, 0);            //Температура
        lcd.print(temp);
        lcd.print(t, 1);
        lcd.write(223);

        lcd.setCursor(1, 1);            //Влажность
        lcd.print(himi);
        lcd.print(h, DEC);
        lcd.print("%");
        tmr = millis();
      }
    }

    if (i == 2 or i == 3) {             //2-е меню
      if (millis() - tmr_1 > 2000) {
        lcd.setCursor(1, 0);            //Почва
        lcd.print(poch);
        lcd.print(poch_ind, DEC);
        lcd.print("%   ");

        lcd.setCursor(1, 1);            //Газ
        lcd.print(gas);
        lcd.print(gas_ind, DEC);
        lcd.print("%    ");
        tmr_1 = millis();
      }
    }

    if (i == 4 or i == 5) {             //3-е меню
      if (millis() - tmr_2 > 2000) {
        lcd.setCursor(1, 0);            //Увлажнить
        lcd.print(uvl);
        lcd.print("   ");

        lcd.setCursor(1, 1);            //Полить
        lcd.print(poliv);
        lcd.print("       ");

        tmr_2 = millis();
      }
    }
    if (i == 6 or i == 7) {             //4-е меню
      if (millis() - tmr_3 > 2000) {
        lcd.setCursor(1, 0);            //Фоновый режим
        lcd.print(power_det);
        lcd.print("    ");
        lcd.setCursor(1, 1);            //Bluetooth
        lcd.print(blue_det);
        lcd.print("    ");

        tmr_3 = millis();
      }
    }
    switch (i % 2) {                    //Работа указателя
      case 0: ukaz(); break;
      case 1: ukaz_2(); break;
    }

  }
}
