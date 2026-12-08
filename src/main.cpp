
#include "Audio.h"
#include <esp_task_wdt.h>

#define I2S_DOUT_PIN   56
#define I2S_BCLK_PIN   53
#define I2S_LRC_PIN    55
#define SD_MMC_D0_PIN  47
#define SD_MMC_CLK_PIN 48
#define SD_MMC_CMD_PIN 49

Audio audio;
Audio_SDMMC SD_MMC;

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

    SD_MMC.setPins(SD_MMC_CLK_PIN, SD_MMC_CMD_PIN, SD_MMC_D0_PIN);
    if(SD_MMC.begin("/sdcard", true)) printf("SD_MMC is mounted, mountpoint: \"%s\"\n", SD_MMC.getMountPoint());

    Audio::audio_info_callback = my_audio_info;
    audio.setAudioTaskCore(1);
    audio.setPinout(I2S_BCLK_PIN, I2S_LRC_PIN, I2S_DOUT_PIN);
    audio.setVolume(21); // default 0...21
    audio.connecttoFS(SD_MMC.getMountPoint(), "/audiofiles/collide.ogg", 0);
    audio.settings.BT_DEV_NANE = " Pebble V3"; // name of the BT loudspeaker
    audio.settings.BT_SOURCE = true;           // enable BT
}

void loop() {
    vTaskDelay(1 / portTICK_PERIOD_MS);
    audio.loop();
}