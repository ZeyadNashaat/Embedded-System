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

/* FreeRTOS tasks */
void vTask1(void *pvParameters);
void vTask2(void *pvParameters);

/* FreeRTOS Binary Semaphores */
xSemaphoreHandle xSemaphore1;
xSemaphoreHandle xSemaphore2;

/* Data to communicate */
volatile uint32_t uiSharedDataTask1ToTask2 = 0;
volatile uint32_t uiSharedDataTask2ToTask1 = 0;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create two binary semaphores for the bi-synchronization. */
    xSemaphore1 = xSemaphoreCreateBinary();
    xSemaphore2 = xSemaphoreCreateBinary();

    /* Create Tasks here */
    xTaskCreate(vTask1, "Task 1", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
    xTaskCreate(vTask2, "Task 2", configMINIMAL_STACK_SIZE, NULL, 1, NULL);

    /* Task 1 is initially unblocked */
    xSemaphoreGive(xSemaphore1);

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

void vTask1(void *pvParameters) {
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(1000);

    for (;;) {
        vTaskDelay(xDelay); /* Simulate some work */

        /* Wait for xSemaphore1 to be given by task 2 */
        xSemaphoreTake(xSemaphore1, portMAX_DELAY);

        /* Processes the data produced by task 2 */
        UART0_SendString("Task 1 received the data from task 2: ");
        UART0_SendInteger(uiSharedDataTask2ToTask1);
        UART0_SendString("\r\n");

        /* Produce data to task 2 */
        uiSharedDataTask1ToTask2++;

        /* Signal task 2 that data is ready */
        xSemaphoreGive(xSemaphore2);
    }
}

void vTask2(void *pvParameters) {
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(1000);

    for (;;) {
        vTaskDelay(xDelay); /* LED on for 100ms */

        /* Wait for xSemaphore2 to be given by task 1 */
        xSemaphoreTake(xSemaphore2, portMAX_DELAY);

        /* Processes the data produced by task 1 */
        if (uiSharedDataTask1ToTask2 % 2 == 0) {
            /* Toggle green led when the data is even */
            GPIO_GreenLedToggle();
        }
        else {
            /* Toggle red led when the data is odd */
            GPIO_RedLedToggle();
        }

        /* Produce data to task 1 */
        uiSharedDataTask2ToTask1 = rand() % 100;


        /* Signal task 1 that data is ready */
        xSemaphoreGive(xSemaphore1);
    }
}
/*-----------------------------------------------------------*/
