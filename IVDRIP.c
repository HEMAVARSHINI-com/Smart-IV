#include<stdio.h>
#include"common_utils.h"
#include"main_application.h"
#include"log_disabled.h"
void main_application(void)
{
    uint32_t no_drop_counter = 0;

    while(true)
    {
        bsp_io_level_t sensor_state;

        R_IOPORT_PinRead(&g_ioport_ctrl, BSP_IO_PORT_04_PIN_00, &sensor_state);

        if(sensor_state == BSP_IO_LEVEL_LOW)
        {
            // Drop detected
            utils_set_LED(LED2_LED, BSP_IO_LEVEL_HIGH);   // LED ON
            utils_set_LED(LED1_LED, BSP_IO_LEVEL_LOW);    // buzzer OFF

            no_drop_counter = 0; // reset timer
        }
        else
        {
            // No drip detected
            utils_set_LED(LED2_LED, BSP_IO_LEVEL_LOW);    // LED OFF

            no_drop_counter++;

            if(no_drop_counter >= 100)
            {
                // 10 seconds passed
                utils_set_LED(LED1_LED, BSP_IO_LEVEL_HIGH);  // buzzer ON
            }
        }

        R_BSP_SoftwareDelay(100, BSP_DELAY_UNITS_MILLISECONDS);
    }
}