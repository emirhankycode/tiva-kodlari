// TM4C123G LaunchPad - LCD 16x2 (4 bit) + UART0 saat/yazi protokolu
// Protokol:  '#' + "SS:DD:SN"   -> saat (sabit 8 karakter)
//            '*' + metin + '\n' -> alt satira yazilacak metin
// UART0: 9600 baud, 8N1 (PA0 = RX, PA1 = TX, USB uzerinden sanal COM port)
// Sistem saati: varsayilan 16 MHz (PIOSC)

#include <stdint.h>
#include "inc/tm4c123gh6pm.h"   // register adlari (TivaWare)

#define RS 0x01   // PB0
#define EN 0x02   // PB1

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

/* ---------------- SysTick: 1 saniye ---------------- */
void systick_init(void)
{
    NVIC_ST_CTRL_R    = 0;
    NVIC_ST_RELOAD_R  = 16000000 - 1;             // 16 MHz'de tam 1 saniye
    NVIC_ST_CURRENT_R = 0;
    NVIC_ST_CTRL_R    = 0x05;                     // ENABLE + sistem saati, kesme yok
}

/* ---------------- Saati LCD'ye yaz ---------------- */
void lcd_time(uint8_t h, uint8_t m, uint8_t s)
{
    lcd_goto(0, 0);
    lcd_data('0' + h / 10); lcd_data('0' + h % 10);
    lcd_data(':');
    lcd_data('0' + m / 10); lcd_data('0' + m % 10);
    lcd_data(':');
    lcd_data('0' + s / 10); lcd_data('0' + s % 10);
}

/* ---------------- Ana program ---------------- */
int main(void)
{
    uint8_t h = 0, m = 0, s = 0;
    uint8_t state = 0;       // 0: bekle, 1: saat okuyor, 2: yazi okuyor
    uint8_t idx = 0;
    uint8_t i;
    char buf[17];
    char c;

    lcd_init();
    uart_init();
    systick_init();
    lcd_time(h, m, s);

    while (1)
    {
        // 1 saniye doldu mu?
        if (NVIC_ST_CTRL_R & 0x10000)             // COUNT bayragi (okuyunca silinir)
        {
            s++;
            if (s == 60) { s = 0; m++; if (m == 60) { m = 0; h++; if (h == 24) h = 0; } }
            lcd_time(h, m, s);
        }

        // UART'tan karakter geldi mi?
        if ((UART0_FR_R & 0x10) == 0)             // RXFE = 0 -> veri var
        {
            c = (char)(UART0_DR_R & 0xFF);

            switch (state)
            {
            case 0:                               // ilk karaktere bak
                if (c == '#')      { state = 1; idx = 0; }
                else if (c == '*') { state = 2; idx = 0; }
                break;

            case 1:                               // saat: tam 8 karakter
                buf[idx++] = c;
                if (idx == 8)
                {
                    if (buf[2] == ':' && buf[5] == ':')
                    {
                        h = (buf[0] - '0') * 10 + (buf[1] - '0');
                        m = (buf[3] - '0') * 10 + (buf[4] - '0');
                        s = (buf[6] - '0') * 10 + (buf[7] - '0');
                        if (h > 23 || m > 59 || s > 59) { h = 0; m = 0; s = 0; }
                        lcd_time(h, m, s);
                    }
                    state = 0;
                }
                break;

            case 2:                               // yazi: '\n' gelene kadar
                if (c == '\n')
                {
                    lcd_goto(1, 0);
                    for (i = 0; i < 16; i++)
                        lcd_data(i < idx ? buf[i] : ' ');   // kalan kismi bosluk ile temizle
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
}
