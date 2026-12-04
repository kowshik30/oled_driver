/**
 * Reference: https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/i2c.html
 */
#include <string.h>
 #include "driver/i2c.h"
#include "esp_err.h"
#include "esp_check.h"
#include "esp_log.h"


#define I2C_ADDRESS 0x3C
#define SDA_PIN GPIO_NUM_8
#define SCK_PIN GPIO_NUM_9
#define I2C_CLOCK_FREQENCY 100000

#define OLED_WIDTH  128
#define OLED_HEIGHT 64

esp_err_t oled_init();

esp_err_t oled_deinit();

esp_err_t oled_write_data();