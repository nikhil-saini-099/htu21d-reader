
#include <stdint.h>
#include <stdio.h>


#include "driver/i2c_master.h"
#include "driver/i2c_types.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"

#include "freertos/projdefs.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "portmacro.h"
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
                  tempread(&data);
                  if(xQueueSend(Qbuf, &data, pdMS_TO_TICKS(timeout)) != pdTRUE) 
                  {
                        xTaskNotifyGive(logger_t) ;
                  }
                  break ;
            } 
            case hum :
            { 
                  humread(&data);
                  if(xQueueSend(Qbuf, &data, pdMS_TO_TICKS(timeout)) != pdTRUE) 
                  {
                        xTaskNotifyGive(logger_t) ;
                  }
                  break;
            }
            case corrupt :
            {
                  break; // for now on , i will update this later as project grow to handle corrupt value 
            }
            }
            vTaskDelay(pdMS_TO_TICKS(1000)) ; // read every 1 sec 
      }
            
}
void logger()
{
      float value  ;
      float curr ; 
      Codes signaL ;
      for(;;)
      {
            ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
            value = 0 ;
            while(uxQueueMessagesWaiting(Qbuf) != 0)
            {
                  xQueueReceive(Qbuf,&curr,0) ;
                  value += curr ;
            }
            value /= 5.0 ;
            xQueuePeek(mailbox,&signaL,0 );
            if(signaL == temp) ESP_LOGI("logger" , "temperature - %.2f",value);
            if(signaL == hum) ESP_LOGI("logger" , "HUMIDITY  - %.2f",value);
            else ESP_LOGW("logger", "mailbox corrupted ");
            xQueueOverwrite(mailbox, 0 ) ; // for now only temperatur 
           
      }
}

 


void app_main(void) 
{

      Qbuf = xQueueCreate(Qlen , sizeof(float)) ;
      mailbox = xQueueCreate(1 , sizeof(Codes)) ;
      xQueueSend(mailbox, 0, 10) ;  // initialse mailbox with temp - 0 , hum - 1 
      i2c_init() ;
      if(i2c_master_probe(bus ,addr , 30 ) != ESP_OK)
      {
             ESP_LOGW("sensor", "device not found ") ;
             return;
      }
      


}
