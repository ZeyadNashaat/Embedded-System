/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

#include "gpio.h"
#include "tm4c123gh6pm_registers.h"

xSemaphoreHandle xBinarySemaphore1;
xSemaphoreHandle xBinarySemaphore2;

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS tasks */
void vRedLedTask(void *pvParameters);

int main(void)
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create two binary semaphores */
    xBinarySemaphore1 = xSemaphoreCreateBinary();
    xBinarySemaphore2 = xSemaphoreCreateBinary();

    /* Create Tasks here */
    xTaskCreate(vRedLedTask, "Red Task", 256, NULL, 1, NULL);

    /* Now all the tasks have been started - start the scheduler */
    vTaskStartScheduler();

    /* Should never reach here!  If you do then there was not enough heap
	available for the idle task to be created. */
    for (;;);

}

static void prvSetupHardware( void )
{
    GPIO_BuiltinButtonsLedsInit();
    GPIO_SW1EdgeTriggeredInterruptInit();
    GPIO_SW2EdgeTriggeredInterruptInit();
}

void vRedLedTask(void *pvParameters)
{
    for (;;) {
        /* Waits for synchronization with PF4 & PF0 edge triggered interrupt using the binary semaphore. */
        /* This task will be blocked until both PF0 & PF4 edge triggered interrupt happened. */
        /* This task does not need a delay call since it is waiting for edge triggered interrupt */
        if ((xSemaphoreTake(xBinarySemaphore1, portMAX_DELAY) == pdTRUE) && (xSemaphoreTake(xBinarySemaphore2, portMAX_DELAY) == pdTRUE))
        {
            GPIO_RedLedToggle();
        }
    }
}

void GPIOPortF_Handler(void)
{
    BaseType_t pxHigherPriorityTaskWoken = pdFALSE;
    if(GPIO_PORTF_RIS_REG & (1<<4))
    {
        /* Synchronize with the red led task to toggle it each edge triggered interrupt */
        xSemaphoreGiveFromISR(xBinarySemaphore1, &pxHigherPriorityTaskWoken);
        /* Clear Trigger flag for PF4 (Interrupt Flag) */
        GPIO_PORTF_ICR_REG   |= (1<<4);
    }
    else if(GPIO_PORTF_RIS_REG & (1<<0))
    {
        /* Synchronize with the red led task to toggle it each edge triggered interrupt */
        xSemaphoreGiveFromISR(xBinarySemaphore2, &pxHigherPriorityTaskWoken);
        /* Clear Trigger flag for PF0 (Interrupt Flag) */
        GPIO_PORTF_ICR_REG   |= (1<<0);
    }
}

