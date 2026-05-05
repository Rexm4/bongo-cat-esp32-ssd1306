#ifndef SSD1306_H__
#define SSD1306_H__

#include <driver/i2c_master.h>
#include <esp_err.h>

#define SSD1306_I2C_ADDR    0x3C
#define SSD1306_WIDTH       128
#define SSD1306_HEIGHT      64
#define SSD1306_BUFFER_SIZE (SSD1306_WIDTH * SSD1306_HEIGHT / 8)

esp_err_t ssd1306_init(i2c_master_bus_handle_t bus_handle, i2c_master_dev_handle_t* device_handle);

void ssd1306_clear();
void ssd1306_draw_bitmap(const uint8_t* bitmap);
esp_err_t ssd1306_flush(i2c_master_dev_handle_t device_handle);

#endif  // SSD1306_H__
