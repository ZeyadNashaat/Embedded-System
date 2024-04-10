/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"

/* MCAL includes. */
#include "gpio.h"

#define NUMBER_OF_ITERATIONS_PER_ONE_MILI_SECOND 369

void Delay_MS(unsigned long long n)
{
    volatile unsigned long long count = 0;
    while(count++ < (NUMBER_OF_ITERATIONS_PER_ONE_MILI_SECOND * n) );
}

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS tasks */
void vPeriodicTask1(void *pvParameters);
void vPeriodicTask2(void *pvParameters);
void vPeriodicTask3(void *pvParameters);

int main(void)
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create Tasks here */
    xTaskCreate(vPeriodicTask1, /* Pointer to the function that implements the task. */
                "Task 1",       /* Text name for the task.  This is to facilitate debugging only. */
                256,            /* Stack depth - most small microcontrollers will use much less stack than this. */
                NULL,           /* We are not passing a task parameter in this example. */
                2,              /* This task will run at priority 2. */
                NULL);          /* We are not using the task handle. */

    xTaskCreate(vPeriodicTask2, "Task 2", 256, NULL, 1, NULL);
    xTaskCreate(vPeriodicTask3, "Task 3", 256, NULL, 1, NULL);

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

void vPeriodicTask1(void *pvParameters)
{
    const TickType_t xDelay5000ms = pdMS_TO_TICKS( 5000UL );
    for (;;)
    {
        GPIO_BlueLedOff();
        GPIO_GreenLedOff();
        GPIO_RedLedOn();
        Delay_MS(2000);
        GPIO_RedLedOff();

        /* Call vTaskDelay API places this task into the Blocked state for a fixed number of tick interrupts.
         * This will allow other tasks to be executed. */
        vTaskDelay( xDelay5000ms );
    }
}

void vPeriodicTask2(void *pvParameters)
{
    for (;;)
    {
        GPIO_GreenLedOff();
        GPIO_BlueLedOn();
        Delay_MS(1000);
        taskYIELD();
    }
}

void vPeriodicTask3(void *pvParameters)
{
    for (;;)
    {
        GPIO_BlueLedOff();
        GPIO_GreenLedOn();
        Delay_MS(1000);
        taskYIELD();
    }
}
/*-----------------------------------------------------------*/
