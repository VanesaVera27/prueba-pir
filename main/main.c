#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define PIR_GPIO   GPIO_NUM_14
#define FLASH_GPIO GPIO_NUM_4

void app_main(void)
{
    // Configuración del flash
    gpio_reset_pin(FLASH_GPIO);
    gpio_set_direction(FLASH_GPIO, GPIO_MODE_OUTPUT);
    gpio_set_level(FLASH_GPIO, 0);  // apagado seguro

    // Configuración del PIR
    gpio_reset_pin(PIR_GPIO);
    gpio_set_direction(PIR_GPIO, GPIO_MODE_INPUT);

    // Tiempo para que todo se estabilice
    vTaskDelay(pdMS_TO_TICKS(500));

    while (1) {
        int pir = gpio_get_level(PIR_GPIO);

        if (pir == 1) {
            gpio_set_level(FLASH_GPIO, 1);  // movimiento
        } else {
            gpio_set_level(FLASH_GPIO, 0);  // sin movimiento
        }

        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
