
#include <stdint.h>
#include <stdio.h>


#include "driver/i2c_master.h"
#include "driver/i2c_types.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "sensor.h"
#define addr 0x40

static



void app_main(void) 
{
      i2c_init() ;
      if(i2c_master_probe(bus ,addr , 30 ) != ESP_OK)
      {
             ESP_LOGW("sensor", "device not found ") ;
             return;
      }


}
