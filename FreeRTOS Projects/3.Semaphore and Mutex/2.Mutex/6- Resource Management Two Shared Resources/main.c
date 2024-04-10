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
void vTask3(void *pvParameters);

/* Create a Mutex */
xSemaphoreHandle xMutex1;
xSemaphoreHandle xMutex2;

/* Shared Resources */
uint32_t uiSharedResource1;
uint32_t uiSharedResource2;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create 2 MUTEXES */
    xMutex1 = xSemaphoreCreateMutex();
    xMutex2 = xSemaphoreCreateMutex();

    /* Create Tasks here */
	xTaskCreate(vTask1, "Task 1", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
    xTaskCreate(vTask2, "Task 2", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
    xTaskCreate(vTask3, "Task 3", configMINIMAL_STACK_SIZE, NULL, 1, NULL);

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
    const TickType_t xDelay = pdMS_TO_TICKS(1000);

    for (;;) {
        vTaskDelay(xDelay);
        /* Acquire the first mutex */
        if (xSemaphoreTake(xMutex1, portMAX_DELAY) == pdTRUE) {
            /* Access the first shared resource */
            uiSharedResource1 = rand() % 100;

            /* Release the first mutex */
            xSemaphoreGive(xMutex1);
        }
    }
}

void vTask2(void *pvParameters)
{
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(1000);

    for (;;) {
        vTaskDelay(xDelay);
        /* Acquire the second mutex */
        if (xSemaphoreTake(xMutex2, portMAX_DELAY) == pdTRUE) {
            /* Access the second shared resource */
            uiSharedResource2 = rand() % 100;

            /* Release the second mutex */
            xSemaphoreGive(xMutex2);
        }
    }
}

void vTask3(void *pvParameters)
{
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(1000);

    for (;;) {
        vTaskDelay(xDelay);
        /* Acquire the first mutex */
        if (xSemaphoreTake(xMutex1, portMAX_DELAY) == pdTRUE) {
            /* Acquire the second mutex */
            if (xSemaphoreTake(xMutex2, portMAX_DELAY) == pdTRUE) {
                /* Process the shared resources data */
                UART0_SendString("Data 1: ");
                UART0_SendInteger(uiSharedResource1);
                UART0_SendString("\r\n");
                UART0_SendString("Data 2: ");
                UART0_SendInteger(uiSharedResource2);
                UART0_SendString("\r\n");
                UART0_SendString("Sum of Data: ");
                UART0_SendInteger(uiSharedResource1 + uiSharedResource2);
                UART0_SendString("\r\n");
                /* Release the first mutex */
                xSemaphoreGive(xMutex2);
            }
            /* Release the second mutex */
            xSemaphoreGive(xMutex1);
        }
    }
}
/*-----------------------------------------------------------*/
