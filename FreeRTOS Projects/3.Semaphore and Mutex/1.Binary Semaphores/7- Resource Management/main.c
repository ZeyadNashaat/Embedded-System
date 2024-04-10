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

/* FreeRTOS Binary Semaphores */
xSemaphoreHandle xBinarySemaphore;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create a binary semaphore */
    xBinarySemaphore = xSemaphoreCreateBinary();

    /* Create Tasks here */
	xTaskCreate(vTask1, "Task 1", 256, NULL, 1, NULL);
    xTaskCreate(vTask2, "Task 2", 256, NULL, 1, NULL);

    /* Semaphore is initially given to be used for resource management */
    xSemaphoreGive(xBinarySemaphore);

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
    const TickType_t xDelay = pdMS_TO_TICKS(1);

    for (;;) {
        /* Block until the next release time. */
        vTaskDelay(xDelay);

        /* Tries to acquire the semaphore. */
		if (xSemaphoreTake(xBinarySemaphore, portMAX_DELAY) == pdTRUE) {
            /* If succeed an access to the shared peripheral (UART) is made */
            UART0_SendString("I am Task 1\r\n");

            /* Release the peripheral */
            xSemaphoreGive(xBinarySemaphore);
        }
    }
}

void vTask2(void *pvParameters)
{
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(1);

    for (;;) {
        /* Block until the next release time. */
        vTaskDelay(xDelay);

        /* Tries to acquire the semaphore. */
        if (xSemaphoreTake(xBinarySemaphore, portMAX_DELAY) == pdTRUE) {
            /* If succeed an access to the shared peripheral (UART) is made */
            UART0_SendString("I am Task 2\r\n");

            /* Release the peripheral */
            xSemaphoreGive(xBinarySemaphore);
        }
    }
}
/*-----------------------------------------------------------*/
