# UART ile Yazı ve Saat Gönderme

SharpDevelop'ta yazılan programdan gönderilen yazı ve saat, Tiva C tarafından alınıp LCD'ye yazılır.

- `tiva`: Tiva C kodu
- `pc`: SharpDevelop (C#) programı

UART0, 9600 baud, 8N1 (USB üzerinden sanal COM port).

| Gönderilen | Anlamı |
|---|---|
| `#12:23:56` | Saati ayarlar, saat 1. satırda ilerler |
| `*metin` ve satır sonu | Metni 2. satıra yazar (en fazla 16 karakter) |

| LCD | Tiva C |
|---|---|
| RS | PB0 |
| E | PB1 |
| D4 - D7 | PB4 - PB7 |

Programdaki sıcaklık kutusu bir sonraki ödevde (ADC) kullanılır.
