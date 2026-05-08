#include "cay_timer.h"

// ===========================================
// GLOBAL DEĞİŞKENLER
// ===========================================
ws2812_t led_seritler[4];
int sure_ayar_indeksi = 0;

sistem_durumu_t sistem_durumu = {
    .durum = DURUM_BOSTA,
    .renk_modeli = MODEL_KIRMIZI_YESIL,
    .cay_baslama_zamani = 0,
    .cay_dakikalari = 10,
    .onceki_dugme1 = true,
    .onceki_dugme2 = true,
    .dugme1_basma_zamani = 0,
    .dugme2_basma_zamani = 0,
    .ikili_basma_zamani = 0,
    .dugme1_uzun_basma_islendi = false,
    .dugme2_uzun_basma_islendi = false,
    .ikili_uzun_basma_islendi = false,
    .son_dugme_kontrolu = 0,
    .son_animasyon_guncelleme = 0,
    .son_durum_degisimi = 0,
    .animasyon_durumu = 0,
    .animasyon_ilerlemesi = 0.0f,
    .ayar_sayi_gosterimi = false,
    .model_animasyon_duraklama = false
};

// ===========================================
// SİSTEM BAŞLATMA
// ===========================================
bool sistemi_baslat(void) {
    stdio_init_all();
    
    // LED belleğini temizle
    for (int i = 0; i < TOPLAM_LED_SAYISI; i++) {
        led_bellegi[i] = SIYAH;
    }
    
    // WS2812 seritlerini başlat
    uint pinler[4] = {LED_PIN_1, LED_PIN_2, LED_PIN_3, LED_PIN_4};
    for (int i = 0; i < 4; i++) {
        if (!ws2812_serit_baslat(&led_seritler[i], pio0, pinler[i])) {
            return false;
        }
    }
    
    // Düğmeleri başlat
    gpio_init(DUGME1_PIN); 
    gpio_set_dir(DUGME1_PIN, GPIO_IN); 
    gpio_pull_up(DUGME1_PIN);
    
    gpio_init(DUGME2_PIN); 
    gpio_set_dir(DUGME2_PIN, GPIO_IN); 
    gpio_pull_up(DUGME2_PIN);

    // Flash'tan ayarları yükle
    flash_veri_yukle();
    sistem_durumu.cay_dakikalari = flash_dakika_getir();
    sistem_durumu.renk_modeli = (renk_modeli_t)flash_model_getir();

    // Test için süreyi 1 dakika yap (geliştirme aşamasında)
    // sistem_durumu.cay_dakikalari = 1;

    // Başlatma LED testi - yeşil yanıp sönsün
    tum_ledleri_ayarla(YESIL); 
    sleep_ms(1000); 
    tum_ledleri_temizle();
    
    return true;
}

// ===========================================
// DURUM MAKİNESİ
// ===========================================
void durum_makinesini_guncelle(uint32_t suanki_zaman) {
    switch (sistem_durumu.durum) {
        case DURUM_BOSTA:
            tum_ledleri_temizle();
            break;
            
        case DURUM_DEMLEME: {
            uint32_t gecen_ms = suanki_zaman - sistem_durumu.cay_baslama_zamani;
            uint32_t toplam_ms = sistem_durumu.cay_dakikalari * 60 * 1000;
            
            if (gecen_ms < toplam_ms) {
                cay_demleme_batarya_animasyonu(suanki_zaman);
            } else {
                sistem_durumu.durum = DURUM_HAZIR;
                sistem_durumu.son_durum_degisimi = suanki_zaman;
                sistem_durumu.animasyon_durumu = 0;
            }
            break;
        }
        
        case DURUM_HAZIR: {
            uint32_t gecen_ms = suanki_zaman - sistem_durumu.cay_baslama_zamani;
            uint32_t toplam_bayat_ms = (sistem_durumu.cay_dakikalari * 60 + CAY_BAYATLAMA_SURESI) * 1000;
            
            if (gecen_ms < toplam_bayat_ms) {
                cay_hazir_animasyonu_async(suanki_zaman);
            } else {
                sistem_durumu.durum = DURUM_BAYAT;
                sistem_durumu.son_durum_degisimi = suanki_zaman;
                sistem_durumu.animasyon_durumu = 0;
            }
            break;
        }
        
        case DURUM_BAYAT:
            cay_bayat_animasyonu_async(suanki_zaman);
            break;
            
        case DURUM_MODEL_SECIMI:
            model_animasyonu_async(suanki_zaman);
            break;
            
        case DURUM_SURE_AYARI:
            // Süre ayar LEDleri zaten gösteriliyor, ek bir şey yapmaya gerek yok
            break;
            
        default:
            tum_ledleri_temizle();
            break;
    }
}

// ===========================================
// ANA PROGRAM DÖNGÜSÜ
// ===========================================
int main(void) {
    // Sistem başlatma
    if (!sistemi_baslat()) {
        // Başlatma hatası - kırmızı yanıp söndür
        while (1) { 
            tum_ledleri_ayarla(KIRMIZI); 
            sleep_ms(200); 
            tum_ledleri_temizle(); 
            sleep_ms(200);
        }
    }
    
    uint32_t son_guncelleme = 0;
    sistem_durumu.son_durum_degisimi = to_ms_since_boot(get_absolute_time());
    
    // Ana program döngüsü
    while (1) {
        uint32_t suanki_zaman = to_ms_since_boot(get_absolute_time());
        
        // Düğmeleri kontrol et
        dugmeleri_kontrol_et_async(suanki_zaman);
        
        // Durum makinesini güncelle
        if (suanki_zaman - son_guncelleme >= GUNCELLEME_ARALIGI_MS) {
            durum_makinesini_guncelle(suanki_zaman);
            son_guncelleme = suanki_zaman;
        }
        
        // CPU'ya biraz nefes verme fırsatı
        sleep_ms(1);
    }
    
    return 0;
}