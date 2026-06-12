#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_log.h"

#include "types.h"

#include "tinyusb.h"
#include "tusb.h"

static const char *TAG = __FILE__;

void tud_cdc_line_state_cb(uint8_t itf, bool dtr, bool rts) {
    u8 target = (itf == 0) ? 1 : 0;
    cdc_notify_uart_state_t state = {0};
    state.dcd = dtr;
    state.dsr = rts;
    tud_cdc_n_notify_uart_state(target, &state);
}

void usb_cdc_route(u8 src, u8 desc) {
    u8 buffer[512];
    if (tud_cdc_n_available(src)) {
        u32 count = tud_cdc_n_read(src, buffer, sizeof(buffer));
        tud_cdc_n_write(desc, buffer, count);
        tud_cdc_n_write_flush(desc);
    }
}

void app_main(void) {
    ESP_LOGI(TAG, "CDC Loopback starting...");

    const tinyusb_config_t tusb_cfg = {
        .task = {
            .size = 4096,
            .priority = 5,
        },
    };

    ESP_ERROR_CHECK(tinyusb_driver_install(&tusb_cfg));
    ESP_LOGI(TAG, "CDC Loopback started.");

    for(;;) {
        usb_cdc_route(0, 1);
        usb_cdc_route(1, 0);
        vTaskDelay(1 / portTICK_PERIOD_MS);
    }

    fflush(stdout);
    esp_restart();
}
