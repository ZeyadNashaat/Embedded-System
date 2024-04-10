/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* MCAL includes. */
#include "gpio.h"
#include "uart0.h"

/* Other includes */
#include <stdlib.h>

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS tasks */
void vTrafficLightTask(void *pvParameters);
void vPedestrianLightTask(void *pvParameters);

/* FreeRTOS Binary Semaphores */
xSemaphoreHandle xSemaphorePedestrianButton;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create a binary semaphore */
    xSemaphorePedestrianButton = xSemaphoreCreateBinary();

    /* Create Tasks here */
    xTaskCreate(vPedestrianLightTask, "Pedestrian Light Task", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
    xTaskCreate(vTrafficLightTask, "Traffic Light Task", configMINIMAL_STACK_SIZE, NULL, 2, NULL);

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

void vPedestrianLightTask(void *pvParameters) {
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(100);
    uint8_t ucButtonState;

    for (;;) {
        /* Delay to avoid reading the button state too frequently */
        vTaskDelay(xDelay);

        /* Read the button state */
        ucButtonState = GPIO_SW1GetState();

        if (PRESSED == ucButtonState) {
            /* Button is pressed */
            /* Perform the action to give the semaphore to the handler */
            xSemaphoreGive(xSemaphorePedestrianButton);
        }
    }
}

void vTrafficLightTask(void *pvParameters) {
    /* Establish the tasks' period. */
    const TickType_t xRedPeriod = pdMS_TO_TICKS(6000);
    const TickType_t xYellowPeriod = pdMS_TO_TICKS(2000);

    /* The light should be green initially */
    GPIO_GreenLedOn();

    for (;;) {
        /* Wait for xSemaphorePedestrianButton to be given by pedestrian task */
        if (xSemaphoreTake(xSemaphorePedestrianButton, portMAX_DELAY) == pdTRUE) {
            /* Perform some processing with the shared data */
            UART0_SendString("Please wait...\r\n");
            /* Turn red LED ON (Green + Red = Yellow) */
            GPIO_RedLedOn();
            /* Wait some time while the traffic light is yellow */
            vTaskDelay(xYellowPeriod);
            UART0_SendString("You can cross the road now\r\n");
            /* Turn green LED OFF (only red is now active) */
            GPIO_GreenLedOff();
            /* Wait some time while the traffic light is red to allow pedestrian to cross the street. */
            vTaskDelay(xRedPeriod);
            /* Turn red LED OFF and green LED ON to go back to regular state. */
            GPIO_RedLedOff();
            GPIO_GreenLedOn();
            /* Take the semaphore to clear button presses occurred while handling one button press. */
            xSemaphoreTake(xSemaphorePedestrianButton, 0);
        }
    }
}
/*-----------------------------------------------------------*/
