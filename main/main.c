
#include <stdint.h>
#include <stdio.h>
#include <string.h>


#include "driver/i2c_master.h"
#include "driver/i2c_types.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"


#include "freertos/projdefs.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "esp_log.h"

#include "sensor.h"
#define timeout 200
#define addr 0x40
#define Qlen 5

static QueueHandle_t Qbuf  ;
static QueueHandle_t mailbox ;
static TaskHandle_t logger_t;
static TaskHandle_t reader_t ;
typedef enum code{
      temp ,
      hum ,
      corrupt 
} Codes ;
void reader()
{
      vTaskDelay(pdMS_TO_TICKS(20)) ;
      float  data ;
      Codes signal ;
      for(;;)
      {
            // what to read 
             
            xQueuePeek(mailbox, &signal, portMAX_DELAY) ;
            switch (signal)
            {
            case  temp :
            { 
                  tempread(&data); // well ok 
                  if(xQueueSend(Qbuf, &data, pdMS_TO_TICKS(timeout)) != pdTRUE) 
                  {
                        ESP_LOGI("task start ", "task notified ") ;
                        
                        xTaskNotifyGive(logger_t) ;
                  }
                  ESP_LOGI("queue temp  ", "item added  ") ;
                  break ;
            } 
            case hum :
            { 
                  humread(&data);
                  if(xQueueSend(Qbuf, &data, pdMS_TO_TICKS(timeout)) != pdTRUE) 
                  {
                        ESP_LOGI("task start ", "task notified ") ;
                        
                        xTaskNotifyGive(logger_t) ;
                        
                  }
                  ESP_LOGI("queue hum", "item added  ") ;
                  break;
            }
            case corrupt :
            {
                  break; // for now on , i will update this later as project grow to handle corrupt value 
            }
            }
            vTaskDelay(pdMS_TO_TICKS(100)) ; // read every 1 sec 
      }
            
}
void logger()
{     
      vTaskDelay(pdMS_TO_TICKS(10)) ;
      float value  ;
      float curr ; 
      Codes signaL ;
      for(;;)
      {
            ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
            ESP_LOGW("logger","logger start") ;
            value = 0 ;
            while(uxQueueMessagesWaiting(Qbuf) != 0)
            {
                  xQueueReceive(Qbuf,&curr,10) ;
                  value += curr ;
            }
            value /= 5.0 ;
            xQueuePeek(mailbox,&signaL,0 );
            if(signaL == temp) ESP_LOGI("logger" , "temperature - %.2f",value);
            else if(signaL == hum) ESP_LOGI("logger" , "HUMIDITY  - %.2f",value);
            else ESP_LOGW("logger", "mailbox corrupted ");
            signaL = (signaL == temp) ? hum : temp;
            xQueueOverwrite(mailbox, &signaL ) ; 
      }
}
void app_main(void) 
{
      Codes initial = hum ;
      Qbuf = xQueueCreate(Qlen , sizeof(float))  ;
      mailbox = xQueueCreate(1 , sizeof(Codes)) ;
      xQueueSend(mailbox, &initial, 10) ;  // initialse mailbox with temp - 0 , hum - 1 
      i2c_init() ;
      xQueueReset(Qbuf);
      while((i2c_master_probe(bus ,addr , 3000 ) != ESP_OK))
      {
             ESP_LOGW("sensor", "device not found ") ;
             
      }
      xTaskCreate(logger," printer ", 4096, NULL, 3, &logger_t) ;
      xTaskCreate(reader," reader ", 4096, NULL, 2, &reader_t) ;
      ESP_LOGE("app","tasks created ") ;
}
