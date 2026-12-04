
#include "freertos/FreeRTOS.h"
#include "FreeRTOSConfig.h"
#include "esp_timer.h"
#include "stdio.h"

void app_main() {

    while(true){
        vTaskDelay(1000 / portTICK_PERIOD_MS);
        printf("Hallo\n");
    }
}