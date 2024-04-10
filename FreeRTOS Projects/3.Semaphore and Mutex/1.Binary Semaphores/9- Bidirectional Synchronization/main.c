/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* MCAL includes. */
#include "gpio.h"
#include "uart0.h"
#include "tm4c123gh6pm_registers.h"
#include "tm4c123gh6pm.h"

/* Other includes */
#include <stdlib.h>

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS tasks */
void vTask1(void *pvParameters);
void vTask2(void *pvParameters);
void vTask3(void *pvParameters);

xSemaphoreHandle xSemaphore1;
xSemaphoreHandle xSemaphore2;
xSemaphoreHandle xSemaphore3;

volatile uint32_t uiSharedDataTask1ToTask2 = 0;
volatile uint32_t uiSharedDataTask2ToTask3 = 0;
volatile uint32_t uiSharedDataTask3ToTask1 = 0;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create a binary semaphore */
    xSemaphore1 = xSemaphoreCreateBinary();
    xSemaphore2 = xSemaphoreCreateBinary();
    xSemaphore3 = xSemaphoreCreateBinary();

    /* Create Tasks here */
    xTaskCreate(vTask1, "Task 1", configMINIMAL_STACK_SIZE, NULL, 3, NULL);
    xTaskCreate(vTask2, "Task 2", configMINIMAL_STACK_SIZE, NULL, 2, NULL);
    xTaskCreate(vTask3, "Task 3", configMINIMAL_STACK_SIZE, NULL, 1, NULL);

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
        /* Wait for xSemaphore1 to be given by task 3 */
        xSemaphoreTake(xSemaphore1, portMAX_DELAY);

        vTaskDelay(xDelay); /* Simulate some work */

        /* Consumes and process the data produced by task 3 */
        UART0_SendString("Task 1 received the data from task 3: ");
        UART0_SendInteger(uiSharedDataTask3ToTask1);
        UART0_SendString("\r\n");

        /* Produce data to task 2 */
        uiSharedDataTask1ToTask2++;

        /* Signal Task 2 to unblock it */
        xSemaphoreGive(xSemaphore2);
    }
}

void vTask2(void *pvParameters) {
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(1000);

    for (;;) {
        /* Wait for xSemaphore2 to be given by task 1 */
        xSemaphoreTake(xSemaphore2, portMAX_DELAY);

        vTaskDelay(xDelay); /* Simulate some work */

        /* Consumes and process the data produced by task 3 */
        UART0_SendString("Task 2 received the data from task 1: ");
        UART0_SendInteger(uiSharedDataTask1ToTask2);
        UART0_SendString("\r\n");

        /* Produce data to task 3 */
        uiSharedDataTask2ToTask3 += 2;

        /* Signal Task 3 to unblock it */
        xSemaphoreGive(xSemaphore3);
    }
}

void vTask3(void *pvParameters) {
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(1000);

    for (;;) {
        /* Wait for xSemaphore3 to be given by task 2 */
        xSemaphoreTake(xSemaphore3, portMAX_DELAY);

        vTaskDelay(xDelay); /* Simulate some work */

        /* Consumes and process the data produced by task 2 */
        UART0_SendString("Task 3 received the data from task 2: ");
        UART0_SendInteger(uiSharedDataTask2ToTask3);
        UART0_SendString("\r\n");

        /* Produce data to task 1 */
        uiSharedDataTask3ToTask1 += 3;

        /* Signal Task 1 to unblock it */
        xSemaphoreGive(xSemaphore1);
    }
}

/*-----------------------------------------------------------*/
