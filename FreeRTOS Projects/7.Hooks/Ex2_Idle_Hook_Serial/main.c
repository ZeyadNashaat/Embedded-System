/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"

/* MCAL includes. */
#include "uart0.h"

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS tasks */
void vPeriodicTask1(void *pvParameters);
void vPeriodicTask2(void *pvParameters);

int main(void)
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create Tasks here */
    xTaskCreate(vPeriodicTask1, "Task 1", 256, NULL, 2, NULL);
    xTaskCreate(vPeriodicTask2, "Task 2", 256, NULL, 1, NULL);


    /* Now all the tasks have been started - start the scheduler. */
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

/* Idle Hook API */
void vApplicationIdleHook(void)
{
    UART0_SendString("Idle Hook!\r\n");
}

void vPeriodicTask1(void *pvParameters)
{
    const TickType_t xDelay1000ms = pdMS_TO_TICKS( 1000UL );
    for (;;)
    {
        UART0_SendString("Task 1 is running\r\n");
        /* Call vTaskDelay API places this task into the Blocked state for a fixed number of tick interrupts.
         * This will allow other tasks to be executed. */
        vTaskDelay( xDelay1000ms );
    }
}

void vPeriodicTask2(void *pvParameters)
{
    const TickType_t xDelay500ms = pdMS_TO_TICKS( 500UL );
    for (;;)
    {
        UART0_SendString("Task 2 is running\r\n");
        /* Call vTaskDelay API places this task into the Blocked state for a fixed number of tick interrupts.
         * This will allow other tasks to be executed. */
        vTaskDelay( xDelay500ms );
    }
}

/*-----------------------------------------------------------*/
