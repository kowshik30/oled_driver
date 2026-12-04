
#include "oled.h"

static bool i2c_init();
static bool i2c_deinit();
static bool i2c_slave_detect(uint8_t slave_address);

esp_err_t oled_init(void)
{
    if(i2c_init()){
        ESP_LOGI("oled","I2C Init Sucessfull!");
        if(i2c_slave_detect(0x3C))
        {
            ESP_LOGI("oled","Slave Detect Called!");
            return ESP_OK;
        }
    }
    return ESP_FAIL;


}

esp_err_t oled_deinit(void)
{
    i2c_deinit();
    return ESP_OK;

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



static bool i2c_slave_detect(uint8_t slave_address)
{
    if (slave_address > 0x7F)
    {
        ESP_LOGE("oled", "Invalid slave address");
        return false;
    }

    i2c_cmd_handle_t cmd = i2c_cmd_link_create();

    if (cmd == NULL)
    {
        ESP_LOGE("oled", "Unable to create I2C command link");
        return false;
    }

    // Build the I2C transaction
    esp_err_t ret = i2c_master_start(cmd);

    if (ret == ESP_OK)
    {
        ret = i2c_master_write_byte(
            cmd,
            (slave_address << 1) | I2C_MASTER_WRITE,
            true
        );
    }

    if (ret == ESP_OK)
    {
        ret = i2c_master_stop(cmd);
    }

    // Execute the I2C transaction
    if (ret == ESP_OK)
    {
        ret = i2c_master_cmd_begin(
            I2C_NUM_0,
            cmd,
            pdMS_TO_TICKS(100)
        );
    }

    // Release allocated memory
    i2c_cmd_link_delete(cmd);

    if (ret == ESP_OK)
    {
        ESP_LOGI("oled", "Slave detected at address 0x%02X",
                 slave_address);
        return true;
    }

    ESP_LOGE("oled", "Slave detection failed at 0x%02X: %s",
             slave_address, esp_err_to_name(ret));

    return false;
}