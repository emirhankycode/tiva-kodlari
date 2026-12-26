# LED Yakma ve LCD Ekrana Yazdırma

## led: LED ve switch ile hız ayarı
Kırmızı LED (PF1) yanıp söner. Başlangıçta 500 ms yanar, 500 ms söner.

- **SW1 (PF4):** süreyi 100 ms artırır, LED yavaşlar (en fazla 2000 ms)
- **SW2 (PF0):** süreyi 100 ms azaltır, LED hızlanır (en az 100 ms)

![Kırmızı LED yanarken](led/led.jpg)

## lcd: LCD ekrana isim ve numara yazdırma
İsim ve okul numarası 3 saniye gösterilir, sonra "TIVA" yazısı ekranda sola doğru kayar.

| LCD | Tiva C |
|---|---|
| RS | PB0 |
| E | PB1 |
| D4 - D7 | PB4 - PB7 |

![LCD ekranda isim ve okul numarası](lcd/lcd.jpg)
