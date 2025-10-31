void ukaz() {                 //Управление указателем (Стрелкой)
  lcd.setCursor(0, 0);
  lcd.write(126);
  lcd.setCursor(0, 1);
  lcd.print(" ");
}
void ukaz_2() {
  lcd.setCursor(0, 1);
  lcd.write(126);
  lcd.setCursor(0, 0);
  lcd.print(" ");

}
