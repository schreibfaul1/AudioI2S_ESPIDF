
#include "Audio.h"
#include "FreeRTOSConfig.h"
#include "driver/sdmmc_default_configs.h"
#include "driver/sdmmc_host.h"
#include "driver/sdmmc_types.h"
#include "esp_timer.h"
#include "esp_vfs_fat.h"
#include "freertos/FreeRTOS.h"
#include "sdmmc_cmd.h"
#include "stdio.h"
#include <esp_task_wdt.h>

#define I2S_DOUT_PIN 56
#define I2S_BCLK_PIN 53
#define I2S_LRC_PIN  55

Audio audio;

// callbacks
void my_audio_info(Audio::msg_t m) {
    printf("%s: %s\n", m.s, m.msg);
}


void setup();
void loop();

extern "C" void app_main() {
    esp_task_wdt_deinit();
    setup();
    while (true) { loop(); }
}

void setup() {
    printf("Hallo from setup\n");

    sdmmc_card_t* card = nullptr;

    esp_vfs_fat_sdmmc_mount_config_t mount_config = {.format_if_mount_failed = false, .max_files = 5, .allocation_unit_size = 16 * 1024};

    sdmmc_host_t        host = SDMMC_HOST_DEFAULT();
    sdmmc_slot_config_t slot_config = SDMMC_SLOT_CONFIG_DEFAULT();

    slot_config.width = 1; // 1-Bit-Mode
    const char* base_path = "/sdcard";

    esp_err_t err = esp_vfs_fat_sdmmc_mount(base_path, &host, &slot_config, &mount_config, &card);

    if (err == ESP_OK) printf("is mounted\n");
    Audio::audio_info_callback = my_audio_info;
    audio.setAudioTaskCore(1);
    audio.setPinout(I2S_BCLK_PIN, I2S_LRC_PIN, I2S_DOUT_PIN);
    audio.setVolume(21); // default 0...21
    audio.connecttoFS(base_path, "/audiofiles/collide.ogg", 0);
    audio.settings.BT_DEV_NANE = " Pebble V3";   // name of the BT loudspeaker
    audio.settings.BT_SOURCE = true;             // enable BT
    printf("after setup\n");
}

int  i = 0;
void loop() {
    i++;
    vTaskDelay(1 / portTICK_PERIOD_MS);
    if (i == 100000) {
        printf("Hallo from loop\n");
        i = 0;
    }
    audio.loop();
}