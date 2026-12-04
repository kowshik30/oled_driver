
#include "oled.h"
#define OLED_BUFFER_SIZE (OLED_WIDTH * OLED_HEIGHT / 8)
static uint8_t oled_buffer[OLED_BUFFER_SIZE + 1] = {0};

static bool i2c_init();
static bool i2c_deinit();
static bool i2c_slave_detect(uint8_t slave_address);
static bool i2c_write(uint8_t slave_address, const uint8_t *data, size_t data_len);

esp_err_t oled_init(void)
{
    if(i2c_init()){
        ESP_LOGI("oled","I2C Init Sucessfull!");
        if(i2c_slave_detect(0x3C))
        {
            ESP_LOGI("oled","Slave Detect Called!");
            return ESP_OK;
        }
        else{
            return ESP_FAIL;
        }
    }
    uint8_t commands[] = {
        0x00,       // Command control byte
        0xAE,       // Display OFF
        0xD5, 0x80, // Clock configuration
        0xA8, 0x3F, // Multiplex ratio (64 rows)
        0xD3, 0x00, // Display offset
        0x40,       // Start line
        0x8D, 0x14, // Enable charge pump
        0x20, 0x00, // Horizontal addressing mode
        0xA1,       // Segment remapping
        0xC8,       // COM scan direction
        0xDA, 0x12, // COM pin configuration
        0x81, 0x7F, // Contrast
        0xD9, 0xF1, // Precharge period
        0xDB, 0x40, // VCOMH voltage
        0xA4,       // Display framebuffer contents
        0xA6,       // Normal display
        0x2E,       // Disable scrolling
        0xAF        // Display ON
    };

    if (i2c_write(0x3C, commands, sizeof(commands)))
    {
        ESP_LOGI("oled", "OLED initialized successfully!");
        return ESP_OK;
    }

    return ESP_FAIL;


}

esp_err_t oled_deinit(void)
{
    i2c_deinit();
    return ESP_OK;

}

esp_err_t oled_write_data(void)
{
    uint8_t commands[] = {
        0x00,       // Command control byte
        0xAE,       // Display OFF
        0x8D, 0x14, // Enable charge pump
        0xA5,       // Force all pixels ON
        0xAF        // Display ON
    };

    if (i2c_write(0x3C, commands, sizeof(commands)))
    {
        ESP_LOGI("oled", "OLED test successful");
        return ESP_OK;
    }

    return ESP_FAIL;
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


static bool i2c_write(uint8_t slave_address,
                      const uint8_t *data,
                      size_t data_len)
{
    if (slave_address > 0x7F || data == NULL || data_len == 0)
    {
        ESP_LOGE("oled", "Invalid arguments");
        return false;
    }

    i2c_cmd_handle_t cmd = i2c_cmd_link_create();

    if (cmd == NULL)
    {
        ESP_LOGE("oled", "Unable to create I2C command link");
        return false;
    }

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
        ret = i2c_master_write(
            cmd, data, data_len, true
        );
    }

    if (ret == ESP_OK)
    {
        ret = i2c_master_stop(cmd);
    }

    if (ret == ESP_OK)
    {
        ret = i2c_master_cmd_begin(
            I2C_NUM_0,
            cmd,
            pdMS_TO_TICKS(1000)
        );
    }

    i2c_cmd_link_delete(cmd);

    if (ret == ESP_OK)
    {
        ESP_LOGI("oled", "Data Written to 0x%02X",
                 slave_address);
        return true;
    }

    ESP_LOGE("oled", "Write failed: %s",
             esp_err_to_name(ret));

    return false;
}