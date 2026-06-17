#ifdef CONFIG_SNTP_ENABLED
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "app_settings.h"
#include "esp_netif_sntp.h"

static const char *TAG = "sntp";

void time_sync_notification_cb(struct timeval *tv) {
    ESP_LOGI(TAG, "Notification of a time synchronization event");
}

void app_sntp_startup() {
    ESP_LOGI(TAG, "Initializing SNTP");

    esp_sntp_config_t config = ESP_NETIF_SNTP_DEFAULT_CONFIG(settings.ntp_server);
    config.sync_cb = time_sync_notification_cb;
    config.start = true;
    esp_netif_sntp_init(&config);

    int retry = 0;
    const int retry_count = 3;
    while (esp_netif_sntp_sync_wait(pdMS_TO_TICKS(2000)) != ESP_OK && ++retry < retry_count) {
        ESP_LOGI(TAG, "Waiting for system time to be set... (%d/%d)", retry, retry_count);
    }

    setenv("TZ", settings.timezone, 1);
    tzset();
    ESP_LOGI(TAG, "Timezone set to %s", settings.timezone);

    time_t now;
    struct tm timeinfo = { 0 };
    time(&now);
    localtime_r(&now, &timeinfo);
    char strftime_buf[64];
    strftime(strftime_buf, sizeof(strftime_buf), "%c", &timeinfo);
    ESP_LOGI(TAG, "The current date/time is: %s", strftime_buf);
}

#endif
