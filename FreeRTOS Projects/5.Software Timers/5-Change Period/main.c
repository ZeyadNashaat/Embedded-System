/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"

/* MCAL includes. */
#include "gpio.h"
#include "uart0.h"
#include "tm4c123gh6pm_registers.h"

/* Other includes */
#include <stdlib.h>

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS timers' callback */
void xRedLedTimerCallback(TimerHandle_t xTimer);

/* Timers Handles */
TimerHandle_t xRedLEDTimer;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create software timers */
    xRedLEDTimer = xTimerCreate("Red LED Timer", pdMS_TO_TICKS(2000), pdTRUE, 0, xRedLedTimerCallback);

    UART0_SendString("Red LED period is: 2000ms\r\n");

    /* Start the software timers */
    xTimerStart(xRedLEDTimer, 0);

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


void xRedLedTimerCallback(TimerHandle_t xTimer)
{
    uint32_t uiPeriod;
    /* Change red LED period when the timer expires */
    uiPeriod = rand() % 5000 + 1000; /* Period is between 1000ms and 5000ms */
    UART0_SendString("Red LED period is: ");
    UART0_SendInteger(uiPeriod);
    UART0_SendString("ms\r\n");
    xTimerChangePeriod(xTimer, pdMS_TO_TICKS(uiPeriod), 0);
    /* Toggle red LED */
    GPIO_RedLedToggle();
}



/*-----------------------------------------------------------*/
