void soil_gas(){
  if (analogRead(A6) > 400) {                 //Если датчик почвы показывает больше 0 процентов
    poch_ind = map(analogRead(A6), 400, 700, 0, 100);
    poch_ind = constrain(poch_ind, 0, 100); }  //Влажность почвы в процентах
  else { poch_ind = 0; }

  if (analogRead(A7) > 60) {                //Если датчик газа показывает больше 0 процентов
    gas_ind = map(analogRead(A7), 60, 500, 0, 100);
    gas_ind = constrain(gas_ind, 0, 100); } //Аналоговый датчик газа в процентах
  else { gas_ind = 0; }
}
