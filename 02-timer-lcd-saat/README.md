# Timer Kesmesi ile Dijital Saat

Timer0A her 1 saniyede bir kesme üretir. Kesme rutini saati ilerletir, ana döngü yeni saati LCD'ye yazar.

- Sistem saati 16 MHz, Timer0A 32 bit periyodik modda
- Başlangıç saati `main.c` içindeki `BASLANGIC_SAAT`, `BASLANGIC_DAKIKA` ve `BASLANGIC_SANIYE` ile ayarlanır
- Kesme rutini `Timer0A_ISR`, `main.c` içinde `IntRegister` ile kesmeye bağlanır

| LCD | Tiva C |
|---|---|
| RS | PB0 |
| E | PB1 |
| D4 - D7 | PB4 - PB7 |

## Devrenin çalışan hali
![LCD ekranda dijital saat](saat.jpg)
