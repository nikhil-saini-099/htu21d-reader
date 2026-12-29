#include "driver/i2c_master.h"
#include "driver/i2c_types.h"
#include "esp_log.h"
#include "freertos/idf_additions.h"
#include "freertos/projdefs.h"
#include "sensor.h"
#define scl_pin 17
#define sda_pin 18
#define addr 0x40
#define speed 400000
#define timeout 100
#define TempMeas_cmd 0xF3
#define HumMeas_cmd 0xF5
i2c_master_bus_handle_t bus = NULL;
i2c_master_dev_handle_t dev = NULL;
i2c_master_bus_config_t mas1 = {.clk_source = I2C_CLK_SRC_DEFAULT,
                                  .i2c_port = I2C_NUM_1,
                                  .scl_io_num = scl_pin,
                                  .sda_io_num = sda_pin,
                                  .flags.enable_internal_pullup = true

  };
 i2c_device_config_t dev1 = {
      .dev_addr_length = I2C_ADDR_BIT_LEN_7,
      .device_address = addr,
      .scl_speed_hz = speed,

  };

void i2c_init() {
  
  
  ESP_ERROR_CHECK(i2c_new_master_bus(&mas1, &bus));
  ESP_ERROR_CHECK(i2c_master_bus_add_device(bus, &dev1, &dev));
}
uint8_t htu21dcrc(uint8_t *data, uint8_t len) {
  uint8_t crc = 0;
  for (size_t i = 0; i < len; i++) {
    crc ^= data[i];
    for (int b = 0; b < 8; b++) {
      crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x31) : (uint8_t)(crc << 1);
    }
  }
  return crc;
}
esp_err_t sensor_read(uint8_t cmd, uint16_t *data) {
  esp_err_t err = i2c_master_transmit(dev, &cmd, 1, timeout);
  if (err != ESP_OK)
    return err;
// recieve value 
  ESP_LOGW("read", "transmision completed") ;
  vTaskDelay(pdMS_TO_TICKS(100)) ;
  uint8_t buf[3];
  esp_err_t er = i2c_master_receive(dev, buf, sizeof(buf), timeout);
  if (er != ESP_OK)
    return er;
  ESP_LOGW("read", "recieved completed") ;
// crc check 
  if (htu21dcrc(buf, 2) != buf[2])
    return ESP_ERR_INVALID_CRC;

  *data = ((uint16_t)buf[0] << 8 | buf[1]) & 0xfffc;
  return ESP_OK;
}
esp_err_t tempread(float *temp)
{
      uint16_t raw ;
      esp_err_t err = sensor_read(TempMeas_cmd ,&raw );
      if(err != ESP_OK) return err ;
      *temp = -46.85f + 175.72f * (raw / 65536.0f);
      return ESP_OK ;
}
esp_err_t humread(float *hum)
{
      uint16_t raw ;
      esp_err_t err = sensor_read(HumMeas_cmd ,&raw );
      if(err != ESP_OK) return err ;
      float h = -6.0f + 125.0f * raw / 65536.0f;
    if (h < 0.0f)   h = 0.0f;
    if (h > 100.0f) h = 100.0f;
    *hum = h;
      return ESP_OK ;
}
