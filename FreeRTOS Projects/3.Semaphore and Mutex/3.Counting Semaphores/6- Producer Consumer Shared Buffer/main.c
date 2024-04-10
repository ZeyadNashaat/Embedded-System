/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* MCAL includes. */
#include "gpio.h"
#include "uart0.h"
#include "tm4c123gh6pm_registers.h"

/* Other includes */
#include <stdlib.h>

/* Macros */
#define SHARED_BUFFER_SIZE 10

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS tasks */
void vProducerTask(void *pvParameters);
void vConsumerTask(void *pvParameters);

/* FreeRTOS Couting Semaphores */
xSemaphoreHandle xCountingSemaphore;

/* Shared Buffer and access indices */
uint32_t sharedBuffer[SHARED_BUFFER_SIZE];
uint32_t sharedBufferProducerIndex = 0;
uint32_t sharedBufferConsumerIndex = 0;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create a counting semaphore */
    xCountingSemaphore = xSemaphoreCreateCounting(SHARED_BUFFER_SIZE, 0);

    /* Create Tasks here */
    xTaskCreate(vProducerTask, "Producer Task", 256, NULL, 1, NULL);
    xTaskCreate(vConsumerTask, "Consumer Task", 256, NULL, 1, NULL);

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
    const TickType_t xDelay = pdMS_TO_TICKS(500);

    for (;;) {
        /* Block until the next release time. */
        vTaskDelay(xDelay);

        /* Check if the next indext that the producer push shared data into is available or not. */
        /* If the buffer if full the next producer index should be the same as the consumer index. */
        if ((sharedBufferProducerIndex + 1) % SHARED_BUFFER_SIZE == sharedBufferConsumerIndex) {
            /* Shared buffer is full */
            UART0_SendString("Sending data failed shared buffer is full.\r\n");
        }
        else {
            /* At lease one empty place exists in the shared buffer. */
            sharedBuffer[sharedBufferProducerIndex] = rand() % 100;
            UART0_SendString("Producer task sends data ");
            UART0_SendInteger(sharedBuffer[sharedBufferProducerIndex]);
            UART0_SendString(" at index ");
            UART0_SendInteger(sharedBufferProducerIndex);
            UART0_SendString("\r\n");
            sharedBufferProducerIndex++;
            sharedBufferProducerIndex %= SHARED_BUFFER_SIZE;
            xSemaphoreGive(xCountingSemaphore);
        }
    }
}

void vConsumerTask(void *pvParameters)
{
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(1000);

    for (;;) {
        /* Block until the next release time. */
        vTaskDelay(xDelay);

        /* No need to check the index if there is data in the buffer the semaphore should be available */
        if (xSemaphoreTake(xCountingSemaphore, 0) == pdTRUE) {
            /* Data is available in the shared buffer. */
            UART0_SendString("Consumer task receives data ");
            UART0_SendInteger(sharedBuffer[sharedBufferConsumerIndex]);
            UART0_SendString(" from index ");
            UART0_SendInteger(sharedBufferConsumerIndex);
            UART0_SendString("\r\n");
            sharedBufferConsumerIndex++;
            sharedBufferConsumerIndex %= SHARED_BUFFER_SIZE;
        }
        else {
            /* No data is available. */
            UART0_SendString("No data is available in the buffer.\r\n");
        }
    }
}
/*-----------------------------------------------------------*/
