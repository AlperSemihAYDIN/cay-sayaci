#include "cay_timer.h"

// ===========================================
// LED BELLEĞİ VE YÖNETİMİ
// ===========================================
renk_t led_bellegi[TOPLAM_LED_SAYISI];

static inline void pixel_gonder(ws2812_t *serit, renk_t renk) {
    uint32_t pixel_grb = ((uint32_t)(renk.yesil) << 16) |
                         ((uint32_t)(renk.kirmizi) << 8) |
                         (uint32_t)(renk.mavi);
    pio_sm_put_blocking(serit->pio, serit->sm, pixel_grb << 8u);
}

void led_bellegini_guncelle(int led_indeks, renk_t renk) {
    if (led_indeks >= 0 && led_indeks < TOPLAM_LED_SAYISI) {
        led_bellegi[led_indeks] = renk;
    }
}

void serit_bellekten_yenile(int serit_indeks) {
    if (serit_indeks >= 0 && serit_indeks < 4) {
        for (int i = 0; i < HER_PIN_LED_SAYISI; i++) {
            int led_indeks = serit_indeks * HER_PIN_LED_SAYISI + i;
            pixel_gonder(&led_seritler[serit_indeks], led_bellegi[led_indeks]);
        }
        sleep_us(100);
    }
}

void tum_seritleri_bellekten_yenile(void) { 
    for (int s = 0; s < 4; s++) {
        serit_bellekten_yenile(s);
    }
}

void tum_ledleri_ayarla(renk_t renk) { 
    for (int i = 0; i < TOPLAM_LED_SAYISI; i++) {
        led_bellegi[i] = renk;
    }
    tum_seritleri_bellekten_yenile();
}

void tum_ledleri_temizle(void) { 
    tum_ledleri_ayarla(SIYAH); 
}

bool ws2812_serit_baslat(ws2812_t *serit, PIO pio, uint pin) {
    int sm = pio_claim_unused_sm(pio, false);
    if (sm < 0) return false;
    
    serit->pio = pio; 
    serit->sm = sm; 
    serit->pin = pin;
    serit->offset = pio_add_program(pio, &ws2812_program);
    ws2812_program_init(pio, sm, serit->offset, pin, 800000, false);
    return true;
}

// ===========================================
// MODEL ANİMASYONU
// ===========================================
void model_animasyonu_async(uint32_t suanki_zaman) {
    renk_t renk1 = MODEL_RENKLERI[sistem_durumu.renk_modeli][0];
    renk_t renk2 = MODEL_RENKLERI[sistem_durumu.renk_modeli][1];
    
    if (sistem_durumu.model_animasyon_duraklama) {
        for (int i = 0; i < TOPLAM_LED_SAYISI; i++) {
            led_bellegini_guncelle(i, (i % 2 == 0) ? renk1 : renk2);
        }
        tum_seritleri_bellekten_yenile();
        return;
    }
    
    if (suanki_zaman - sistem_durumu.son_animasyon_guncelleme > ANIMASYON_YAVAS_MS) {
        int desen = (sistem_durumu.animasyon_durumu % 2);
        for (int i = 0; i < TOPLAM_LED_SAYISI; i++) {
            renk_t led_rengi = (desen == 0) ? 
                ((i % 2 == 0) ? renk1 : renk2) : 
                ((i % 2 == 0) ? renk2 : renk1);
            led_bellegini_guncelle(i, led_rengi);
        }
        tum_seritleri_bellekten_yenile();
        sistem_durumu.animasyon_durumu++;
        sistem_durumu.son_animasyon_guncelleme = suanki_zaman;
    }
}

// ===========================================
// ÇAY HAZIR ANİMASYONU (Radyal Dalga)
// ===========================================
void cay_hazir_animasyonu_async(uint32_t suanki_zaman) {
    if (suanki_zaman - sistem_durumu.son_animasyon_guncelleme > 150) {
        renk_t renk1 = MODEL_RENKLERI[sistem_durumu.renk_modeli][0];
        renk_t renk2 = MODEL_RENKLERI[sistem_durumu.renk_modeli][1];
        renk_t arka_plan = renk2;
        
        // Tüm LEDleri arka plan ile doldur
        for (int i = 0; i < TOPLAM_LED_SAYISI; i++) {
            led_bellegini_guncelle(i, arka_plan);
        }
        
        // Radyal dalga hesaplama
        int dalga_yaricapi = (sistem_durumu.animasyon_durumu % 12);
        
        for (int serit = 0; serit < 4; serit++) {
            for (int led = 0; led < HER_PIN_LED_SAYISI; led++) {
                // Her seritteki LED'in merkeze olan mesafesi
                int mesafe = abs(led - 2); // Ortadaki LED'e mesafe (0-3 arası)
                
                // Dalga bu noktadan geçiyorsa parlat
                if (mesafe == dalga_yaricapi || 
                    mesafe == (dalga_yaricapi - 1) || 
                    mesafe == (dalga_yaricapi - 2)) {
                    
                    int led_indeks = serit * HER_PIN_LED_SAYISI + led;
                    renk_t dalga_rengi = renk1;
                    
                    // Dalga geçerken yoğunluk değişimi
                    if (mesafe == (dalga_yaricapi - 1)) {
                        dalga_rengi.kirmizi = dalga_rengi.kirmizi / 2;
                        dalga_rengi.yesil = dalga_rengi.yesil / 2;
                        dalga_rengi.mavi = dalga_rengi.mavi / 2;
                    }
                    
                    led_bellegini_guncelle(led_indeks, dalga_rengi);
                }
            }
        }
        
        tum_seritleri_bellekten_yenile();
        sistem_durumu.animasyon_durumu++;
        sistem_durumu.son_animasyon_guncelleme = suanki_zaman;
    }
}

// ===========================================
// ÇAY BAYAT ANİMASYONU (Buzul Efekti)
// ===========================================
void cay_bayat_animasyonu_async(uint32_t suanki_zaman) {
    if (suanki_zaman - sistem_durumu.son_animasyon_guncelleme > 200) {
        renk_t buz_renkleri[4] = {
            {0, 0, 8},    // Buzul mavisi
            {1, 1, 6},    // Açık buz
            {0, 0, 4},    // Orta mavi
            {0, 0, 2}     // Koyu mavi
        };
        
        // Yavaş yayılan donma efekti
        int donma_merkezi = (sistem_durumu.animasyon_durumu / 4) % TOPLAM_LED_SAYISI;
        
        for (int i = 0; i < TOPLAM_LED_SAYISI; i++) {
            // Donma merkezine olan mesafe
            int mesafe = abs(i - donma_merkezi);
            if (mesafe > TOPLAM_LED_SAYISI / 2) {
                mesafe = TOPLAM_LED_SAYISI - mesafe; // Dairesel mesafe
            }
            
            // Donma dalgası efekti
            int dalga_fazı = (sistem_durumu.animasyon_durumu + i * 2) % 16;
            int buz_seviyesi = 3; // Varsayılan koyu mavi
            
            if (mesafe <= 3) {
                // Merkeze yakın bölge - parlak buz
                if (dalga_fazı < 4) buz_seviyesi = 0; // En parlak
                else if (dalga_fazı < 8) buz_seviyesi = 1;
                else if (dalga_fazı < 12) buz_seviyesi = 2;
            } else if (mesafe <= 6) {
                // Orta bölge - orta tonlar
                if (dalga_fazı < 8) buz_seviyesi = 2;
                else buz_seviyesi = 3;
            }
            
            // Kristal efekti için rastgele parlamalar
            int tohum = sistem_durumu.animasyon_durumu + i;
            tohum = tohum * 1103515245 + 12345;
            if ((tohum % 100) < 5) { // %5 şans
                buz_seviyesi = 0; // Kristal parlaması
            }
            
            led_bellegini_guncelle(i, buz_renkleri[buz_seviyesi]);
        }
        
        tum_seritleri_bellekten_yenile();
        sistem_durumu.animasyon_durumu++;
        sistem_durumu.son_animasyon_guncelleme = suanki_zaman;
    }
}

// ===========================================
// DEMLEME BATARYA ANİMASYONU
// ===========================================
void cay_demleme_batarya_animasyonu(uint32_t suanki_zaman) {
    uint32_t gecen_ms = suanki_zaman - sistem_durumu.cay_baslama_zamani;
    uint32_t toplam_ms = sistem_durumu.cay_dakikalari * 60 * 1000;
    float ilerleme = (float)gecen_ms / toplam_ms;
    int suanki_seviye = (int)(ilerleme * 6);
    
    renk_t renk1 = MODEL_RENKLERI[sistem_durumu.renk_modeli][0];
    renk_t renk2 = MODEL_RENKLERI[sistem_durumu.renk_modeli][1];

    renk_t arka_plan_rengi = renk2;
    renk_t dolgu_rengi = renk1;

    if (sistem_durumu.renk_modeli == MODEL_KIRMIZI_YESIL) {
        arka_plan_rengi = renk1;
        dolgu_rengi = renk2;
    }

    for (int i = 0; i < TOPLAM_LED_SAYISI; i++) {
        led_bellegini_guncelle(i, arka_plan_rengi);
    }
    
    for (int seviye = 0; seviye < suanki_seviye && seviye < 6; seviye++) {
        for (int j = 0; j < 4; j++) {
            led_bellegini_guncelle(BATARYA_SEVIYELERI[seviye][j], dolgu_rengi);
        }
    }
    
    if (suanki_seviye < 6) {
        for (int j = 0; j < 4; j++) {
            renk_t yanip_sonen_renk = (sistem_durumu.animasyon_durumu % 2) ? 
                dolgu_rengi : arka_plan_rengi;
            led_bellegini_guncelle(BATARYA_SEVIYELERI[suanki_seviye][j], yanip_sonen_renk);
        }
    }
    
    tum_seritleri_bellekten_yenile();
}