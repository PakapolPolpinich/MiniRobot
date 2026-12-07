#include <stdio.h>

#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LED_PIN GPIO_NUM_2

static void led_blink_task(void *arg)
{
    (void)arg;
    int level = 1;

    while (1) {
        gpio_set_level(LED_PIN, level);
        vTaskDelay(pdMS_TO_TICKS(1000));
        level = !level;
    }
}

void app_main(void)
{
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);

    BaseType_t result = xTaskCreate(
        led_blink_task, /*Task to run */
        "led_blink",    /*name of Task */
        2048,           /*stack size in bytes */
        NULL,           /*data to pass to Task */
        1,              /*priority */
        NULL            /*don't save Task Handle */
    );

    if (result != pdPASS) {
        puts("Failed to create LED task");
    } else{
        /*do not thing*/
    }
}