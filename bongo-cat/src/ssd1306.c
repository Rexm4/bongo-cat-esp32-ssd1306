#include "ssd1306.h"
#include <string.h>
#include "esp_log.h"

static const char* TAG = "SSD1306";

static uint8_t buffer[SSD1306_BUFFER_SIZE];

static const uint8_t INIT_SEQ[] = {
    0x00,       /* byte de control: Co=0, D/C#=0  → todos son comandos */
    0xAE,       /* Display OFF                                          */
    0xD5, 0x80, /* Clock divide ratio / oscillator frequency            */
    0xA8, 0x3F, /* Multiplex ratio: 64 líneas (63 = 0x3F)              */
    0xD3, 0x00, /* Display offset: 0                                    */
    0x40,       /* Start line: 0                                        */
    0x8D, 0x14, /* Charge pump: habilitar                               */
    0x20, 0x00, /* Memory addressing mode: Horizontal                   */
    0xA1,       /* Segment re-map: columna 127 → SEG0                  */
    0xC8,       /* COM output scan direction: remapped                  */
    0xDA, 0x12, /* COM pins hardware config                             */
    0x81, 0xCF, /* Contrast: 0xCF                                      */
    0xD9, 0xF1, /* Pre-charge period                                    */
    0xDB, 0x40, /* VCOMH deselect level                                 */
    0xA4,       /* Entire display ON: sigue el contenido de RAM         */
    0xA6,       /* Normal display (no invertido)                        */
    0xAF,       /* Display ON                                           */
};

static const uint8_t SET_FULL_PAGE[] = {
    0x00,             /* byte de control: todos comandos */
    0x21, 0x00, 0x7F, /* Column address: 0..127  */
    0x22, 0x00, 0x07, /* Page address:   0..7    */
};

esp_err_t ssd1306_init(i2c_master_bus_handle_t bus_handle, i2c_master_dev_handle_t* dev_handle) {

    i2c_device_config_t config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address  = SSD1306_I2C_ADDR,
        .scl_speed_hz    = 100000,
        .scl_wait_us     = 0,
    };

    esp_err_t ret = i2c_master_bus_add_device(bus_handle, &config, dev_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to add device to I2C bus: %s", esp_err_to_name(ret));
        return ret;
    }

    ret = i2c_master_transmit(*dev_handle, INIT_SEQ, sizeof(INIT_SEQ), -1);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize SSD1306: %s", esp_err_to_name(ret));
        return ret;
    }

    ssd1306_clear();
    ESP_LOGE(TAG, "SSD1306 initialized");
    return ESP_OK;
}

void ssd1306_clear() {
    memset(buffer, 0x00, sizeof(buffer));
}

void ssd1306_draw_bitmap(const uint8_t* bitmap) {
    for (int page = 0; page < 8; page++) {
        for (int col = 0; col < SSD1306_WIDTH; col++) {
            uint8_t byte = 0x00;
            for (int bit = 0; bit < 8; bit++) {
                int row        = page * 8 + bit;
                int byte_index = (row * SSD1306_WIDTH + col) / 8;
                int bit_shift  = 7 - (col % 8);
                if ((bitmap[byte_index] >> bit_shift) & 0x01) {
                    byte |= (1 << bit);
                }
            }
            buffer[page * SSD1306_WIDTH + col] = byte;
        }
    }
}

esp_err_t ssd1306_flush(i2c_master_dev_handle_t dev_handle) {
    esp_err_t ret = i2c_master_transmit(dev_handle, SET_FULL_PAGE, sizeof(SET_FULL_PAGE), -1);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to set page: %s", esp_err_to_name(ret));
        return ret;
    }

    static uint8_t tx_buffer[1 + SSD1306_BUFFER_SIZE];
    tx_buffer[0] = 0x40;
    memcpy(&tx_buffer[1], buffer, sizeof(buffer));

    ret = i2c_master_transmit(dev_handle, tx_buffer, sizeof(tx_buffer), -1);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to transmit buffer: %s", esp_err_to_name(ret));
        return ret;
    }
    return ESP_OK;
}
