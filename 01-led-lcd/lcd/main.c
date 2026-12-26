#include "lcd.h"

int main(void)
{
    uint8_t i;

    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ |
                   SYSCTL_OSC_MAIN);   // 40 MHz
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) {}
    GPIOPinTypeGPIOOutput(LCDPORT, RS | E | D4 | D5 | D6 | D7);

    LCDilkayarlar();

    // Ortalı isim ve numara (sütunlar 0'dan başlar)
    LCDgit(1, 2); LCDyazi("EMIRHAN KAYA");
    LCDgit(2, 3); LCDyazi("B250100353");

    bekle_ms(3000);
    LCDTemizle();

    // İmleç ve kaydırma komutları (ekran boşken)
    lcdkomut(0x0E); bekle_ms(500);   // imleç AÇIK
    lcdkomut(0x0C); bekle_ms(500);   // imleç KAPALI
    lcdkomut(0x1C); bekle_ms(300);   // ekranı SAĞA kaydır
    lcdkomut(0x18); bekle_ms(300);   // ekranı SOLA kaydır
    lcdkomut(0x02); bekle_ms(5);     // başa dön

    while (1)
    {
        lcdkomut(0x02);
        bekle_ms(5);
        LCDgit(2, 15);
        LCDyazi("TIVA");

        for (i = 0; i < 20; i++)
        {
            lcdkomut(0x18);          // sola kaydır
            bekle_ms(250);
        }
        LCDTemizle();
    }
}
