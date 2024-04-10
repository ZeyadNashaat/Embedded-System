/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* MCAL includes. */
#include "gpio.h"
#include "uart0.h"
#include "tm4c123gh6pm_registers.h"

#define NUM_RESOURCES 3

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS tasks */
void vResourceTask(void *pvParameters);

/* FreeRTOS Counting Semaphores */
xSemaphoreHandle xCountingSemaphore;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    uint32 uiI;
    prvSetupHardware();

    /* Create counting semaphore */
    xCountingSemaphore = xSemaphoreCreateCounting(NUM_RESOURCES, NUM_RESOURCES);

    /* Create Tasks here */
    for (uiI = 1; uiI <= 2 * NUM_RESOURCES; uiI++) {
        xTaskCreate(vResourceTask, "Resource Task", configMINIMAL_STACK_SIZE, (void *)uiI, uiI, NULL);
    }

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

void vResourceTask(void *pvParameters)
{
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(1000);
    const uint32 uiTaskId = (uint32)pvParameters;
    const TickType_t xTaskPeriod = pdMS_TO_TICKS(100 * uiTaskId);

    for (;;) {
        vTaskDelay(xTaskPeriod);

        /* Try to acquire the semaphore. */
        if (xSemaphoreTake(xCountingSemaphore, 0) == pdTRUE) {
            /* Simulate busy wait. */
            vTaskDelay(xDelay);

            UART0_SendString("Task ");
            UART0_SendInteger(uiTaskId);
            UART0_SendString(" succeed in acquiring the resource.\r\n");

            /* Release the semaphore. */
            xSemaphoreGive(xCountingSemaphore);
        }
        else {
            /* Simulate busy wait. */
            vTaskDelay(xDelay);

            UART0_SendString("Task ");
            UART0_SendInteger(uiTaskId);
            UART0_SendString(" failed in acquiring the resource.\r\n");
        }
    }
}

/*-----------------------------------------------------------*/
