#include "cay_timer.h"

// ===========================================
// DUGME İŞLEV PROTOTİPLERİ
// ===========================================
static void ayar_dugmesi_uzun_basma(void);
static void baslatma_dugmesi_uzun_basma(void);
static void ayar_dugmesi_kisa_basma(void);
static void baslatma_dugmesi_kisa_basma(void);
static void ikili_dugme_uzun_basma(void);
static void ikili_dugme_kisa_basma(void);

// ===========================================
// UZUN BASMA İŞLEVLERİ
// ===========================================
static void ayar_dugmesi_uzun_basma(void) {
    if (sistem_durumu.durum != DURUM_SURE_AYARI) {
        // Süre ayar moduna geç
        for (int i = 0; i < SURE_AYAR_ADIM_SAYISI; i++) {
            if (sistem_durumu.cay_dakikalari == SURE_AYAR_DAKIKALARI[i]) {
                sure_ayar_indeksi = i;
            }
        }
        sistem_durumu.durum = DURUM_SURE_AYARI;
        sure_ayar_ledlerini_goster(sure_ayar_indeksi);
        sistem_durumu.son_durum_degisimi = to_ms_since_boot(get_absolute_time());
    } else {
        // Süre ayar modundan çık ve kaydet
        flash_veri_kaydet(sistem_durumu.cay_dakikalari, sistem_durumu.renk_modeli);
        sistem_durumu.durum = DURUM_BOSTA;
        tum_ledleri_temizle();
        sistem_durumu.son_durum_degisimi = to_ms_since_boot(get_absolute_time());
    }
}

static void baslatma_dugmesi_uzun_basma(void) {
    if (sistem_durumu.durum != DURUM_DEMLEME) {
        // Demleme başlat
        sistem_durumu.durum = DURUM_DEMLEME;
        sistem_durumu.cay_baslama_zamani = to_ms_since_boot(get_absolute_time());
        sistem_durumu.son_durum_degisimi = sistem_durumu.cay_baslama_zamani;
        sistem_durumu.animasyon_durumu = 0;
    } else {
        // Demlemeyi durdur
        sistem_durumu.durum = DURUM_BOSTA;
        tum_ledleri_temizle();
        sistem_durumu.son_durum_degisimi = to_ms_since_boot(get_absolute_time());
    }
}

static void ikili_dugme_uzun_basma(void) {
    if (sistem_durumu.durum == DURUM_SURE_AYARI) {
        // Süre ayar modundan model seçimine geç
        flash_veri_kaydet(sistem_durumu.cay_dakikalari, sistem_durumu.renk_modeli);
        sistem_durumu.durum = DURUM_MODEL_SECIMI;
        sistem_durumu.animasyon_durumu = 0;
        sistem_durumu.model_animasyon_duraklama = false;
        sistem_durumu.son_durum_degisimi = to_ms_since_boot(get_absolute_time());
    } else {
        // Model seçim moduna geç
        sistem_durumu.durum = DURUM_MODEL_SECIMI;
        sistem_durumu.animasyon_durumu = 0;
        sistem_durumu.model_animasyon_duraklama = false;
        sistem_durumu.son_durum_degisimi = to_ms_since_boot(get_absolute_time());
    }
}

// ===========================================
// KıSA BASMA İŞLEVLERİ
// ===========================================
static void ayar_dugmesi_kisa_basma(void) {
    if (sistem_durumu.durum == DURUM_SURE_AYARI) {
        // Süreyi artır
        sure_ayar_indeksi = (sure_ayar_indeksi + 1) % SURE_AYAR_ADIM_SAYISI;
        sistem_durumu.cay_dakikalari = SURE_AYAR_DAKIKALARI[sure_ayar_indeksi];
        sure_ayar_ledlerini_goster(sure_ayar_indeksi);
        flash_veri_kaydet(sistem_durumu.cay_dakikalari, sistem_durumu.renk_modeli);
    }
    else if (sistem_durumu.durum == DURUM_MODEL_SECIMI) {
        // Modeli değiştir
        sistem_durumu.renk_modeli = (sistem_durumu.renk_modeli + 1) % MODEL_SAYISI;
        sistem_durumu.animasyon_durumu = 0;
        sistem_durumu.son_animasyon_guncelleme = 0;
        flash_veri_kaydet(sistem_durumu.cay_dakikalari, sistem_durumu.renk_modeli);
    }
}

static void baslatma_dugmesi_kisa_basma(void) {
    if (sistem_durumu.durum == DURUM_SURE_AYARI) {
        // Süreyi azalt
        sure_ayar_indeksi = (sure_ayar_indeksi + SURE_AYAR_ADIM_SAYISI - 1) % SURE_AYAR_ADIM_SAYISI;
        sistem_durumu.cay_dakikalari = SURE_AYAR_DAKIKALARI[sure_ayar_indeksi];
        sure_ayar_ledlerini_goster(sure_ayar_indeksi);
        flash_veri_kaydet(sistem_durumu.cay_dakikalari, sistem_durumu.renk_modeli);
    }
    else if (sistem_durumu.durum == DURUM_MODEL_SECIMI) {
        // Model animasyonunu duraklat/devam ettir
        sistem_durumu.model_animasyon_duraklama = !sistem_durumu.model_animasyon_duraklama;
        sistem_durumu.son_animasyon_guncelleme = 0;
    }
}

static void ikili_dugme_kisa_basma(void) {
    if (sistem_durumu.durum == DURUM_MODEL_SECIMI) {
        // Model seçim modundan çık ve kaydet
        flash_veri_kaydet(sistem_durumu.cay_dakikalari, sistem_durumu.renk_modeli);
        sistem_durumu.durum = DURUM_BOSTA;
        tum_ledleri_temizle();
        sistem_durumu.son_durum_degisimi = to_ms_since_boot(get_absolute_time());
    }
}

// ===========================================
// ANA DUGME KONTROL FONKSİYONU
// ===========================================
void dugmeleri_kontrol_et_async(uint32_t suanki_zaman) {
    bool dugme1 = !gpio_get(DUGME1_PIN);
    bool dugme2 = !gpio_get(DUGME2_PIN);

    // Debounce kontrolü
    if (suanki_zaman - sistem_durumu.son_dugme_kontrolu < DUGME_DEBOUNCE_MS) {
        return;
    }

    // Uzun basışlar için zamanları başlat
    if (dugme1 && !sistem_durumu.onceki_dugme1) {
        sistem_durumu.dugme1_basma_zamani = suanki_zaman;
        sistem_durumu.dugme1_uzun_basma_islendi = false;
    }
    if (dugme2 && !sistem_durumu.onceki_dugme2) {
        sistem_durumu.dugme2_basma_zamani = suanki_zaman;
        sistem_durumu.dugme2_uzun_basma_islendi = false;
    }
    if (dugme1 && dugme2 && !(sistem_durumu.onceki_dugme1 && sistem_durumu.onceki_dugme2)) {
        sistem_durumu.ikili_basma_zamani = suanki_zaman;
        sistem_durumu.ikili_uzun_basma_islendi = false;
    }

    // Uzun basışları tespit et ve işle
    if (dugme1 && !dugme2 && 
        (suanki_zaman - sistem_durumu.dugme1_basma_zamani >= DUGME_BASILI_TUTMA_MS) && 
        !sistem_durumu.dugme1_uzun_basma_islendi) {
        ayar_dugmesi_uzun_basma();
        sistem_durumu.dugme1_uzun_basma_islendi = true;
    }
    
    if (dugme2 && !dugme1 && 
        (suanki_zaman - sistem_durumu.dugme2_basma_zamani >= DUGME_BASILI_TUTMA_MS) && 
        !sistem_durumu.dugme2_uzun_basma_islendi) {
        baslatma_dugmesi_uzun_basma();
        sistem_durumu.dugme2_uzun_basma_islendi = true;
    }
    
    if (dugme1 && dugme2 && 
        (suanki_zaman - sistem_durumu.ikili_basma_zamani >= DUGME_BASILI_TUTMA_MS) && 
        !sistem_durumu.ikili_uzun_basma_islendi) {
        ikili_dugme_uzun_basma();
        sistem_durumu.ikili_uzun_basma_islendi = true;
    }

    // Kısa basışları tespit et (düğme bırakıldığında)
    if (!dugme1 && sistem_durumu.onceki_dugme1 && !sistem_durumu.dugme1_uzun_basma_islendi) {
        ayar_dugmesi_kisa_basma();
    }
    
    if (!dugme2 && sistem_durumu.onceki_dugme2 && !sistem_durumu.dugme2_uzun_basma_islendi) {
        baslatma_dugmesi_kisa_basma();
    }
    
    if (!dugme1 && !dugme2 && 
        (sistem_durumu.onceki_dugme1 || sistem_durumu.onceki_dugme2) && 
        !sistem_durumu.ikili_uzun_basma_islendi && 
        sistem_durumu.ikili_basma_zamani > 0) {
        ikili_dugme_kisa_basma();
    }

    // Durum güncelleme
    sistem_durumu.onceki_dugme1 = dugme1;
    sistem_durumu.onceki_dugme2 = dugme2;
    sistem_durumu.son_dugme_kontrolu = suanki_zaman;
}