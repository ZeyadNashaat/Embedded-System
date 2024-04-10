/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "timers.h"

/* MCAL includes. */
#include "gpio.h"
#include "uart0.h"
#include "tm4c123gh6pm_registers.h"

/* Other includes */
#include <stdlib.h>

/* MACRO definitions */
#define NUMBER_OF_ITERATIONS_PER_ONE_MILI_SECOND 369

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS tasks */
void vLoadTask(void *pvParameters);

/* FreeRTOS timers' callback */
void xTimeoutTimerCallback(TimerHandle_t xTimer);

/* Timers Handles */
TimerHandle_t xTimeoutTimer;

xSemaphoreHandle xBinarySemaphore;

TaskHandle_t xLoadTaskHandle;

void Delay_MS(unsigned long long n)
{
    volatile unsigned long long count = 0;
    while(count++ < (NUMBER_OF_ITERATIONS_PER_ONE_MILI_SECOND * n) );
}

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create a binary semaphore */
    xBinarySemaphore = xSemaphoreCreateBinary();

    /* Create a timeout timer */
    xTimeoutTimer = xTimerCreate("Timeout Timer", pdMS_TO_TICKS(2000), pdFALSE, 0, xTimeoutTimerCallback);

    /* Create Tasks here */
    xTaskCreate(vLoadTask, "Load Task", 256, NULL, 1, &xLoadTaskHandle);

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

void vLoadTask(void *pvParameters)
{
    uint32_t uiLoadInMS;

    for (;;) {
        /* Start the timeout timer that acts as a watchdog timer */
        xTimerReset(xTimeoutTimer, 0);
        uiLoadInMS = rand() % 2000 + 1000; /* Load is between 1000ms and 3000ms */
        UART0_SendString("Task load is: ");
        UART0_SendInteger(uiLoadInMS);
        UART0_SendString("\r\n");
        Delay_MS(uiLoadInMS);
    }
}

void xTimeoutTimerCallback(TimerHandle_t xTimer)
{
    /* Task took more than configured */
    UART0_SendString("Task violates its timing requirements.\r\n");
    /* Restart the task as a corrective action */
    vTaskDelete(xLoadTaskHandle);
    xTaskCreate(vLoadTask, "Load Task", 256, NULL, 1, &xLoadTaskHandle);
}

/*-----------------------------------------------------------*/
