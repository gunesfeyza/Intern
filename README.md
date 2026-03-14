# ESP32 OTA Web Server

ESP32 üzerinde çalışan, **OTA (Over-The-Air)** güncelleme desteği ve **web arayüzü** sunan bir Arduino projesi. Cihaz ağa bağlandıktan sonra tarayıcı üzerinden sensör verilerini görüntüleyebilir, USB kablosu olmadan kablosuz firmware güncellemesi yapabilirsiniz.

---

## Özellikler

- 📡 **Wi-Fi Bağlantısı** — SSID ve şifre ile otomatik ağ bağlantısı
- 🔄 **OTA Güncelleme** — Arduino IDE veya araçlarla kablosuz firmware yükleme
- 🌐 **Web Sunucusu** — 80 portunda HTTP sunucusu, tarayıcıdan erişilebilir
- 📊 **Rastgele Sensör Verisi** — Sıcaklık, basınç ve rastgele sayı simülasyonu
- 🔃 **Otomatik Yenileme** — Sayfa her 5 saniyede bir otomatik güncellenir

---

## Gereksinimler

### Donanım
- ESP32 geliştirme kartı (herhangi bir model)

### Yazılım
- [Arduino IDE](https://www.arduino.cc/en/software) (1.8.x veya 2.x)
- ESP32 Arduino Core

### Kütüphaneler
Aşağıdaki kütüphaneler ESP32 Arduino Core ile birlikte gelir, ekstra kurulum gerekmez:

| Kütüphane | Açıklama |
|-----------|----------|
| `WiFi.h` | Wi-Fi bağlantı yönetimi |
| `ESPmDNS.h` | mDNS desteği |
| `WiFiUdp.h` | UDP haberleşmesi |
| `ArduinoOTA.h` | OTA güncelleme |
| `WebServer.h` | HTTP web sunucusu |

---

## Kurulum

### 1. ESP32 Core Yükleme

Arduino IDE'de **Dosya → Tercihler** yolunu izleyin ve aşağıdaki URL'yi *Ek kart URL'leri* alanına ekleyin:

```
https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
```

Ardından **Araçlar → Kart → Kart Yöneticisi** bölümünden `esp32` aratıp yükleyin.

### 2. Kodu Yapılandırma

`ssid` ve `password` değişkenlerini kendi ağ bilgilerinizle güncelleyin:

```cpp
const char *ssid     = "Wi-Fi_Aginizin_Adi";
const char *password = "Wi-Fi_Sifreniz";
```

### 3. İlk Yükleme

İlk yüklemeyi USB üzerinden yapın:

1. ESP32'yi bilgisayara bağlayın
2. **Araçlar → Kart** menüsünden kartınızı seçin
3. **Araçlar → Port** menüsünden doğru portu seçin
4. **Yükle** (Ctrl+U) butonuna tıklayın

---

## Kullanım

### Web Arayüzüne Erişim

1. Seri monitörü açın (115200 baud)
2. ESP32'nin IP adresini not alın:
   ```
   Hazır
   IP adresi: 192.168.1.xx
   Web arayüzüne erişmek için: http://192.168.1.xx
   ```
3. Tarayıcınızda bu adresi açın

Sayfa her 5 saniyede bir otomatik olarak yenilenir ve güncel (simüle edilmiş) sensör verilerini gösterir.

### OTA ile Güncelleme

Sonraki firmware güncellemelerini kablosuz yapabilirsiniz:

1. Arduino IDE'de **Araçlar → Port** menüsünü açın
2. *Ağ portları* altında ESP32'nin IP adresini seçin
3. Kodu düzenleyip **Yükle** butonuna tıklayın

> ⚠️ **Not:** OTA güncellemesi sırasında cihazın güç kaynağına bağlı ve Wi-Fi ağı içinde olduğundan emin olun.

---

## Proje Yapısı

```
esp32-ota-webserver/
├── esp32_ota_webserver.ino   # Ana kaynak kod
└── README.md                 # Bu dosya
```

---

## Sorun Giderme

| Sorun | Çözüm |
|-------|-------|
| Wi-Fi bağlanamıyor | SSID ve şifreyi kontrol edin; 5 GHz ağ kullanmayın (ESP32 sadece 2.4 GHz destekler) |
| IP adresi görünmüyor | Seri monitörün baud hızını 115200 olarak ayarlayın |
| Web sayfası açılmıyor | ESP32 ile aynı ağda olduğunuzdan emin olun |
| OTA portu görünmüyor | Güvenlik duvarınızın 3232 portunu bloke etmediğini kontrol edin |
| OTA yüklemesi başarısız | Cihazın güç kaynağını kontrol edin; düşük güçte OTA kesintiye uğrayabilir |

---

## Lisans

Bu proje MIT Lisansı ile lisanslanmıştır. Dilediğiniz gibi kullanabilir ve değiştirebilirsiniz.
