#include "cay_timer.h"

// ===========================================
// FLASH BELLEK YAPıLANDıRMASı
// ===========================================
#define FLASH_HEDEF_OFFSET (2048 * 1024 - 4096) 
#define FLASH_KAYIT_BOYUTU 4096

// Kaydedilecek veri yapısı
typedef struct {
    uint16_t dakikalar;
    uint8_t model;
    uint8_t rezerve;
} flash_verisi_t;

// RAM'de çalışma kopyası
static flash_verisi_t suanki_veri = {
    .dakikalar = 10,
    .model = MODEL_KIRMIZI_YESIL
};

// ===========================================
// FLASH İŞLEMLERİ
// ===========================================
void flash_veri_kaydet(uint16_t dakikalar, uint8_t model) {
    suanki_veri.dakikalar = dakikalar;
    suanki_veri.model = model;

    uint32_t kesme_durumu = save_and_disable_interrupts();

    flash_range_erase(FLASH_HEDEF_OFFSET, FLASH_KAYIT_BOYUTU);
    flash_range_program(FLASH_HEDEF_OFFSET, (const uint8_t*)&suanki_veri, sizeof(suanki_veri));

    restore_interrupts(kesme_durumu);
}

void flash_veri_yukle(void) {
    const flash_verisi_t *flash_pointer = (const flash_verisi_t *)(XIP_BASE + FLASH_HEDEF_OFFSET);

    if (flash_pointer->dakikalar == 0xFFFF) {
        // Flash boş, varsayılan değerleri kullan
        suanki_veri.dakikalar = 10;
        suanki_veri.model = MODEL_KIRMIZI_YESIL;
    } else {
        memcpy(&suanki_veri, flash_pointer, sizeof(flash_verisi_t));
    }
}

uint16_t flash_dakika_getir(void) { 
    return suanki_veri.dakikalar; 
}

uint8_t flash_model_getir(void) { 
    return suanki_veri.model; 
}