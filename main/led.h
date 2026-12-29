#pragma once 
#include <stdbool.h>
#include <stdint.h>
#include "driver/gpio.h"
#include "esp_err.h"

#define led  16
 gpio_config_t config = { 
      .pin_bit_mask = (1 << led) ,
      .mode = GPIO_MODE_OUTPUT ,
      
} ;
esp_err_t led_handle(uint8_t pin ) ;

