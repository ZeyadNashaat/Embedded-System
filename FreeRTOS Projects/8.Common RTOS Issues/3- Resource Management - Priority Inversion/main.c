/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* MCAL includes. */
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
void vTaskLowPriority(void *pvParameters);
void vTaskMediumPriority(void *pvParameters);
void vTaskHighPriority(void *pvParameters);

xSemaphoreHandle xBinarySemaphore;
TaskHandle_t xvTaskMediumPriorityHandle;
TaskHandle_t xvTaskHighPriorityHandle;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create binary semaphore */
    xBinarySemaphore = xSemaphoreCreateBinary();

    /* Create Tasks here */
	xTaskCreate(vTaskLowPriority, "Task Low", 256, NULL, 1, NULL);
	xTaskCreate(vTaskMediumPriority, "Task Medium", 256, NULL, 2, &xvTaskMediumPriorityHandle);
    xTaskCreate(vTaskHighPriority, "Task High", 256, NULL, 3, &xvTaskHighPriorityHandle);

    /* When using the semaphore for resource management, it shall be initialized with an initial value of 1 */
    xSemaphoreGive(xBinarySemaphore);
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

void vTaskLowPriority(void *pvParameters)
{
    for (;;)
    {
        UART0_SendString("TaskLowPriority - running\r\n");
        if (xSemaphoreTake(xBinarySemaphore, portMAX_DELAY) == pdTRUE)
        {
            /* Access the shared peripheral (UART) */
            UART0_SendString("TaskLowPriority - Semaphore Acquired \r\n");

            /* Printing the priority of TaskLowPriority before activating TaskHighPriority */
            UART0_SendString("TaskLowPriority - Priority is ");
            UART0_SendInteger(uxTaskPriorityGet(NULL));
            UART0_SendString(" before \r\n");

            vTaskResume(xvTaskHighPriorityHandle);

            /* Printing the priority of TaskLowPriority after activating TaskHighPriority */
            UART0_SendString("TaskLowPriority - Priority is ");
            UART0_SendInteger(uxTaskPriorityGet(NULL));
            UART0_SendString(" after \r\n");
            vTaskResume(xvTaskMediumPriorityHandle);

            /* Release the peripheral */
            UART0_SendString("TaskLowPriority - Semaphore Released \r\n");
            xSemaphoreGive(xBinarySemaphore);
        }
    }
}

void vTaskMediumPriority(void *pvParameters)
{
    for (;;)
    {
        UART0_SendString("**** TaskMediumPriority - running ****\r\n");
        Delay_MS(15000); /* Simulate load */
        vTaskSuspend(NULL);
    }
}

void vTaskHighPriority(void *pvParameters)
{
    for (;;)
    {
        UART0_SendString("TaskHighPriority - running - Try getting the semaphore\r\n");

        /* Block until the next release time. */
        if (xSemaphoreTake(xBinarySemaphore, portMAX_DELAY) == pdTRUE)
        {
            /* Access the shared peripheral (UART) */
            UART0_SendString("TaskHighPriority - Semaphore Acquired\r\n");

            /* Release the peripheral */
            UART0_SendString("TaskHighPriority - Semaphore Released\r\n");
            xSemaphoreGive(xBinarySemaphore);
        }
        vTaskSuspend(NULL);
    }
}


/*-----------------------------------------------------------*/
