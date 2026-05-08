#ifndef CAY_TIMER_H
#define CAY_TIMER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "pico/stdlib.h"
#include "hardware/pio.h"
#include "hardware/clocks.h"
#include "hardware/flash.h"
#include "hardware/sync.h"
#include "pico/time.h"
#include "ws2812.pio.h"

// ===========================================
// SISTEM YAP�LAND�RMAS�
// ===========================================
#define LED_PIN_1 10
#define LED_PIN_2 11
#define LED_PIN_3 12
#define LED_PIN_4 13
#define HER_PIN_LED_SAYISI 6
#define TOPLAM_LED_SAYISI 24
#define DUGME1_PIN 2
#define DUGME2_PIN 3

#define CAY_BAYATLAMA_SURESI 7200 // saniye (2 saat)
#define DUGME_BASILI_TUTMA_MS 1000
#define DUGME_DEBOUNCE_MS 50
#define GUNCELLEME_ARALIGI_MS 50
#define ANIMASYON_YAVAS_MS 1200
#define ANIMASYON_HAZIR_MS 900
#define ANIMASYON_BAYAT_MS 120

// ===========================================
// RENK YAP�S�
// ===========================================
typedef struct { 
    uint8_t kirmizi, yesil, mavi; 
} renk_t;

// Temel renkler
#define SIYAH (renk_t){0,0,0}
#define BEYAZ (renk_t){2,2,2}
#define KIRMIZI (renk_t){6,0,0}
#define YESIL (renk_t){0,6,0}
#define MAVI (renk_t){0,0,6}
#define SARI (renk_t){3,3,0}
#define TURUNCU (renk_t){4,2,0}
#define LACIVERT (renk_t){0,0,6}

// ===========================================
// MODELLER VE RENKLER
// ===========================================
typedef enum {
    MODEL_SARI_LACIVERT = 0,
    MODEL_SARI_KIRMIZI,
    MODEL_BEYAZ_KIRMIZI,
    MODEL_MAVI_KIRMIZI,
    MODEL_KIRMIZI_YESIL,
    MODEL_TURUNCU_MAVI,
    MODEL_SAYISI
} renk_modeli_t;

extern const renk_t MODEL_RENKLERI[MODEL_SAYISI][2];
extern const char* MODEL_ISIMLERI[MODEL_SAYISI];

// ===========================================
// SISTEM DURUMLARI
// ===========================================
typedef enum {
    DURUM_BOSTA = 0,
    DURUM_DEMLEME,
    DURUM_HAZIR,
    DURUM_BAYAT,
    DURUM_MODEL_SECIMI,
    DURUM_SURE_AYARI,
    DURUM_AYAR_BEKLEME,
    DURUM_DEMLEME_BEKLEME
} cay_durumu_t;

// ===========================================
// SISTEM DURUM YAP�S�
// ===========================================
typedef struct {
    cay_durumu_t durum;
    renk_modeli_t renk_modeli;
    uint32_t cay_baslama_zamani;
    uint16_t cay_dakikalari;
    
    // D��me durumlar�
    bool onceki_dugme1;
    bool onceki_dugme2;
    uint32_t dugme1_basma_zamani;
    uint32_t dugme2_basma_zamani;
    uint32_t ikili_basma_zamani;
    bool dugme1_uzun_basma_islendi;
    bool dugme2_uzun_basma_islendi;
    bool ikili_uzun_basma_islendi;
    uint32_t son_dugme_kontrolu;
    
    // Animasyon durumlar�
    uint32_t son_animasyon_guncelleme;
    uint32_t son_durum_degisimi;
    int animasyon_durumu;
    float animasyon_ilerlemesi;
    bool ayar_sayi_gosterimi;
    bool model_animasyon_duraklama;
} sistem_durumu_t;

// ===========================================
// WS2812 YAP�S�
// ===========================================
typedef struct {
    PIO pio;
    uint sm;
    uint offset;
    uint pin;
} ws2812_t;

// ===========================================
// SURE AYAR YAP�LAND�RMAS�
// ===========================================
extern const int SURE_AYAR_LEDLERI[];
extern const int SURE_AYAR_LED_SAYILARI[];
extern const int SURE_AYAR_DAKIKALARI[];
#define SURE_AYAR_ADIM_SAYISI 6

// ===========================================
// BATARYA SEVIYE LEDLER�
// ===========================================
extern const int BATARYA_SEVIYELERI[6][4];

// ===========================================
// GLOBAL DE���KENLER
// ===========================================
extern ws2812_t led_seritler[4];
extern sistem_durumu_t sistem_durumu;
extern renk_t led_bellegi[TOPLAM_LED_SAYISI];
extern int sure_ayar_indeksi;

// ===========================================
// FONKS�YON PROTOTIPLERI
// ===========================================

// LED y�netimi
void led_bellegini_guncelle(int led_indeks, renk_t renk);
void serit_bellekten_yenile(int serit_indeks);
void tum_seritleri_bellekten_yenile(void);
void tum_ledleri_ayarla(renk_t renk);
void tum_ledleri_temizle(void);
bool ws2812_serit_baslat(ws2812_t *serit, PIO pio, uint pin);

// Flash bellek y�netimi
void flash_veri_kaydet(uint16_t dakikalar, uint8_t model);
void flash_veri_yukle(void);
uint16_t flash_dakika_getir(void);
uint8_t flash_model_getir(void);

// Animasyonlar
void model_animasyonu_async(uint32_t suanki_zaman);
void cay_hazir_animasyonu_async(uint32_t suanki_zaman);
void cay_bayat_animasyonu_async(uint32_t suanki_zaman);
void cay_demleme_batarya_animasyonu(uint32_t suanki_zaman);

// D��me y�netimi
void dugmeleri_kontrol_et_async(uint32_t suanki_zaman);

// Sistem y�netimi
bool sistemi_baslat(void);
void durum_makinesini_guncelle(uint32_t suanki_zaman);

// S�re ayar fonksiyonlar�
void sure_ayar_ledlerini_goster(int indeks);

#endif // CAY_TIMER_H
