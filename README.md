# Çay Timer Projesi - Türkçe Kodlama

## Proje Yapısı

```
cay_timer/
├── cay_timer.h              # Ana header dosyası - tüm tanımlamalar
├── cay_timer_main.c         # Ana program ve main() fonksiyonu
├── flash_yonetimi.c         # Flash bellek okuma/yazma işlemleri
├── led_yonetimi.c           # LED kontrolü ve animasyonlar
├── dugme_yonetimi.c         # Düğme kontrolü ve işlevleri
├── yapilandirma.c           # Sabit değerler ve yapılandırma
├── CMakeLists.txt           # CMake yapılandırma dosyası
├── ws2812.pio               # WS2812 PIO programı (ayrı dosya)
└── README.md                # Bu dosya
```

## Dosya Açıklamaları

### cay_timer.h
- Tüm struct, enum, #define tanımlamaları
- Fonksiyon prototipleri
- Global değişken extern tanımlamaları
- Sistem konfigürasyonu

### cay_timer_main.c
- main() fonksiyonu
- Sistem başlatma
- Ana program döngüsü
- Durum makinesi yönetimi
- Global değişken tanımlamaları

### flash_yonetimi.c
- Flash bellek okuma/yazma
- Ayarları kalıcı olarak saklama
- Sistem başlangıcında ayar yükleme

### led_yonetimi.c
- LED kontrolü ve bellek yönetimi
- Tüm animasyon fonksiyonları
- WS2812 sürücü fonksiyonları

### dugme_yonetimi.c
- Düğme okuma ve debounce
- Kısa/uzun basma algılama
- Düğme kombinasyonu işleme

### yapilandirma.c
- Model renkleri ve isimleri
- Batarya seviye LED tanımlamaları
- Süre ayar konfigürasyonu

## Değişken İsimlendirme Sistemi

### Türkçe İsimlendirme Kuralları
- Değişkenler: `sistem_durumu`, `led_bellegi`, `dugme_basma_zamani`
- Fonksiyonlar: `tum_ledleri_temizle()`, `flash_veri_kaydet()`
- Enum değerleri: `DURUM_DEMLEME`, `MODEL_KIRMIZI_YESIL`
- Sabitler: `TOPLAM_LED_SAYISI`, `CAY_BAYATLAMA_SURESI`

### Dosya İçi Organizasyon
Her dosyada şu sıra takip edilir:
1. #include direktifleri
2. Sabit tanımlamaları
3. Statik (private) fonksiyon prototipleri
4. Statik değişkenler
5. Statik fonksiyon tanımlamaları
6. Public fonksiyon tanımlamaları

## Sistem Durumları

```
DURUM_BOSTA           → LEDler kapalı, bekleme durumu
DURUM_DEMLEME         → Batarya animasyonu, çay demleniyor
DURUM_HAZIR           → Radyal dalga animasyonu, çay hazır
DURUM_BAYAT           → Buzul animasyonu, çay bayatlamış
DURUM_MODEL_SECIMI    → Model renkleri gösterimi
DURUM_SURE_AYARI      → Süre ayar LEDleri
```

## Düğme İşlevleri

### Tek Düğme İşlevleri
- **DUGME1 (Ayar) Kısa**: Modelde sonraki renk, süre ayarında dakika artır
- **DUGME1 (Ayar) Uzun**: Süre ayar moduna gir/çık
- **DUGME2 (Başlat) Kısa**: Model animasyon duraklat, süre ayarında dakika azalt
- **DUGME2 (Başlat) Uzun**: Demleme başlat/durdur

### İki Düğme İşlevleri
- **İkisi Kısa**: Model seçim modundan çık
- **İkisi Uzun**: Model seçim moduna gir

## Renk Modelleri

```
MODEL_SARI_LACIVERT   → Sarı & Lacivert
MODEL_SARI_KIRMIZI    → Sarı & Kırmızı
MODEL_BEYAZ_KIRMIZI   → Beyaz & Kırmızı
MODEL_MAVI_KIRMIZI    → Mavi & Kırmızı
MODEL_KIRMIZI_YESIL   → Kırmızı & Yeşil (varsayılan)
MODEL_TURUNCU_MAVI    → Turuncu & Mavi
```

## Animasyonlar

### Demleme Animasyonu
- Batarya seviyesi gösterimi (6 seviye x 4 LED)
- İlerleme ile birlikte LED dolumu
- Son seviyede yanıp sönme efekti

### Hazır Animasyonu
- Radyal dalga efekti
- 4 seritte eş zamanlı dalgalar
- Model renklerinde parlaklık değişimi

### Bayat Animasyonu
- Buzul donma efekti
- Mavi tonlarda kristal parlamaları
- Yavaş yayılan donma dalgaları

### Model Seçim Animasyonu
- Alternatif renk deseni
- Duraklama özelliği
- Model değişiminde otomatik yeniden başlama

## Derleme Talimatları

```bash
mkdir build
cd build
cmake ..
make
```

Çıktı dosyası: `cay_timer.uf2`

## Pin Bağlantıları

```
LED_PIN_1    → GPIO 10 (1. WS2812 seriti - 6 LED)
LED_PIN_2    → GPIO 11 (2. WS2812 seriti - 6 LED)
LED_PIN_3    → GPIO 12 (3. WS2812 seriti - 6 LED)
LED_PIN_4    → GPIO 13 (4. WS2812 seriti - 6 LED)
DUGME1_PIN   → GPIO 2  (Ayar düğmesi, pull-up)
DUGME2_PIN   → GPIO 3  (Başlat düğmesi, pull-up)
```

## Zaman Ayarları

```
Süre seçenekleri: 10, 20, 30, 40, 50, 60 dakika
Bayatlama süresi: 2 saat (7200 saniye)
Düğme uzun basma: 2000ms
Debounce süresi: 50ms
```

## Flash Bellek Kullanımı

- Flash offset: Son 4KB alan
- Kaydedilen veriler: Süre ayarı, renk modeli
- Otomatik kaydetme: Her ayar değişikliğinde
- Sistem başlangıcında otomatik yükleme