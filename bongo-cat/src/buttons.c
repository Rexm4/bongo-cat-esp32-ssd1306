#include "buttons.h"
#include <esp_log.h>
static const char* TAG = "BUTTONS";

void buttons_init(void) {
    gpio_config_t config = {
        .pin_bit_mask = (1ULL << BTN_LEFT) | (1ULL << BTN_RIGHT),
        .mode         = GPIO_MODE_INPUT,
        .pull_up_en   = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type    = GPIO_INTR_DISABLE,
    };
    gpio_config(&config);
    ESP_LOGE(TAG, "Buttons initialized GPIO %d and %d", BTN_LEFT, BTN_RIGHT);
}

bool button_right_pressed(void) {
    return (gpio_get_level(BTN_RIGHT) == 0);
}
bool button_left_pressed(void) {
    return (gpio_get_level(BTN_LEFT) == 0);
}