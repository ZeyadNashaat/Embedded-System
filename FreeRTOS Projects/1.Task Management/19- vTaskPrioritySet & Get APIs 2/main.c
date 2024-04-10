/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"

/* MCAL includes. */
#include "uart0.h"

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS tasks */
void vTask1(void *pvParameters);
void vTask2(void *pvParameters);

/* Used to hold the handle of Task1 */
TaskHandle_t xTask1Handle;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create Tasks here */

	xTaskCreate(vTask1, "Task 1", 256, NULL, 1,  &xTask1Handle);
	xTaskCreate(vTask2, "Task 2", 256, NULL, 2, NULL);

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

void vTask1(void *pvParameters)
{

    /* Query the priority at which this task is running - passing in NULL means
       "return its own priority". */
    UBaseType_t uxPriority = uxTaskPriorityGet( NULL);

    for (;;)
    {
        /* For this task to reach this point Task2 must have already run and
         set the priority of this task higher than its own. */

        UART0_SendString("Task1 is running\r\n");

        /* Setting the Task1 priority back down to its original value.
         Passing in NULL as the task handle means "change our own priority".
         Setting the priority below that of Task2 will cause Task2 to
         immediately start running again. */
        vTaskPrioritySet( NULL, (uxPriority - 2));
    }
}

void vTask2(void *pvParameters)
{
    /* Query the priority at which this task is running - passing in NULL means
       "return its own priority". */
    UBaseType_t uxPriority = uxTaskPriorityGet( NULL );

    for (;;)
    {
        UART0_SendString("Task2 is running\r\n");

        /* Setting the Task1 priority above the Task2 priority will cause
         Task1 to immediately start running (as then Task1 will have the higher
         priority of the two created tasks) */
        vTaskPrioritySet(xTask1Handle, (uxPriority + 1));

        /* Task2 will only run when it has a priority higher than Task1.
         Therefore, for this task to reach this point Task1 must already have
         executed and set its priority back down to 1. */
    }
}

/*-----------------------------------------------------------*/
