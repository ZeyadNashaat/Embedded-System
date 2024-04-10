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
void vSenderTask(void *pvParameters);
void vReceiverTask(void *pvParameters);

/* FreeRTOS Queues */
QueueHandle_t xQueue;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create a queue capable of containing 5 uint32 values. */
    xQueue = xQueueCreate(5, sizeof(uint32));

    /* Create Tasks here */
    xTaskCreate(vSenderTask, "Sender Task", 256, NULL, 1, NULL);
    xTaskCreate(vReceiverTask, "Receiver Task", 256, NULL, 1, NULL);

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

void vSenderTask(void *pvParameters)
{
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(1000);
    uint32 ulValueToSend = 0;

    for (;;) {
        /* Block until the next release time. */
        vTaskDelay(xDelay);
        /* Send data */
        xQueueSend(xQueue, &ulValueToSend, portMAX_DELAY);
        ulValueToSend++;
    }
}

void vReceiverTask(void *pvParameters)
{
    uint32 ulReceivedValue = 0;

    for (;;) {
        /* Block until the next release time. */
        if (xQueueReceive(xQueue, &ulReceivedValue, portMAX_DELAY) == pdTRUE) {
            UART0_SendString("Received: ");
            UART0_SendInteger(ulReceivedValue);
            UART0_SendString("\r\n");
        }
    }
}
/*-----------------------------------------------------------*/
