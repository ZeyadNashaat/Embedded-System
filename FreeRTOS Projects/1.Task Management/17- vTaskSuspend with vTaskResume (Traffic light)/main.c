/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"

/* MCAL includes. */
#include "uart0.h"
#include "gpio.h"

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS tasks */
void vSyncTask(void *pvParameters);
void vGreenLedTask(void *pvParameters);
void vRedLedTask(void *pvParameters);

/* Used to hold the handle of tasks */
TaskHandle_t xGreenLedTaskHandle;
TaskHandle_t xRedLedTaskHandle;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create Tasks here */

    /* This time we want to obtain a handle for each task so pass in the address
       of the xTaskHandle variables. */
	xTaskCreate(vSyncTask, "Sync Task", 256, NULL, 1,  NULL);
	xTaskCreate(vGreenLedTask, "Green Led Task", 256, NULL, 2,  &xGreenLedTaskHandle);
	xTaskCreate(vRedLedTask, "Red Led Task", 256, NULL, 3,  &xRedLedTaskHandle);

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
    GPIO_BuiltinButtonsLedsInit();
}

void vSyncTask(void *pvParameters)
{
    for (;;)
    {
        UART0_SendString("SyncTask is running\r\n");

        vTaskDelay(pdMS_TO_TICKS(2000));
        UART0_SendString("SyncTask Resuming GreenLedTask\r\n");
        vTaskResume(xGreenLedTaskHandle);

        vTaskDelay(pdMS_TO_TICKS(2000));
        UART0_SendString("SyncTask Resuming RedLedTask\r\n");
        vTaskResume(xRedLedTaskHandle);
    }
}

void vGreenLedTask(void *pvParameters)
{
    for (;;)
    {
        vTaskSuspend(NULL);

        UART0_SendString("GreenLedTask is running\r\n");
        GPIO_GreenLedToggle();
    }
}

void vRedLedTask(void *pvParameters)
{
    for (;;)
    {
        vTaskSuspend(NULL);

        UART0_SendString("RedLedTask is running\r\n");
        GPIO_RedLedToggle();
    }
}

/*-----------------------------------------------------------*/
