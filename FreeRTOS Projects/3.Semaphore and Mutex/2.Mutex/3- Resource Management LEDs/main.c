/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* MCAL includes. */
#include "gpio.h"
#include "uart0.h"

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS tasks */
void vTask1(void *pvParameters);
void vTask2(void *pvParameters);

/* FreeRTOS Mutexes */
xSemaphoreHandle xMutex;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create a Mutex */
    xMutex = xSemaphoreCreateMutex();

    /* Create Tasks here */
	xTaskCreate(vTask1, "Task 1", 256, NULL, 1, NULL);
    xTaskCreate(vTask2, "Task 2", 256, NULL, 1, NULL);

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

void vTask1(void *pvParameters)
{
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(1000);

    for (;;) {
        /* Block until the next release time. */
        vTaskDelay(xDelay);
        if (xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE) {
            /* Access the shared peripheral (LEDs) */
            GPIO_RedLedOn();
            vTaskDelay(xDelay);
            /* Red + Blue = Purple */
            GPIO_BlueLedOn();
            vTaskDelay(xDelay);
            GPIO_RedLedOff();
            GPIO_BlueLedOff();

            /* Release the peripheral */
            xSemaphoreGive(xMutex);
        }
    }
}

void vTask2(void *pvParameters)
{
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(1000);

    for (;;) {
        /* Block until the next release time. */
        vTaskDelay(xDelay);
        if (xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE) {
            /* Access the shared peripheral (LEDs) */
            GPIO_GreenLedOn();
            vTaskDelay(xDelay);
            /* Green + Red = Yellow */
            GPIO_RedLedOn();
            vTaskDelay(xDelay);
            GPIO_RedLedOff();
            GPIO_GreenLedOff();

            /* Release the peripheral */
            xSemaphoreGive(xMutex);
        }
    }
}
/*-----------------------------------------------------------*/
