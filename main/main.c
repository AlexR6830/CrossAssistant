#include <stdio.h>
#include <iot_button.h>
#include "button_gpio.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LED GPIO_NUM_2
#define Button GPIO_NUM_4
bool x = true;

static void button_cb(void *arg, void *data){
    if(x){
        gpio_set_level(LED,0);
        x = false;
    }else{
        gpio_set_level(LED,1);
        x = true;
    }
}

void app_main(void){
    // LED Setup
    const gpio_config_t LED_cfg = {
        .pin_bit_mask = (1ULL << LED),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLDOWN_DISABLE,
        .pull_down_en = GPIO_PULLUP_DISABLE,
        .intr_type = GPIO_INTR_DISABLE};
    gpio_config(&LED_cfg);

    // Button Setup
    const button_config_t btn_cfg = {0};
    const button_gpio_config_t btn_gpio_cfg = {
        .gpio_num = Button,
        .active_level = 1,
        .disable_pull = false,
    };
    button_handle_t btn;
    iot_button_new_gpio_device(&btn_cfg, &btn_gpio_cfg, &btn);
    iot_button_register_cb(btn, BUTTON_SINGLE_CLICK, NULL, button_cb, NULL);

    




    // TESTING 
    while(true){
        vTaskDelay(500);
        if(gpio_get_level(Button)){
            gpio_set_level(LED, 1);
        }else {
            gpio_set_level(LED, 0);
        }
    }
    
}
