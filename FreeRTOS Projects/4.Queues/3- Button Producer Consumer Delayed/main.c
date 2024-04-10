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

#define NUMBER_OF_ITERATIONS_PER_ONE_MILI_SECOND 369

void Delay_MS(unsigned long long n)
{
    volatile unsigned long long count = 0;
    while(count++ < (NUMBER_OF_ITERATIONS_PER_ONE_MILI_SECOND * n) );
}

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS tasks */
void vButtonTask(void *pvParameters);
void vButtonHandlerTask(void *pvParameters);

/* FreeRTOS Queues */
QueueHandle_t xQueue;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create a queue */
    xQueue = xQueueCreate(10, sizeof(uint32));

    /* Create Tasks here */
    xTaskCreate(vButtonTask, "Button Task", 256, NULL, 1, NULL);
    xTaskCreate(vButtonHandlerTask, "Button Handler Task", 256, NULL, 1, NULL);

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
    uint32_t ucNumberPressed;

    for (;;) {
        /* Delay to avoid reading the button state too frequently */
        vTaskDelay(xDelay);
        /* Read the button state (0 for pressed, 1 for released) */
        ucButtonState = GPIO_SW1GetState();

        if (ucButtonState == PRESSED) {
            /* Button is pressed */
            /* Send data (number to send) */
            ucNumberPressed = rand() % 10;
            xQueueSend(xQueue, &ucNumberPressed, portMAX_DELAY);
        }
    }
}

void vButtonHandlerTask(void *pvParameters)
{
    uint32_t ucNumberPressed;

    for (;;) {
        if (xQueueReceive(xQueue, &ucNumberPressed, portMAX_DELAY) == pdTRUE) {
            UART0_SendInteger(ucNumberPressed);
            /* Simulate some work */
            /* Despite the fact this task is delayed it never misses handling any button press. */
            Delay_MS(1000);
        }
    }
}
/*-----------------------------------------------------------*/
