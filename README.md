# Robust Arduino Ambilight Controller (Anti-Flicker)

Bu proje, Arduino Nano/Uno (ATmega328P) tabanlı Ambilight (Prismatik/Adalight) kurulumlarında sıkça karşılaşılan **anlık şimşek çakması / titreme (flicker)** sorununu çözen, savunmacı kodlama (defensive programming) prensipleriyle optimize edilmiş bir donanım-yazılım çözümüdür.

## 🚀 Çözülen Temel Sorun (Darboğaz Analizi)
Standart Adalight kodları, `FastLED.show()` esnasında donanımsal kesmeleri (interrupts) kapattığı için yüksek kare hızlarında (60 FPS gibi) seri port tampon belleği (64-byte RX buffer) taşar. Veri kaydığında Arduino yanlış renk paketlerini okur ve LED'lerde anlık beyaz/rastgele patlamalar oluşur. 

Bu projedeki kod yapısı, hatalı veya eksik gelen paketleri ayıklayarak **ekrana basmadan çöpe atar**. Titreme (flicker) yerine, insan gözünün fark edemeyeceği mikro kare atlamalarını (stutter) tercih ederek kusursuz bir görsel stabilite sağlar.

## 🛠 Donanım Mimarisi ve Bileşenler
* **Mikrodenetleyici:** Arduino Nano (V3.0 - ATmega328P)
* **LED Şerit:** 104 Adet WS2812B Adreslenebilir RGB LED (~16.5 Watts / Metre)
* **Güç Kaynağı:** 5V 50W (10A) Güç Adaptörü (Güvenli akım marjı: %70)
* **Koruma Elemanları:** * Veri hattında (Data Line) sinyal yansımalarını önlemek için **330 Ohm Direnç**.
  * Güç girişinde ani voltaj düşüşlerini engellemek için **1000µF Kapasitör**.
  * **Ortak Şase (Common Ground):** Arduino GND'si ile harici güç kaynağının negatif (-) kutbu birleştirilmiştir.

## 💻 Kurulum ve Canlıya Alma

### 1. Donanım Bağlantısı
1. Arduino'nun `D3` pininden çıkan veri kablosuna 330 Ohm direnç bağlayıp LED şeridinin `DIN` pinine girin.
2. 5V 50W güç kaynağının `+` ve `-` kutuplarını LED şeridine bağlayın.
3. **Kritik:** Güç kaynağının `-` (GND) kutbundan bir hat çekip Arduino'nun `GND` pinine bağlayın (Ortak Şase).

### 2. Yazılım Dağıtımı
1. `src/ambilight_controller.ino` dosyasını Arduino IDE ile açın.
2. Kart tipini `Arduino Nano` ve işlemciyi `ATmega328P` (Gerekirse Old Bootloader) seçin.
3. Kodu yükleyin.
4. Bilgisayarınızda **Prismatik** yazılımını açıp `config/prismatik_settings.md` dosyasındaki limitleri birebir uygulayın.

## 📈 Performans Özeti
* **Baud Rate:** 500.000 bps (Genişletilmiş veri yolu)
* **Kararlı Çalışma Hızı:** 50 FPS
* **Güç Limiti:** En yoğun sahnelerde maksimum 35 Watt (7 Amper) tüketim.

## 📄 Lisans
Bu proje [MIT](LICENSE) lisansı altında açık kaynak olarak sunulmuştur.