/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* MCAL includes. */
#include "gpio.h"
#include "uart0.h"

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS tasks */
void vButtonTask(void *pvParameters);
void vButtonHandlerTask(void *pvParameters);

/* FreeRTOS Binary Semaphores */
xSemaphoreHandle xBinarySemaphore;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create a binary semaphore */
    xBinarySemaphore = xSemaphoreCreateBinary();

    /* Create Tasks here */
    xTaskCreate(vButtonTask, "Button Task", 256, NULL, 1, NULL);
    xTaskCreate(vButtonHandlerTask, "Button Handler Task", 256, NULL, 2, NULL);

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

void vButtonTask(void *pvParameters)
{
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(150);
    uint8_t ucButtonState;

    for (;;) {
        /* Delay to avoid reading the button state too frequently */
        vTaskDelay(xDelay);
        /* Read the button state */
        ucButtonState = GPIO_SW1GetState();

        if (PRESSED == ucButtonState) {
            /* Button is pressed */
            /* Perform the action to give the semaphore to the handler */
            UART0_SendString("Button is pressed\r\n");
            xSemaphoreGive(xBinarySemaphore);
        }
    }
}

void vButtonHandlerTask(void *pvParameters)
{
    for (;;) {
        /* Waits until the semaphore is given (button is pressed). */
        if (xSemaphoreTake(xBinarySemaphore, portMAX_DELAY) == pdTRUE) {
            GPIO_GreenLedToggle();
            UART0_SendString("Button press is handled\r\n");
        }
    }
}
/*-----------------------------------------------------------*/
