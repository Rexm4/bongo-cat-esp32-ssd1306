#include <driver/i2c_master.h>
#include <esp_log.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <stdio.h>

#include "bitmap.h"
#include "buttons.h"
#include "ssd1306.h"

static const char* TAG = "MAIN";

#define I2C_SCL_PIN  GPIO_NUM_9
#define I2C_SDA_PIN  GPIO_NUM_8
#define I2C_PORT_NUM I2C_NUM_0

static esp_err_t i2c_bus_create(i2c_master_bus_handle_t* bus_handle) {
    i2c_master_bus_config_t busConfig = {
        .i2c_port                     = I2C_PORT_NUM,
        .scl_io_num                   = I2C_SCL_PIN,
        .sda_io_num                   = I2C_SDA_PIN,
        .clk_source                   = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt            = 0,
        .flags.enable_internal_pullup = true,
    };
    return i2c_new_master_bus(&busConfig, bus_handle);
}

void app_main() {
    vTaskDelay(pdMS_TO_TICKS(3000));

    buttons_init();

    i2c_master_bus_handle_t bus_handle;
    i2c_bus_create(&bus_handle);

    i2c_master_dev_handle_t oled_handle;

    ssd1306_init(bus_handle, &oled_handle);

    ssd1306_draw_bitmap(bongo_cat_rest);
    ssd1306_flush(oled_handle);

    const uint8_t* current_bitmap = bongo_cat_rest;
    const uint8_t* next_bitmap    = NULL;

    for (;;) {

        if (button_left_pressed() && !button_right_pressed()) {  // left button pressed
            next_bitmap = bongo_cat_left;
        } else if (button_right_pressed() && !button_left_pressed()) {  // right button pressed
            next_bitmap = bongo_cat_right;
        } else if (button_left_pressed() && button_right_pressed()) {  // both buttons pressed
            next_bitmap = bongo_cat_both;
        } else {  // any buttons pressed
            next_bitmap = bongo_cat_rest;
        }

        if (next_bitmap != current_bitmap) {
            current_bitmap = next_bitmap;
            ssd1306_draw_bitmap(current_bitmap);
            esp_err_t ret = ssd1306_flush(oled_handle);
            if (ret != ESP_OK) {
                ESP_LOGE(TAG, "Failed to update ssd1306");
            }
        }

        vTaskDelay(pdMS_TO_TICKS(20));
    }
}