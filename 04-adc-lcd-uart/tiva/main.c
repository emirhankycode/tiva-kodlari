#include <stdint.h>
#include "inc/tm4c123gh6pm.h"   // register adlari (TivaWare)
#include <stdbool.h>
#include "driverlib/sysctl.h"

#define RS 0x01   // PB0
#define EN 0x02   // PB1

/* ---------------- Kesme ile ana program arasi ortak degiskenler ---------------- */
volatile uint32_t zaman = 0;        // gun icindeki saniye (saat*3600 + dakika*60 + saniye)
volatile uint8_t  saniye_flag = 0;  // SysTick: 1 saniye doldu
volatile uint8_t  saat_flag = 0;    // UART: yeni saat geldi
volatile uint8_t  yazi_flag = 0;    // UART: yeni yazi geldi
volatile char     yazi[17];         // alt satira yazilacak metin
volatile uint8_t  yazi_len = 0;

/* ---------------- Gecikme ---------------- */
void delay_us(uint32_t us)
{
    volatile uint32_t i;
    for (i = 0; i < us * 3; i++);      // yaklasik, LCD icin yeterli
}

void delay_ms(uint32_t ms)
{
    while (ms--) delay_us(1000);
}

/* ---------------- LCD (4 bit) ---------------- */
void lcd_pulse(void)
{
    GPIO_PORTB_DATA_R |= EN;
    delay_us(2);
    GPIO_PORTB_DATA_R &= ~EN;
    delay_us(2);
}

void lcd_nibble(uint8_t nib, uint8_t rs)
{
    GPIO_PORTB_DATA_R = ((nib & 0x0F) << 4) | rs;   // PB4-PB7 = veri, PB0 = RS, PB1 = 0
    lcd_pulse();
}

void lcd_send(uint8_t data, uint8_t rs)
{
    lcd_nibble(data >> 4, rs);       // once ust 4 bit
    lcd_nibble(data & 0x0F, rs);     // sonra alt 4 bit
    delay_us(50);
}

void lcd_cmd(uint8_t c)
{
    lcd_send(c, 0);
    if (c <= 0x03) delay_ms(2);      // clear ve home yavas
}

void lcd_data(uint8_t d)
{
    lcd_send(d, RS);
}

void lcd_goto(uint8_t row, uint8_t col)
{
    lcd_cmd((row ? 0xC0 : 0x80) + col);
}

void lcd_init(void)
{
    SYSCTL_RCGCGPIO_R |= 0x02;                    // Port B clock
    while ((SYSCTL_PRGPIO_R & 0x02) == 0);
    GPIO_PORTB_DIR_R |= 0xF3;                     // PB0, PB1, PB4-PB7 cikis
    GPIO_PORTB_DEN_R |= 0xF3;

    delay_ms(50);
    lcd_nibble(0x03, 0); delay_ms(5);             // 4 bit moda gecis dizisi
    lcd_nibble(0x03, 0); delay_us(150);
    lcd_nibble(0x03, 0); delay_us(150);
    lcd_nibble(0x02, 0); delay_us(150);

    lcd_cmd(0x28);   // 4 bit, 2 satir, 5x8
    lcd_cmd(0x0C);   // ekran acik, imlec kapali
    lcd_cmd(0x06);   // yazdikca imlec saga
    lcd_cmd(0x01);   // ekrani temizle
}

void lcd_time(uint8_t h, uint8_t m, uint8_t s)
{
    lcd_goto(0, 0);
    lcd_data('0' + h / 10); lcd_data('0' + h % 10);
    lcd_data(':');
    lcd_data('0' + m / 10); lcd_data('0' + m % 10);
    lcd_data(':');
    lcd_data('0' + s / 10); lcd_data('0' + s % 10);
}

void lcd_temp(uint32_t t)
{
    lcd_goto(0, 9);                               // saatin yanina: "12:23:56 25.3 C"
    lcd_data(t >= 100 ? '0' + t / 100 : ' ');
    lcd_data('0' + (t / 10) % 10);
    lcd_data('.');
    lcd_data('0' + t % 10);
    lcd_data(0xDF);                               // derece isareti
    lcd_data('C');
}

// "zaman" degiskenini saat:dakika:saniye olarak LCD'ye yazar
void show_time(void)
{
    uint32_t z = zaman;                           // tek okuma, kesme arada degistirse bile tutarli
    lcd_time(z / 3600, (z % 3600) / 60, z % 60);
}

/* ---------------- UART0 ---------------- */
void uart_init(void)
{
    SYSCTL_RCGCUART_R |= 0x01;                    // UART0 clock
    SYSCTL_RCGCGPIO_R |= 0x01;                    // Port A clock
    while ((SYSCTL_PRGPIO_R & 0x01) == 0);

    UART0_CTL_R &= ~0x01;                         // ayar icin kapat
    UART0_IBRD_R = 104;                           // 16 MHz / (16 * 9600) = 104.1667
    UART0_FBRD_R = 11;                            // 0.1667 * 64 + 0.5 = 11
    UART0_LCRH_R = 0x70;                          // 8 bit, FIFO acik, parity yok, 1 stop
    UART0_CC_R   = 0x00;                          // sistem saati
    UART0_CTL_R  = 0x301;                         // UARTEN + TXE + RXE

    GPIO_PORTA_AFSEL_R |= 0x03;                   // PA0, PA1 alternatif fonksiyon
    GPIO_PORTA_PCTL_R = (GPIO_PORTA_PCTL_R & 0xFFFFFF00) | 0x00000011;
    GPIO_PORTA_DEN_R  |= 0x03;
    GPIO_PORTA_AMSEL_R &= ~0x03;
}

void uart_putc(char c)
{
    while (UART0_FR_R & 0x20);                    // TXFF = 1 ise dolu, bekle
    UART0_DR_R = c;
}

// Sicakligi "T25.3\n" seklinde gonderir (t = 0.1 derece biriminde)
void uart_send_temp(uint32_t t)
{
    uart_putc('T');
    if (t >= 100) uart_putc('0' + t / 100);
    uart_putc('0' + (t / 10) % 10);
    uart_putc('.');
    uart_putc('0' + t % 10);
    uart_putc('\n');
}

/* ---------------- ADC (LM35 -> PE3 / AIN0) ---------------- */
void adc_init(void)
{
    SYSCTL_RCGCGPIO_R |= 0x10;                    // Port E clock
    while ((SYSCTL_PRGPIO_R & 0x10) == 0);
    GPIO_PORTE_AFSEL_R |= 0x08;                   // PE3 alternatif fonksiyon
    GPIO_PORTE_DEN_R   &= ~0x08;                  // dijital kapali
    GPIO_PORTE_AMSEL_R |= 0x08;                   // analog acik

    SYSCTL_RCGCADC_R |= 0x01;                     // ADC0 clock
    while ((SYSCTL_PRADC_R & 0x01) == 0);

    ADC0_ACTSS_R &= ~0x08;                        // SS3 ayar icin kapat
    ADC0_CC_R     = 0x01;                         // ADC saati: PIOSC
    ADC0_PC_R     = 0x01;                         // 125 ksps
    ADC0_EMUX_R  &= ~0xF000;                      // SS3: yazilimla tetikleme
    ADC0_SSMUX3_R = 0;                            // AIN0 (PE3)
    ADC0_SSCTL3_R = 0x06;                         // END0 + IE0 (tek ornek)
    ADC0_ACTSS_R |= 0x08;                         // SS3 ac
}

// 16 olcumun ortalamasi; sonuc 0.1 derece biriminde (LM35: 10 mV/derece)
uint32_t temp_read(void)
{
    uint32_t sum = 0, v, i;

    for (i = 0; i < 16; i++)
    {
        ADC0_PSSI_R = 0x08;                       // olcumu baslat
        while ((ADC0_RIS_R & 0x08) == 0);         // bitmesini bekle
        v = ADC0_SSFIFO3_R & 0xFFF;               // 12 bit sonuc
        ADC0_ISC_R = 0x08;                        // bayragi sil
        sum += v;
    }
    sum /= 16;

    v = (sum * 3300) / 4096;                      // milivolt = 0.1 derece (10 mV/derece)
    if (v > 999) v = 999;
    return v;
}

/* ================= KESME SERVIS RUTINLERI ================= */

// SysTick kesmesi: her 1 saniyede bir calisir
void SysTickISR(void)
{
    zaman++;
    if (zaman >= 86400) zaman = 0;                // 24 saat dolunca basa don
    saniye_flag = 1;                              // ana donguye "ekrani guncelle" haberi
}

// UART0 kesmesi: karakter gelince calisir
void UART0ISR(void)
{
    static uint8_t state = 0;                     // 0: bekle, 1: saat okuyor, 2: yazi okuyor
    static uint8_t idx = 0;
    static char buf[17];
    uint8_t i, h, m, s;
    char c;

    UART0_ICR_R = 0x50;                           // RX ve zaman asimi kesme bayraklarini sil

    while ((UART0_FR_R & 0x10) == 0)              // FIFO'da veri varken oku
    {
        c = (char)(UART0_DR_R & 0xFF);

        switch (state)
        {
        case 0:                                   // ilk karaktere bak
            if (c == '#')      { state = 1; idx = 0; }
            else if (c == '*') { state = 2; idx = 0; }
            break;

        case 1:                                   // saat: tam 8 karakter
            buf[idx++] = c;
            if (idx == 8)
            {
                if (buf[2] == ':' && buf[5] == ':')
                {
                    h = (buf[0] - '0') * 10 + (buf[1] - '0');
                    m = (buf[3] - '0') * 10 + (buf[4] - '0');
                    s = (buf[6] - '0') * 10 + (buf[7] - '0');
                    if (h <= 23 && m <= 59 && s <= 59)
                    {
                        zaman = (uint32_t)h * 3600 + (uint32_t)m * 60 + s;
                        saat_flag = 1;
                    }
                }
                state = 0;
            }
            break;

        case 2:                                   // yazi: '\n' gelene kadar
            if (c == '\n')
            {
                for (i = 0; i < idx; i++) yazi[i] = buf[i];
                yazi_len = idx;
                yazi_flag = 1;
                state = 0;
            }
            else if (c != '\r' && idx < 16)
            {
                buf[idx++] = c;
            }
            break;
        }
    }
}

/* ---------------- Kesme vektor tablosu ----------------
   Kesme rutinlerinin adreslerini vektor tablosuna yazmak gerekir. Baslangic dosyasinin
   (startup) icindeki isimlere bagimli olmamak icin tabloyu RAM'e kopyalayip iki girisi
   kendimiz degistiriyoruz. */
uint32_t ramVectors[155] __attribute__((aligned(1024)));

void vectors_relocate(void)
{
    volatile uint32_t *rom = (volatile uint32_t *)0x00000000;   // flash'taki asil tablo
    uint32_t i;

    for (i = 0; i < 155; i++) ramVectors[i] = rom[i];

    ramVectors[15]     = (uint32_t)&SysTickISR;   // 15. giris: SysTick
    ramVectors[16 + 5] = (uint32_t)&UART0ISR;     // 16 + IRQ5: UART0

    NVIC_VTABLE_R = (uint32_t)ramVectors;
}

/* ---------------- Kesmeleri ac ---------------- */
void systick_init(void)
{
    NVIC_ST_CTRL_R    = 0;
    NVIC_ST_RELOAD_R  = 16000000 - 1;             // 16 MHz'de tam 1 saniye
    NVIC_ST_CURRENT_R = 0;
    NVIC_ST_CTRL_R    = 0x07;                     // ENABLE + KESME ACIK + sistem saati
}

void uart_irq_init(void)
{
    UART0_IM_R = 0x50;                            // RXIM (bit 4) + RTIM (bit 6, zaman asimi)
    NVIC_EN0_R = (1 << 5);                        // NVIC'te UART0 (IRQ5) kesmesini ac
}

/* ---------------- Ana program ---------------- */
int main(void)
{
    uint32_t t;
    uint8_t i;

    // PLL acik, islemci 200 / 12.5 = 16 MHz (ADC icin PLL gerekli)
    SysCtlClockSet(SYSCTL_SYSDIV_12_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    lcd_init();
    uart_init();
    adc_init();
    vectors_relocate();

    show_time();
    t = temp_read();
    lcd_temp(t);

    systick_init();                               // SysTick kesmesi basliyor
    uart_irq_init();                              // UART kesmesi basliyor

    while (1)
    {
        // SysTick kesmesi 1 saniye doldu dedi
        if (saniye_flag)
        {
            saniye_flag = 0;
            show_time();
            t = temp_read();                      // sicakligi oku
            lcd_temp(t);                          // LCD'ye yaz
            uart_send_temp(t);                    // C# programina gonder
        }

        // UART kesmesi yeni saat geldi dedi
        if (saat_flag)
        {
            saat_flag = 0;
            show_time();
        }

        // UART kesmesi yeni yazi geldi dedi
        if (yazi_flag)
        {
            yazi_flag = 0;
            lcd_goto(1, 0);
            for (i = 0; i < 16; i++)
                lcd_data(i < yazi_len ? yazi[i] : ' ');   // kalan kismi bosluk ile temizle
        }
    }
}
