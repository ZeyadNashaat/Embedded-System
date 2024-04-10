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
void vTask1(void *pvParameters);
void vTask2(void *pvParameters);

/* FreeRTOS Counting Semaphores */
xSemaphoreHandle xCountingSemaphore;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create counting semaphore */
    xCountingSemaphore = xSemaphoreCreateCounting(1, 1);

    /* Create Tasks here */
	xTaskCreate(vTask1, "Task 1", 256, NULL, 1, NULL);
    xTaskCreate(vTask2, "Task 2", 256, NULL, 1, NULL);

    vTaskStartScheduler();

    /* Should never reach here!  If you do then there was not enough heap
    available for the idle task to be created. */
    for (;;);

}


static void prvSetupHardware( void )
{
	/* Place here any needed HW initialization such as GPIO, UART, etc.  */
    UART0_Init();
}

void vTask1(void *pvParameters)
{
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(10);

    for (;;) {
        /* Block until the next release time. */
        vTaskDelay(xDelay);
        if (xSemaphoreTake(xCountingSemaphore, portMAX_DELAY) == pdTRUE) {
            /* Access the shared peripheral (UART) */
            UART0_SendString("I am Task 1\r\n");

            /* Release the peripheral */
            xSemaphoreGive(xCountingSemaphore);
        }
    }
}

void vTask2(void *pvParameters)
{
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(10);

    for (;;) {
        /* Block until the next release time. */
        vTaskDelay(xDelay);
        if (xSemaphoreTake(xCountingSemaphore, portMAX_DELAY) == pdTRUE) {
            /* Access the shared peripheral (UART) */
            UART0_SendString("I am Task 2\r\n");

            /* Release the peripheral */
            xSemaphoreGive(xCountingSemaphore);
        }
    }
}
/*-----------------------------------------------------------*/
