#include <stdint.h>
#include "esp_err.h"
#include "driver/i2c_master.h"
#include "driver/i2c_types.h"
#pragma once
extern  i2c_master_bus_handle_t bus;
extern    i2c_master_dev_handle_t dev;
extern i2c_master_bus_config_t mas1 ;
extern i2c_device_config_t dev1  ;
void i2c_init() ;
uint8_t htu21dcrc(uint8_t *data, uint8_t len) ;
esp_err_t sensor_read(uint8_t cmd, uint16_t *data) ;
esp_err_t tempread(float *temp) ;
esp_err_t humread(float *hum) ;