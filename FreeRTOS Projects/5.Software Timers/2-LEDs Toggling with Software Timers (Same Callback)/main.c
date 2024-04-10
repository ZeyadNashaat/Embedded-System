/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"

/* MCAL includes. */
#include "gpio.h"
#include "uart0.h"
#include "tm4c123gh6pm_registers.h"

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS timers' callback */
void xLedTimerCallback(TimerHandle_t xTimer);

/* Timers Handles */
TimerHandle_t xGreenLEDTimer;
TimerHandle_t xRedLEDTimer;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create software timers */
    xGreenLEDTimer = xTimerCreate("Green LED Timer", pdMS_TO_TICKS(1000), pdTRUE, 0, xLedTimerCallback);
    xRedLEDTimer = xTimerCreate("Red LED Timer", pdMS_TO_TICKS(2000), pdFALSE, 0, xLedTimerCallback);

    /* Start the software timers */
    xTimerStart(xGreenLEDTimer, 0);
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

void xLedTimerCallback(TimerHandle_t xTimer)
{
    /* Toggle green LED state when the timer expires */
    if (xTimer == xGreenLEDTimer) {
        GPIO_GreenLedToggle();
    }
    else if (xTimer == xRedLEDTimer) {
        GPIO_RedLedToggle();
    }
}


/*-----------------------------------------------------------*/
