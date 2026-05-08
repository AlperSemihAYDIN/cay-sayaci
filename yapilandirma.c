#include "cay_timer.h"

// ===========================================
// MODEL RENKLERİ VE İSİMLERİ
// ===========================================
const renk_t MODEL_RENKLERI[MODEL_SAYISI][2] = {
    {{3,3,0}, {0,0,6}},   // Sarı Lacivert
    {{3,3,0}, {6,0,0}},   // Sarı Kırmızı
    {{2,2,2}, {6,0,0}},   // Beyaz Kırmızı
    {{0,0,6}, {6,0,0}},   // Mavi Kırmızı
    {{6,0,0}, {0,6,0}},   // Kırmızı Yeşil (varsayılan)
    {{4,2,0}, {0,0,6}},   // Turuncu Mavi
};

const char* MODEL_ISIMLERI[MODEL_SAYISI] = {
    "SARI-LACIVERT", 
    "SARI-KIRMIZI", 
    "BEYAZ-KIRMIZI", 
    "MAVI-KIRMIZI", 
    "KIRMIZI-YESIL", 
    "TURUNCU-MAVI"
};

// ===========================================
// BATARYA SEVİYE LEDLERİ (6 seviye x 4 LED)
// ===========================================
const int BATARYA_SEVIYELERI[6][4] = {
    {0, 6, 12, 18},   // 1. seviye LEDleri
    {1, 7, 13, 19},   // 2. seviye LEDleri
    {2, 8, 14, 20},   // 3. seviye LEDleri
    {3, 9, 15, 21},   // 4. seviye LEDleri
    {4, 10, 16, 22},  // 5. seviye LEDleri
    {5, 11, 17, 23}   // 6. seviye LEDleri
};

// ===========================================
// SURE AYAR YAPıLANDıRMASı
// ===========================================
const int SURE_AYAR_LEDLERI[] = {
    0,6,12,18,      // 10 dk (4 led)
    1,7,13,19,      // 20 dk (8 led)
    2,8,14,20,      // 30 dk (12 led)
    3,9,15,21,      // 40 dk (16 led)
    4,10,16,22,     // 50 dk (20 led)
    5,11,17,23      // 60 dk (24 led)
};

const int SURE_AYAR_LED_SAYILARI[] = {4, 8, 12, 16, 20, 24};

const int SURE_AYAR_DAKIKALARI[] = {10, 20, 30, 40, 50, 60};

// ===========================================
// SURE AYAR FONKSİYONU
// ===========================================
void sure_ayar_ledlerini_goster(int indeks) {
    tum_ledleri_temizle();
    renk_t renk1 = MODEL_RENKLERI[sistem_durumu.renk_modeli][0];
    renk_t renk2 = MODEL_RENKLERI[sistem_durumu.renk_modeli][1];
    
    for (int i = 0; i < SURE_AYAR_LED_SAYILARI[indeks]; i++) {
        int led = SURE_AYAR_LEDLERI[i];
        renk_t kullanilacak_renk = (i / 4) % 2 ? renk2 : renk1;
        led_bellegini_guncelle(led, kullanilacak_renk);
    }
    tum_seritleri_bellekten_yenile();
}