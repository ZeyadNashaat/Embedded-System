/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"

/* MCAL includes. */
#include "gpio.h"
#include "uart0.h"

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

/* Used to hold the handle of Task2 */
TaskHandle_t xTask2Handle;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create Tasks here */
	xTaskCreate(vPeriodicTask1, "Task 1", 256, NULL, 1,  NULL);
	xTaskCreate(vPeriodicTask2, "Task 2", 256, NULL, 2,  &xTask2Handle);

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
    UART0_Init();
}

void vPeriodicTask1(void *pvParameters)
{
    for (;;)
    {
        UART0_SendString("Task 1 is running at ");
        UART0_SendInteger(xTaskGetTickCount()/pdMS_TO_TICKS(1000)); /* Converting the current number of ticks to seconds */
        UART0_SendString(" sec\r\n");

        /* Apply some load */
        Delay_MS(3000);

        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}

void vPeriodicTask2(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    for (;;)
    {
        UART0_SendString("Task 2 is running at ");
        UART0_SendInteger(xTaskGetTickCount()/pdMS_TO_TICKS(1000)); /* Converting the current number of ticks to seconds */
        UART0_SendString(" sec\r\n");

        /* Apply some load */
        Delay_MS(3000);

        vTaskDelayUntil( &xLastWakeTime, pdMS_TO_TICKS( 5000 ) );
    }
}

/*-----------------------------------------------------------*/
