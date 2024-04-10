/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* MCAL includes. */
#include "gpio.h"

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS tasks */
void vRedLedTask(void *pvParameters);
void vGreenLedTask(void *pvParameters);

/* FreeRTOS Binary Semaphores */
xSemaphoreHandle xBinarySemaphore;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create a binary semaphore */
    xBinarySemaphore = xSemaphoreCreateBinary();

    /* Create Tasks here */
    xTaskCreate(vRedLedTask, "Red Task", 256, NULL, 1, NULL);
    xTaskCreate(vGreenLedTask, "Green Task", 256, NULL, 2, NULL);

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

void vRedLedTask(void *pvParameters)
{
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(2000);
    GPIO_RedLedToggle();

    for (;;) {
        /* Block until the next release time. */
        vTaskDelay(xDelay);
        GPIO_RedLedToggle();
        /* Synchronize with the green led task to toggle LEDs at the same time */
        xSemaphoreGive(xBinarySemaphore);
    }
}

void vGreenLedTask(void *pvParameters)
{
    for (;;) {
        /* Waits for synchronization with red led task using the binary semaphore. */
        /* Even thought this task has higher priority it will be blocked until the lower priority sync with it. */
        /* This task does not need a delay call since the delay in the red led task is enough for both of them. */
        if (xSemaphoreTake(xBinarySemaphore, portMAX_DELAY) == pdTRUE) {
            GPIO_GreenLedToggle();
        }
    }
}
/*-----------------------------------------------------------*/
