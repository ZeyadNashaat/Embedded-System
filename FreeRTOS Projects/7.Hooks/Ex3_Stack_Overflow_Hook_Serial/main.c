/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"

/* MCAL includes. */
#include "uart0.h"
#include"std_types.h"

#define NUMBER_OF_ITERATIONS_PER_ONE_MILI_SECOND 369

void Delay_MS(unsigned long long n)
{
    volatile uint64 count = 0;
    while(count++ < (NUMBER_OF_ITERATIONS_PER_ONE_MILI_SECOND * n) );
}

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS tasks */
void vPeriodicTask1(void *pvParameters);
void vPeriodicTask2(void *pvParameters);
void vPeriodicTask3(void *pvParameters);

extern void vApplicationStackOverflowHook( TaskHandle_t xTask,char * pcTaskName );

int main(void)
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create Tasks here */
    xTaskCreate(vPeriodicTask1, "Task 1", 256, NULL, 1, NULL);
    xTaskCreate(vPeriodicTask2, "Task 2", 256, NULL, 2, NULL);
    xTaskCreate(vPeriodicTask3, "Task 3", 256, NULL, 1, NULL);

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

/* Stack Overflow Hook API */
void vApplicationStackOverflowHook( TaskHandle_t xTask,char * pcTaskName )
{
    UART0_SendString("Stack overflow has been occurred for: ");
    UART0_SendString((uint8*)pcTaskName);
    UART0_SendString("\r\n");

    /* enter infinite loop */
    for(;;);
}

void vPeriodicTask1(void *pvParameters)
{
    for(;;)
    {
        UART0_SendString("Task 1 is running\r\n");
        Delay_MS(1000);
    }
}

void vPeriodicTask2(void *pvParameters)
{
    uint16 index;
    volatile uint8 BigArray[1024];
    const TickType_t xDelay2000ms = pdMS_TO_TICKS( 2000UL );

    UART0_SendString("Task 2 is running\r\n");

    for(;;)
    {
        for(index=0;index<1024;index++)
        {
            BigArray[index] = 10;
        }

        /* Call vTaskDelay API places this task into the Blocked state for a fixed number of tick interrupts.
         * This will allow other tasks to be executed. */
        vTaskDelay( xDelay2000ms );
    }
}

void vPeriodicTask3(void *pvParameters)
{
    for(;;)
    {
        UART0_SendString("Task 3 is running\r\n");
        Delay_MS(1000);
    }
}

/*-----------------------------------------------------------*/
