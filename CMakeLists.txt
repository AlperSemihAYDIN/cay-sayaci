cmake_minimum_required(VERSION 3.13)

# Özel board ayarı
set(ENV{PICO_BOARD} smarteq_v1)
set(PICO_BOARD smarteq_v1)

# Pico SDK'yı import et
include(pico_sdk_import.cmake)

# Proje tanımla
project(cay_timer)

# Pico SDK'yı başlat
pico_sdk_init()

# Ana executable
add_executable(cay_timer
    cay_timer_main.c
    flash_yonetimi.c
    led_yonetimi.c
    dugme_yonetimi.c
    yapilandirma.c
)

# Kütüphaneleri bağla
target_link_libraries(cay_timer 
    pico_stdlib
    hardware_pio
    hardware_flash
    hardware_sync
    pico_time
)

# PIO header'ı oluştur
pico_generate_pio_header(cay_timer ${CMAKE_CURRENT_LIST_DIR}/ws2812.pio OUTPUT_DIR ${CMAKE_CURRENT_BINARY_DIR})

# USB/UART çıkışını etkinleştir (debug için)
pico_enable_stdio_usb(cay_timer 1)
pico_enable_stdio_uart(cay_timer 0)

# UF2 output dosyası oluştur
pico_add_extra_outputs(cay_timer)
# Header dosyası include yolu
target_include_directories(cay_timer PRIVATE ${CMAKE_CURRENT_LIST_DIR})

# Debug build ayarları
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(cay_timer PRIVATE DEBUG=1)
endif()
