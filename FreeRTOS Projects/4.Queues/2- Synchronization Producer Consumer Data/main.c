/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* MCAL includes. */
#include "gpio.h"
#include "uart0.h"

/* Other includes */
#include <stdlib.h>

/* The HW setup function */
static void prvSetupHardware( void );

#define RED_LED   0
#define GREEN_LED 1
#define BLUE_LED  2

/* FreeRTOS tasks */
void vProducerTask(void *pvParameters);
void vConsumerTask(void *pvParameters);

/* FreeRTOS Queues */
QueueHandle_t xQueue;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create a queue */
    xQueue = xQueueCreate(5, sizeof(uint32));

    /* Create Tasks here */
    xTaskCreate(vProducerTask, "Producer Task", 256, NULL, 1, NULL);
    xTaskCreate(vConsumerTask, "Consumer Task", 256, NULL, 2, NULL); /* Higher Priority */

    vTaskStartScheduler();

    /* Should never reach here!  If you do then there was not enough heap
    available for the idle task to be created. */
    for (;;);

}


static void prvSetupHardware( void )
{
    /* Place here any needed HW initialization such as GPIO, UART, etc.  */
    GPIO_BuiltinButtonsLedsInit();
}

void vProducerTask(void *pvParameters)
{
    uint32_t uiLedToToggle;
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(2000);

    for (;;) {
        vTaskDelay(xDelay);

        /* Send data (LED to toggle) */
        uiLedToToggle = rand() % 3;
        xQueueSend(xQueue, &uiLedToToggle, portMAX_DELAY);
    }
}

void vConsumerTask(void *pvParameters)
{
    uint32_t uiLedToToggle;
    for (;;) {
        if (xQueueReceive(xQueue, &uiLedToToggle, portMAX_DELAY) == pdTRUE) {
            if(RED_LED == uiLedToToggle) {
                GPIO_RedLedToggle();
            }
            else if (GREEN_LED == uiLedToToggle) {
                GPIO_GreenLedToggle();
            }
            else if (BLUE_LED == uiLedToToggle) {
                GPIO_BlueLedToggle();
            }
        }
    }
}
/*-----------------------------------------------------------*/
