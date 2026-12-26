
#include "Audio.h"
#include <esp_task_wdt.h>

#ifdef CONFIG_IDF_TARGET_ESP32
    #define I2S_DOUT_PIN   25
    #define I2S_BCLK_PIN   27
    #define I2S_LRC_PIN    26
    #define SD_MMC_D0_PIN  2
    #define SD_MMC_CLK_PIN 14
    #define SD_MMC_CMD_PIN 15
#endif

#ifdef CONFIG_IDF_TARGET_ESP32S3
    #define I2S_DOUT_PIN   9
    #define I2S_BCLK_PIN   3
    #define I2S_LRC_PIN    1
    #define SD_MMC_D0_PIN  11
    #define SD_MMC_CLK_PIN 13
    #define SD_MMC_CMD_PIN 14
#endif

#ifdef CONFIG_IDF_TARGET_ESP32S31
    #define I2S_DOUT_PIN   56
    #define I2S_BCLK_PIN   53
    #define I2S_LRC_PIN    55
    #define SD_MMC_D0_PIN  47
    #define SD_MMC_CLK_PIN 48
    #define SD_MMC_CMD_PIN 49
#endif

#ifdef CONFIG_IDF_TARGET_ESP32P4
    #define I2S_DOUT_PIN   23
    #define I2S_BCLK_PIN   24
    #define I2S_LRC_PIN    25
    #define SD_MMC_D0_PIN  39
    #define SD_MMC_CLK_PIN 43
    #define SD_MMC_CMD_PIN 44
#endif

Audio       audio;
Audio_SDMMC SD_MMC;
Audio_WiFi  WiFi;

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

    if (!WiFi.begin(WIFI_SSID, WIFI_PASS)) printf("WiFi startup failed\n");
    while(!WiFi.isConnected()) vTaskDelay(10 / portTICK_PERIOD_MS);

    SD_MMC.setPins(SD_MMC_CLK_PIN, SD_MMC_CMD_PIN, SD_MMC_D0_PIN);
    if (SD_MMC.begin("/sdcard", true)) printf("SD_MMC is mounted, mountpoint: \"%s\"\n", SD_MMC.getMountPoint());

    Audio::audio_info_callback = my_audio_info;
    audio.setAudioTaskCore(1);
    audio.setPinout(I2S_BCLK_PIN, I2S_LRC_PIN, I2S_DOUT_PIN);
    audio.setVolume(21); // default 0...21
    // audio.connecttohost("http://play2.organlive.com:7000/320");
    audio.connecttohost("http://0n-70s.radionetz.de/0n-70s.mp3");
//    audio.connecttoFS(SD_MMC.getMountPoint(), "/sample.mp3", 0);
    //    audio.settings.FILE_LOOP_COUNTER = 1;
    audio.settings.BT_DEV_NANE = " Pebble V3"; // name of the BT loudspeaker
    audio.settings.BT_SOURCE = true;           // enable BT
}

void loop() {
    vTaskDelay(1 / portTICK_PERIOD_MS);
    audio.loop();
}
