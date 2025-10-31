#include <SoftwareSerial.h>
SoftwareSerial mySerial(2, 7); // RX, TX


#define _LCD_TYPE 1
#include <LCD_1602_RUS_ALL.h>
LCD_1602_RUS lcd(0x27, 16, 2);// адрес, столбцов, строк

#define DHTPIN 11
#include "DHT.h"
DHT dht(DHTPIN, DHT11);

#include <EncButton.h>
EncButton<EB_TICK, 3, 5, 4> enc;

#include <GyverPower.h>

volatile bool flag_isr;
volatile bool flag_blue;


uint32_t tmr;
uint32_t tmr_1;
uint32_t tmr_2;
uint32_t tmr_3;
uint32_t tmr_4;
uint32_t tmr_5;

uint8_t poch_ind = 0;
uint8_t gas_ind = 0;

uint8_t h = 0;
float t = 0.0;

char temp[] = "Температ: "; // 9 + 1 sim
char himi[] = "Влажность: "; // 11 + 1 sim
char poch[] = "Вл. Почвы: "; // 11 + 1 sim
char gas[] = "Ур. Газа: "; // 10 + 1 sim
char uvl[] = "Воздух.увл: "; // 12 + 1 sim
char poliv[] = "Полить: "; // 8 + 1 sim
char power_det[] = "Фон.режим: "; // 11 + 1 sim
char blue_det[] = "Bluetooth: "; // 11 + 1 sim
