# ADC ile Sıcaklık Okuma

LM35 sensörü ADC ile okunur. Sıcaklık her saniye LCD'ye yazılır ve UART ile SharpDevelop programına gönderilir. Bilgisayardan yazı ve saat gönderme özelliği de çalışır.

- `tiva`: Tiva C kodu (SysTick ve UART kesmeleri kullanılır)
- `pc`: SharpDevelop (C#) programı

Sıcaklık 16 ölçümün ortalamasıdır, `T25.3` biçiminde gönderilir. UART0, 9600 baud, 8N1.

| Bağlantı | Tiva C |
|---|---|
| LM35 çıkışı | PE3 (AIN0) |
| LCD RS | PB0 |
| LCD E | PB1 |
| LCD D4 - D7 | PB4 - PB7 |

## Devrenin çalışan hali
![LCD ekranda saat ve sıcaklık](adc.jpg)
