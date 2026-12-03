
#include "oled.h"

static bool i2c_init();


esp_err_t oled_init()
{


}

esp_err_t oled_deinit()
{


}
















//Private Function Definition

static bool i2c_init(void)
{
    i2c_config_t config = {
        .mode = I2C_MODE_MASTER,
        .scl_io_num = SCK_PIN,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .sda_io_num = SDA_PIN,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = I2C_CLOCK_FREQENCY,
        .clk_flags = 0,
    };

    // Configure the I2C peripheral
    esp_err_t ret = i2c_param_config(I2C_NUM_0, &config);

    if (ret != ESP_OK)
    {
        ESP_LOGE("oled", "I2C configuration failed: %s",
                 esp_err_to_name(ret));
        return false;
    }

    // Install the I2C driver
    ret = i2c_driver_install(I2C_NUM_0, I2C_MODE_MASTER,
                             0, 0, 0);

    if (ret != ESP_OK)
    {
        ESP_LOGE("oled", "I2C driver installation failed: %s",
                 esp_err_to_name(ret));
        return false;
    }

    ESP_LOGI("oled", "I2C initialized successfully");

    return true;
}

static bool i2c_deinit()
{
    esp_err_t ret = i2c_driver_delete(I2C_NUM_0);
    if(ret == ESP_OK)
    {
        ESP_LOGI("oled","The I2C Driver Deleted Successfully! ");
        return true;
    }
    else
    {
        ESP_LOGE("oled", "Unable to delete I2C driver: %s", esp_err_to_name(ret));
        return false;
    }
}