void BluetoothF() {
  digitalWrite(soil_tr, HIGH);
  delay(1500);

  if (mySerial.available()) {
    char data[30];
    int amount = mySerial.readBytesUntil(';', data, 30);
    data[amount] = NULL;
    delay(150);
    switch (data[0]) {
      case 'p': poch_tmr(10); break;
      case 'u': fu2_tmr(); break;
      case 'l': {
          digitalWrite(9, LOW); //Выключить увлажнитель
          digitalWrite(10, LOW);//Выключить транзистор реле
        } break;}
    
    delay(100);
    Serial.println(data);
    mySerial.flush();
    delay(150);
    Serial.flush();
    
  }

  h = dht.readHumidity();
  t = dht.readTemperature();

  soil_gas();

  mySerial.print(t, 1); //Температура
  mySerial.print('C');
  mySerial.print('|');

  mySerial.print(h); //Влажность
  mySerial.println('%');
  mySerial.print('|');

  mySerial.print(gas_ind);
  mySerial.println('%');
  mySerial.print('|');

  mySerial.print(poch_ind);
  mySerial.println('%');
  mySerial.print('|');

  switch(!digitalRead(12)){
    case 0: mySerial.println("Нет");
    case 1: mySerial.println("Есть");
  }
  mySerial.print('|');

  switch(digitalRead(9)){
    case 0: mySerial.println("Выкл."); break;
    case 1: mySerial.println("Вкл."); break;
  }
  mySerial.print('|');
  
  delay(150);

  Serial.println(digitalRead(9));

  digitalWrite(soil_tr, LOW);
  Serial.println("Bluetooth ending");
}
