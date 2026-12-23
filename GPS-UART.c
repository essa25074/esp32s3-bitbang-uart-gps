
#include "esp_rom_sys.h"
#include<stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define TX_PIN 40
#define RX_PIN 41

/*uint8_t data = 214;
uint8_t rec_data = 0;
uint8_t bit = 0;
uint8_t in_bit = 0;

void uart_send_byte(uint8_t data){
    rec_data = 0;
gpio_set_level(TX_PIN, 0);
esp_rom_delay_us(104);
for (int i= 0; i<=7; i++){
     bit = (data >> i) & 1U;
    gpio_set_level(TX_PIN, bit);
    esp_rom_delay_us(52);

     in_bit = gpio_get_level(RX_PIN);
     rec_data = rec_data | (in_bit << i);
    
    esp_rom_delay_us(52);


}
gpio_set_level(TX_PIN, 1);
 esp_rom_delay_us(104);

}
 */
uint8_t rec_data = 0;
uint8_t bit = 0;

uint8_t uart_rec_byte(){
    rec_data = 0;
   while(gpio_get_level(RX_PIN)==1){
   }
    esp_rom_delay_us(156);
    for (int i= 0; i<=7; i++){
     bit = gpio_get_level(RX_PIN);
     rec_data = rec_data | (bit << i);
        esp_rom_delay_us(104);
        
   }
return rec_data;

}
char buffer[501];

void app_main(){

 gpio_reset_pin(RX_PIN);
 gpio_set_direction(RX_PIN, GPIO_MODE_INPUT);
 
 vTaskDelay(pdMS_TO_TICKS(1000));;

 while(1){
    for(int i=0;i<500;i++){
        buffer[i] = uart_rec_byte();
        
    }
    buffer[500]='\0';
        printf("%s\n", buffer);
        vTaskDelay(pdMS_TO_TICKS(10));
 }

 /**
 while(1){
    
    uart_send_byte(data);
    vTaskDelay(pdMS_TO_TICKS(1000));
    printf("Data sent: %u\n", data);
    printf("Data received: %u\n", rec_data);

 }
 */


 
}