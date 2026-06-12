# Optimizasyon Sağlanmış Prismatik Ayarları

Mevcut Arduino Nano donanım mimarisinde veri taşmasını (Buffer Overflow) önlemek ve kararlılığı korumak için Prismatik yazılımı üzerinde yapılandırılması gereken kritik limitler aşağıdadır:

### 1. Ekran Yakalama (Mode: Screen Grabbing)
* **Grab Frequency:** 50 FPS (Arduino donanımının veri işleme üst sınırıdır. 60 FPS mikro takılmalara ve senkronizasyon kopmalarına yol açar).
* **Grab Interval:** 20 ms

### 2. Cihaz Güç ve Parlaklık Yönetimi (Device Settings)
* **Overall Brightness:** %100
* **Brightness Cap:** %80 (Güç kaynağı ve LED ömrünü korumak adına kritik donanımsal yazılım tavanı).
* **Gamma Correction:** 2.00
* **Enable Dithering:** [ ] İŞARETLENMEMELİ (Zayıf 8-bit işlemciye fazladan matematiksel yük bindirerek FPS düşüşüne sebep olur).

### 3. Cihaz Yapılandırma Sihirbazı Güç Limitleri (Device Configuration Wizard)
* **Single LED Current:** 60 mAmps
* **Power Supply Current Limit:** 7.00 Amps