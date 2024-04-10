/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* MCAL includes. */
#include "uart0.h"

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS tasks */
void vTask1(void *pvParameters);
void vTask2(void *pvParameters);

xSemaphoreHandle xMutex1;
xSemaphoreHandle xMutex2;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Add counting semaphore */
    xMutex1 = xSemaphoreCreateMutex();
    xMutex2 = xSemaphoreCreateMutex();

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
    const TickType_t xDelay = pdMS_TO_TICKS(1000);

    for (;;) {
        vTaskDelay(xDelay);
        /* Acquire the first mutex */
        if (xSemaphoreTake(xMutex1, portMAX_DELAY) == pdTRUE) {
            UART0_SendString("Task 1 acquired mutex 1\r\n");
            /* Simulate the busy wait */
            vTaskDelay(xDelay);
            /* Acquire the second mutex */
            if (xSemaphoreTake(xMutex2, portMAX_DELAY) == pdTRUE) {
                UART0_SendString("Task 1 acquired mutex 2\r\n");

                /* Release the first mutex */
                xSemaphoreGive(xMutex2);
            }
            /* Release the second mutex */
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
            UART0_SendString("Task 2 acquired mutex 2\r\n");
            /* Simulate the busy wait */
            vTaskDelay(xDelay);
            /* Acquire the first mutex */
            if (xSemaphoreTake(xMutex1, portMAX_DELAY) == pdTRUE) {
                UART0_SendString("Task 2 acquired mutex 1\r\n");

                /* Release the first mutex */
                xSemaphoreGive(xMutex1);
            }
            /* Release the second mutex */
            xSemaphoreGive(xMutex2);
        }
    }
}
/*-----------------------------------------------------------*/
