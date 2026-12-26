#include <stdint.h>
#include <stdbool.h>
#include "inc/tm4c123gh6pm.h"   // register adlari (TivaWare)
#include "driverlib/interrupt.h"  // IntRegister (TivaWare)

// Başlangıç saatini buradan ayarlayabilirsin
#define BASLANGIC_SAAT    23
#define BASLANGIC_DAKIKA  26
#define BASLANGIC_SANIYE  0

// Kesme ile ana program arasında ortak değişkenler
volatile uint32_t zaman = BASLANGIC_SAAT * 3600UL + BASLANGIC_DAKIKA * 60UL + BASLANGIC_SANIYE; // gün içindeki saniye
volatile uint8_t  saniye_flag = 1;   // 1: ekranı güncelle

// Pin Tanımlamaları
#define RS 0x01 // PB0
#define EN 0x02 // PB1

// --- ZAMANLAYICI FONKSİYONLARI (Varsayılan 16 MHz Sistem Saatine Göre) ---
void SysTick_Init(void) {
    NVIC_ST_CTRL_R = 0;            // Kurulum sırasında SysTick'i kapat
    NVIC_ST_RELOAD_R = 0x00FFFFFF; // Maksimum yükleme değeri
    NVIC_ST_CURRENT_R = 0;         // Sayacı sıfırla
    NVIC_ST_CTRL_R = 0x00000005;   // Sistem saatini kullan ve başlat
}

// 1 milisaniye = 16.000 saat darbesi (16 MHz'de)
void Delay_ms(uint32_t ms) {
    uint32_t i;
    for(i = 0; i < ms; i++) {
        NVIC_ST_RELOAD_R = 16000 - 1;
        NVIC_ST_CURRENT_R = 0;
        while((NVIC_ST_CTRL_R & 0x00010000) == 0); // COUNT bayrağını bekle
    }
}

// 1 mikrosaniye = 16 saat darbesi
void Delay_us(uint32_t us) {
    NVIC_ST_RELOAD_R = (us * 16) - 1;
    NVIC_ST_CURRENT_R = 0;
    while((NVIC_ST_CTRL_R & 0x00010000) == 0);
}

// --- LCD SÜRÜCÜ FONKSİYONLARI (4-Bit Modu) ---
void LCD_Write4Bits(uint8_t veri, uint8_t kontrol) {
    veri &= 0xF0;    // Sadece üst 4 biti (PB4-PB7) al
    kontrol &= RS;    // Sadece RS bitini al

    GPIO_PORTB_DATA_R = (GPIO_PORTB_DATA_R & ~(RS | EN)) | kontrol; // RS ayarla (PB0)
    GPIO_PORTB_DATA_R = (GPIO_PORTB_DATA_R & ~0xF0) | veri;    // Veriyi PB4-PB7'ye yaz

    // E (PB1) pinine tetikleme darbesi (High -> Low) gönder
    GPIO_PORTB_DATA_R |= EN;
    Delay_us(10);
    GPIO_PORTB_DATA_R &= ~EN;
    Delay_us(40);
}

void LCD_Komut(uint8_t komut) {
    LCD_Write4Bits(komut & 0xF0, 0);        // Üst 4 bit (RS = 0 -> Komut)
    LCD_Write4Bits(komut << 4, 0);          // Alt 4 bit (RS = 0 -> Komut)
    if (komut < 4)
        Delay_ms(2);                        // Temizleme ve başa dönme komutları uzun sürer
    else
        Delay_us(40);
}

void LCD_Karakter(char veri) {
    LCD_Write4Bits(veri & 0xF0, RS);        // Üst 4 bit (RS = 1 -> Veri)
    LCD_Write4Bits(veri << 4, RS);          // Alt 4 bit (RS = 1 -> Veri)
    Delay_us(40);
}

void LCD_Metin(char *str) {
    while(*str) {
        LCD_Karakter(*str++);
    }
}

void LCD_Init(void) {
    SYSCTL_RCGCGPIO_R |= 0x03;              // Port A ve Port B saatlerini aktif et
    while((SYSCTL_RCGCGPIO_R & 0x03) == 0); // Portların hazır olmasını bekle

    // PB0 ve PB1'i dijital çıkış yap
    GPIO_PORTB_DIR_R |= RS | EN;
    GPIO_PORTB_DEN_R |= RS | EN;

    // PB4, PB5, PB6, PB7'yi dijital çıkış yap
    GPIO_PORTB_DIR_R |= 0xF0;
    GPIO_PORTB_DEN_R |= 0xF0;

    Delay_ms(50); // LCD'nin güç aldıktan sonra kendine gelmesini bekle

    // HD44780 4-Bit Başlatma Sekansı
    LCD_Write4Bits(0x30, 0);
    Delay_ms(5);
    LCD_Write4Bits(0x30, 0);
    Delay_us(150);
    LCD_Write4Bits(0x30, 0);
    LCD_Write4Bits(0x20, 0); // 4-bit moduna geçiş

    LCD_Komut(0x28); // 4-bit mod, 2 satır, 5x7 karakter matrisi
    LCD_Komut(0x0C); // Ekran açık, imleç (cursor) kapalı
    LCD_Komut(0x06); // Yazdıktan sonra imleci sağa kaydır
    LCD_Komut(0x01); // Ekranı temizle
    Delay_ms(2);
}

// Saat değerini "SS:DD:sn" formatında ekrana basan yardımcı fonksiyon
void Saat_Goster(uint8_t saat, uint8_t dakika, uint8_t saniye) {
    LCD_Komut(0xC4); // 2. satır, 5. sütuna git (Ortalamak için)

    // Saat (Onlar ve Birler basamağı)
    LCD_Karakter((saat / 10) + '0');
    LCD_Karakter((saat % 10) + '0');
    LCD_Karakter(':');

    // Dakika
    LCD_Karakter((dakika / 10) + '0');
    LCD_Karakter((dakika % 10) + '0');
    LCD_Karakter(':');

    // Saniye
    LCD_Karakter((saniye / 10) + '0');
    LCD_Karakter((saniye % 10) + '0');
}

// --- TIMER0A KESMESİ: her 1 saniyede bir çalışır ---
// Timer0A_Init içinde IntRegister ile kesmeye bağlanır.
void Timer0A_ISR(void) {
    TIMER0_ICR_R = 0x01;             // Kesme bayrağını sil
    zaman++;
    if(zaman >= 86400) zaman = 0;    // 24 saat dolunca başa dön
    saniye_flag = 1;                 // Ana döngüye haber ver
}

void Timer0A_Init(void) {
    SYSCTL_RCGCTIMER_R |= 0x01;               // Timer0 saatini aktif et
    while((SYSCTL_PRTIMER_R & 0x01) == 0);    // Hazır olmasını bekle

    TIMER0_CTL_R &= ~0x01;                    // Ayar için Timer0A'yı kapat
    TIMER0_CFG_R = 0x00;                      // 32 bit mod
    TIMER0_TAMR_R = 0x02;                     // Periyodik, aşağı sayan
    TIMER0_TAILR_R = 16000000 - 1;            // 16 MHz'de tam 1 saniye
    TIMER0_ICR_R = 0x01;                      // Eski bayrağı temizle
    TIMER0_IMR_R |= 0x01;                     // Süre dolunca kesme üret
    IntRegister(INT_TIMER0A, Timer0A_ISR);    // Kesme gelince Timer0A_ISR çalışsın
    NVIC_EN0_R = 1UL << 19;                   // NVIC'te Timer0A (IRQ19) kesmesini aç
    TIMER0_CTL_R |= 0x01;                     // Sayacı başlat
}

int main(void) {
    uint32_t z;

    SysTick_Init();     // Sadece LCD gecikmeleri için
    LCD_Init();

    LCD_Komut(0x82); // 1. satır, 3. sütuna git
    LCD_Metin("DIJITAL SAAT");

    Timer0A_Init();     // Saat bundan sonra kesme ile ilerler

    while(1) {
        if(saniye_flag) {
            saniye_flag = 0;
            z = zaman;  // Tek seferde oku, kesme arada değiştirse bile tutarlı kalır
            Saat_Goster(z / 3600, (z % 3600) / 60, z % 60);
        }
    }
}
