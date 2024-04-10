/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* MCAL includes. */
#include "gpio.h"
#include "uart0.h"
#include "tm4c123gh6pm_registers.h"
#define NUMBER_OF_ITERATIONS_PER_ONE_MILI_SECOND 369

void Delay_MS(unsigned long long n)
{
    volatile unsigned long long count = 0;
    while(count++ < (NUMBER_OF_ITERATIONS_PER_ONE_MILI_SECOND * n) );
}

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS tasks */
void vButtonTask(void *pvParameters);
void vButtonHandlerTask(void *pvParameters);

/* FreeRTOS Counting Semaphores */
xSemaphoreHandle xCountingSemaphore;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create counting semaphore */
    xCountingSemaphore = xSemaphoreCreateCounting(10, 0);

    /* Create Tasks here */
    xTaskCreate(vButtonTask, "Button Task", 256, NULL, 1, NULL);
    xTaskCreate(vButtonHandlerTask, "Button Handler Task", 256, NULL, 1, NULL);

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

void vButtonTask(void *pvParameters)
{
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(150);
    uint8_t ucButtonState;

    for (;;) {
        /* Delay to avoid reading the button state too frequently */
        vTaskDelay(xDelay);
        /* Read the button state (0 for pressed, 1 for released) */
        ucButtonState = GPIO_SW1GetState();

        if (ucButtonState == PRESSED) {
            /* Button is pressed */
            /* Perform the action to give the semaphore to the handler */
            xSemaphoreGive(xCountingSemaphore);
        }
    }
}

void vButtonHandlerTask(void *pvParameters)
{
    for (;;) {
        /* Blocked until the button is pressed. */
        if (xSemaphoreTake(xCountingSemaphore, portMAX_DELAY) == pdTRUE) {
            UART0_SendString("1");
            /* Simulate a some work */
            /* Despite the fact this task is delayed it never misses handling any button press. */
            Delay_MS(1000);
        }
    }
}
/*-----------------------------------------------------------*/
