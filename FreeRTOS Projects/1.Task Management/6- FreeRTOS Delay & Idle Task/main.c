/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"

/* MCAL includes. */
#include "gpio.h"

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS tasks */
void vPeriodicGreenLedTask(void *pvParameters);
void vPeriodicRedLedTask(void *pvParameters);

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create Tasks here */
    xTaskCreate(vPeriodicGreenLedTask, "Task 1", 256, NULL, 2, NULL);
    xTaskCreate(vPeriodicRedLedTask, "Task 2", 256, NULL, 1, NULL);

    /* Now all the tasks have been started - start the scheduler.

    NOTE : Tasks run in system mode and the scheduler runs in Supervisor mode.
    The processor MUST be in supervisor mode when vTaskStartScheduler is
    called.  The demo applications included in the FreeRTOS.org download switch
    to supervisor mode prior to main being called.  If you are not using one of
    these demo application projects then ensure Supervisor mode is used here. */
    vTaskStartScheduler();

    /* Should never reach here!  If you do then there was not enough heap
    available for the idle task to be created. */
    for (;;);

}


static void prvSetupHardware( void )
{
    /* Place here any needed HW initialization such as GPIO, UART, etc.  */
    GPIO_BuiltinButtonsLedsInit();
}

void vPeriodicGreenLedTask(void *pvParameters)
{
    const TickType_t xDelay1000ms = pdMS_TO_TICKS( 1000UL );
    for (;;)
    {
        vTaskDelay( xDelay1000ms );
        GPIO_GreenLedToggle();
    }
}

void vPeriodicRedLedTask(void *pvParameters)
{
    const TickType_t xDelay1000ms = pdMS_TO_TICKS( 1000UL );
    for (;;)
    {
        GPIO_RedLedToggle();
        vTaskDelay( xDelay1000ms );
    }
}
/*-----------------------------------------------------------*/
