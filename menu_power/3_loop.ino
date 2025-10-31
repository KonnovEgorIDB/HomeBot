void loop() {
  digitalWrite(soil_tr, HIGH); //Включить Увл.Почвы, Газ, Датчик Температуры
  tmr_4 = millis();
  while (millis() - tmr_4 < 1000) {}
  Serial.println("a");

  if (flag_isr == 1) Menu_LCD();          //Если сработал энкодер - запускаем меню
  lcd.clear();
  digitalWrite(lcd_tr, LOW);              //В конце выключаем экран
  Serial.println("b");

  if (millis() - tmr_5 > 20000) {
    digitalWrite(9, LOW); //Выключить увлажнитель
    digitalWrite(10, LOW);
  } //Выключить транзистор реле

  if (flag_blue == 1) BluetoothF();

  Serial.println("c");
  
  soil_gas();
  
  Serial.println("d");

  if (poch_ind < 10) {                    //Если меньше 10 процентов
    switch (!digitalRead(trans)) {
      case 1: poch_tmr(10); break;        //Есть вода - запустить помпу
        //case 0: no_water(); break;          //Нет воды - пищалка
    }
  }

  Serial.println("e");
  h = dht.readHumidity();         //Смотрим влажность в комнате
  //if (h < 50) fu2_tmr();                  //Если меньше 50 процентов, запустить увлажнитель

  //if (gas_ind > 80 or !digitalRead(gas_dig) == 1) no_water();

  Serial.println("sleep");
  delay(1500);

  digitalWrite(soil_tr, LOW);             //В конце выключаем Увл.Почвы, Газ, Датчик Температуры
  digitalWrite(pomp, LOW);
  power.sleepDelay(72000000);             //Спим 2 часа
}
