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

/* Preprocessor Macros */
#define mainRED_LED   0
#define mainGREEN_LED 1
#define mainBLUE_LED  2

/* FreeRTOS tasks */
void vProducerTask(void *pvParameters);
void vConsumerTask(void *pvParameters);

/* FreeRTOS Binary Semaphores */
xSemaphoreHandle xBinarySemaphore;

/* Synchronization Variable */
uint32_t uiLedToToggle;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create a binary semaphore */
    xBinarySemaphore = xSemaphoreCreateBinary();

    /* Create Tasks here */
    xTaskCreate(vProducerTask, "Producer Task", 256, NULL, 1, NULL);
    xTaskCreate(vConsumerTask, "Consumer Task", 256, NULL, 2, NULL);

    vTaskStartScheduler();

    /* Should never reach here!  If you do then there was not enough heap
    available for the idle task to be created. */
    for (;;);

}


static void prvSetupHardware( void )
{
    /* Place here any needed HW initialization such as GPIO, UART, etc.  */
    GPIO_BuiltinButtonsLedsInit();
    UART0_Init();
}

void vProducerTask(void *pvParameters)
{
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(2000);

    for (;;) {
        vTaskDelay(xDelay);

        /* LED to toggle is confirmed */
        uiLedToToggle = rand() % 3;
        UART0_SendString("Producer Task Requests to Toggle ");
        switch(uiLedToToggle)
        {
            case mainRED_LED:
                UART0_SendString("Red LED\r\n");
                break;
            case mainGREEN_LED:
                UART0_SendString("Green LED\r\n");
                break;
            case mainBLUE_LED:
                UART0_SendString("Blue LED\r\n");
                break;
            default:
                /* Do Nothing */
                break;
        }

        xSemaphoreGive(xBinarySemaphore);
    }
}

void vConsumerTask(void *pvParameters)
{
    for (;;) {
        /* Tries to take the binary semaphore to check if a new data is available for processing. */
        if (xSemaphoreTake(xBinarySemaphore, portMAX_DELAY) == pdTRUE) {
            /* If new data is available in uiLedToToggle its processed and the targeted LED is toggled. */
            switch(uiLedToToggle)
            {
                case mainRED_LED:
                    GPIO_RedLedToggle();
                    break;
                case mainGREEN_LED:
                    GPIO_GreenLedToggle();
                    break;
                case mainBLUE_LED:
                    GPIO_BlueLedToggle();
                    break;
                default:
                    /* Do Nothing */
                    break;
            }
        }
    }
}
/*-----------------------------------------------------------*/
