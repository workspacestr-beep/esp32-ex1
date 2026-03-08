#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/rmt.h"
#include "esp_log.h"
#include "led_strip.h"

// 定義 GPIO 腳位
#define BUTTON_GPIO             GPIO_NUM_10 // Power_Switch
#define BATTERY_LED_GPIO        GPIO_NUM_7  // Battery_LED
#define ALARM_LED_GPIO          GPIO_NUM_3  // Alarm_LED

// LED 燈條相關定義
#define LED_STRIP_RMT_CHANNEL   RMT_CHANNEL_0
#define LED_STRIP_PIXEL_NUM     1 // 每個燈條只有一個 LED

// 按鈕長按時間 (毫秒)
#define LONG_PRESS_TIME_MS      2000
// 按鈕去抖動時間 (毫秒)
#define DEBOUNCE_TIME_MS        50

static const char *TAG = "APP_MAIN";

// LED 燈條實例
led_strip_t *battery_led_strip;
led_strip_t *alarm_led_strip;

// LED 狀態
bool leds_on = false;

// 設置 LED 顏色
void set_led_color(led_strip_t *led_strip, uint32_t red, uint32_t green, uint32_t blue) {
    led_strip->set_pixel(led_strip, 0, red, green, blue);
    led_strip->refresh(led_strip, 100);
}

void button_led_task(void *arg) {
    uint64_t button_press_start_time = 0;
    bool button_pressed_prev = false;
    bool button_state_changed = false;

    while (1) {
        bool button_current_state = (gpio_get_level(BUTTON_GPIO) == 0); // 按鈕按下為低電平

        if (button_current_state != button_pressed_prev) {
            // 按鈕狀態改變，開始去抖動計時
            vTaskDelay(pdMS_TO_TICKS(DEBOUNCE_TIME_MS));
            button_current_state = (gpio_get_level(BUTTON_GPIO) == 0); // 再次讀取確認狀態
            if (button_current_state != button_pressed_prev) {
                button_state_changed = true;
            }
        }

        if (button_state_changed) {
            if (button_current_state) { // 按鈕被按下
                button_press_start_time = esp_timer_get_time() / 1000; // 記錄按下時間 (毫秒)
                ESP_LOGI(TAG, "Button pressed.");
            } else { // 按鈕被釋放
                uint64_t press_duration = (esp_timer_get_time() / 1000) - button_press_start_time;
                ESP_LOGI(TAG, "Button released. Press duration: %llu ms", press_duration);

                if (press_duration >= LONG_PRESS_TIME_MS) {
                    ESP_LOGI(TAG, "Long press detected (>= %d ms)", LONG_PRESS_TIME_MS);
                    leds_on = !leds_on; // 切換 LED 狀態

                    if (leds_on) {
                        ESP_LOGI(TAG, "LEDs ON (Green)");
                        set_led_color(battery_led_strip, 0, 255, 0); // 綠色
                        set_led_color(alarm_led_strip, 0, 255, 0); // 綠色
                    } else {
                        ESP_LOGI(TAG, "LEDs OFF");
                        set_led_color(battery_led_strip, 0, 0, 0); // 關閉
                        set_led_color(alarm_led_strip, 0, 0, 0); // 關閉
                    }
                }
            }
            button_state_changed = false;
        }
        button_pressed_prev = button_current_state;
        vTaskDelay(pdMS_TO_TICKS(10)); // 短暫延遲，避免過度佔用 CPU
    }
}

void app_main(void)
{
    ESP_LOGI(TAG, "Hello, ESP-IDF");

    // 1. 配置按鈕 GPIO
    gpio_reset_pin(BUTTON_GPIO);
    gpio_set_direction(BUTTON_GPIO, GPIO_MODE_INPUT);
    gpio_set_pull_mode(BUTTON_GPIO, GPIO_PULLUP_ONLY); // 啟用內部上拉電阻

    // 2. 配置 LED 燈條

    // Battery LED on RMT_CHANNEL_0
    rmt_config_t battery_rmt_config = {
        .rmt_mode = RMT_MODE_TX,
        .channel = RMT_CHANNEL_0,
        .gpio_num = BATTERY_LED_GPIO,
        .mem_block_num = 1,
        .tx_config.loop_en = false,
        .tx_config.carrier_en = false,
        .tx_config.idle_output_en = true,
        .tx_config.idle_level = RMT_IDLE_LEVEL_LOW,
        .clk_div = 2
    };
    ESP_ERROR_CHECK(rmt_config(&battery_rmt_config));
    ESP_ERROR_CHECK(rmt_driver_install(battery_rmt_config.channel, 0, 0));

    led_strip_config_t battery_strip_config = LED_STRIP_DEFAULT_CONFIG(LED_STRIP_PIXEL_NUM, (led_strip_dev_t)battery_rmt_config.channel);
    battery_led_strip = led_strip_new_rmt_ws2812(&battery_strip_config);

    // Alarm LED on RMT_CHANNEL_1
    rmt_config_t alarm_rmt_config = {
        .rmt_mode = RMT_MODE_TX,
        .channel = RMT_CHANNEL_1, // Use a different channel
        .gpio_num = ALARM_LED_GPIO,
        .mem_block_num = 1,
        .tx_config.loop_en = false,
        .tx_config.carrier_en = false,
        .tx_config.idle_output_en = true,
        .tx_config.idle_level = RMT_IDLE_LEVEL_LOW,
        .clk_div = 2
    };
    ESP_ERROR_CHECK(rmt_config(&alarm_rmt_config));
    ESP_ERROR_CHECK(rmt_driver_install(alarm_rmt_config.channel, 0, 0));

    led_strip_config_t alarm_strip_config = LED_STRIP_DEFAULT_CONFIG(LED_STRIP_PIXEL_NUM, (led_strip_dev_t)alarm_rmt_config.channel);
    alarm_led_strip = led_strip_new_rmt_ws2812(&alarm_strip_config);


    if (!battery_led_strip || !alarm_led_strip) {
        ESP_LOGE(TAG, "Failed to create LED strip instance");
    } else {
        // 初始狀態：關閉所有 LED
        set_led_color(battery_led_strip, 0, 0, 0);
        set_led_color(alarm_led_strip, 0, 0, 0);

        // 3. 創建按鈕和 LED 控制任務
        xTaskCreate(button_led_task, "button_led_task", 4096, NULL, 10, NULL);
    }
}
