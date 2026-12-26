#include "lcd.h"

void bekle_ms(uint32_t ms)
{
    SysCtlDelay((SysCtlClockGet() / 3000) * ms);
}

// Üst 4 biti D4-D7'ye yazar ve E darbesi verir
static void lcdyarim(unsigned char veri)
{
    GPIOPinWrite(LCDPORT, D4 | D5 | D6 | D7, veri & 0xF0);
    SysCtlDelay(100);
    GPIOPinWrite(LCDPORT, E, E);
    SysCtlDelay(100);
    GPIOPinWrite(LCDPORT, E, 0);
    SysCtlDelay(100);
}

void lcdkomut(unsigned char komut)
{
    GPIOPinWrite(LCDPORT, RS, 0);
    lcdyarim(komut & 0xF0);
    lcdyarim((komut << 4) & 0xF0);
    bekle_ms(2);
}

void lcdkarakteryaz(unsigned char c)
{
    GPIOPinWrite(LCDPORT, RS, RS);
    lcdyarim(c & 0xF0);
    lcdyarim((c << 4) & 0xF0);
    bekle_ms(1);
}

void lcdDlayarla(unsigned char b)
{
    if (b == 0) lcdkomut(0x28);   // 4 bit, 2 satır, 5x8
    else        lcdkomut(0x38);   // 8 bit, 2 satır, 5x8
}

void LCDTemizle()
{
    lcdkomut(0x01);
    bekle_ms(5);
}

void LCDilkayarlar()
{
    GPIOPinWrite(LCDPORT, RS, 0);
    bekle_ms(20);                 // en az 15 ms
    lcdyarim(0x30); bekle_ms(5);
    lcdyarim(0x30); bekle_ms(5);
    lcdyarim(0x30); bekle_ms(5);
    lcdyarim(0x20); bekle_ms(5);  // 4 bit moda geç (sadece üst yarı)
    lcdDlayarla(0);               // 0x28
    lcdkomut(0x0C);               // ekran açık, imleç kapalı
    lcdkomut(0x06);               // yazdıktan sonra imleç sağa
    LCDTemizle();
}

void LCDgit(unsigned char satir, unsigned char sutun)
{
    if (satir == 1) lcdkomut(0x80 + sutun);
    else            lcdkomut(0xC0 + sutun);
}

void LCDyazi(const char *s)
{
    while (*s) lcdkarakteryaz(*s++);
}
