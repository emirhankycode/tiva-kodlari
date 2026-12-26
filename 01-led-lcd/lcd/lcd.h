#ifndef LCD_H_
#define LCD_H_

#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"

#define LCDPORT     GPIO_PORTB_BASE
#define RS          GPIO_PIN_0
#define E           GPIO_PIN_1

#define D4          GPIO_PIN_4
#define D5          GPIO_PIN_5
#define D6          GPIO_PIN_6
#define D7          GPIO_PIN_7

void bekle_ms(uint32_t ms);

void lcdkomut(unsigned char);         // rs=0, önce üst sonra alt 4 bit, E darbesi
void lcdkarakteryaz(unsigned char);   // rs=1, önce üst sonra alt 4 bit, E darbesi
void LCDilkayarlar();                 // başlatma sırası
void lcdDlayarla(unsigned char);      // b=0: 4 bit, b=1: 8 bit (2 satır, 5x8 korunur)
void LCDTemizle();                    // 0x01
void LCDgit(unsigned char, unsigned char);  // (satır, sütun)
void LCDyazi(const char *);           // metni karakter karakter yazar

#endif /* LCD_H_ */
