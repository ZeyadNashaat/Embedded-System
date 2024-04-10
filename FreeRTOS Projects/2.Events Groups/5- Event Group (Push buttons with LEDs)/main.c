/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "event_groups.h"

/* MCAL includes. */
#include "gpio.h"

/* Definitions for the event bits in the event group. */
#define mainSW1_PRESSED_BIT ( 1UL << 0UL )  /* SW1 event bit 0, which is set by button SW1 task. */
#define mainSW2_PRESSED_BIT ( 1UL << 1UL )  /* SW2 event bit 1, which is set by button SW2 task. */

EventGroupHandle_t xEventGroup;

/*
 * The HW setup function
 */
static void prvSetupHardware(void);

void vButtonSW1MonitorTask(void *pvParameters);
void vButtonSW2MonitorTask(void *pvParameters);
void vLEDsControlTask(void *pvParameters);

int main()
{
    prvSetupHardware();
    /* Before an event group can be used it must first be created. */
    xEventGroup = xEventGroupCreate();

    /* Create the task that monitor SW1 button and sets the event bit allocated for it in the event group. */
    xTaskCreate(vButtonSW1MonitorTask, "SW1 Task", 256, NULL, 1, NULL);

    /* Create the task that monitor SW2 button and sets the event bit allocated for it in the event group. */
    xTaskCreate(vButtonSW2MonitorTask, "SW2 Task", 256, NULL, 1, NULL);

    /* Create the task that waits for event bits to get set in the event group and then control the LEDs accordingly. */
    xTaskCreate(vLEDsControlTask, "LEDs Task", 256, NULL, 2, NULL);

    /* Start the scheduler so the created tasks start executing. */
    vTaskStartScheduler();
    /* The following line should never be reached. */
    for (;;);

}

static void prvSetupHardware(void)
{
    /* Place here any needed HW initialization such as GPIO, UART, etc.  */
    GPIO_BuiltinButtonsLedsInit();

}

void vButtonSW1MonitorTask(void *pvParameters)
{
    const TickType_t xDelay200ms = pdMS_TO_TICKS(200UL);
    for (;;)
    {
        /* Delay for a short while before checking button status again. */
        vTaskDelay(xDelay200ms);

        if(GPIO_SW1GetState() == PRESSED)
        {
            xEventGroupSetBits(xEventGroup, mainSW1_PRESSED_BIT);
        }
    }
}

void vButtonSW2MonitorTask(void *pvParameters)
{
    const TickType_t xDelay200ms = pdMS_TO_TICKS(200UL);
    for (;;)
    {
        /* Delay for a short while before checking button status again. */
        vTaskDelay(xDelay200ms);

        if(GPIO_SW2GetState() == PRESSED)
        {
            xEventGroupSetBits(xEventGroup, mainSW2_PRESSED_BIT);
        }
    }
}

void vLEDsControlTask(void *pvParameters)
{
    EventBits_t xEventGroupValue;
    const EventBits_t xBitsToWaitFor = ( mainSW1_PRESSED_BIT | mainSW2_PRESSED_BIT);

    for (;;)
    {
        /* Block to wait for event bits to become set within the event group. */
        xEventGroupValue = xEventGroupWaitBits( xEventGroup,     /* The event group to read. */
                                                xBitsToWaitFor,  /* Bits to test. */
                                                pdTRUE,          /* Clear bits on exit if the unblock condition is met. */
                                                pdFALSE,         /* Don't Wait for all bits. */
                                                pdMS_TO_TICKS(15000));  /* timeout of 15sec. */

        /* Check which events are set and take an action based on it. */
        if (xEventGroupValue & mainSW1_PRESSED_BIT)
        {
            GPIO_GreenLedToggle();
        }
        else if (xEventGroupValue & mainSW2_PRESSED_BIT)
        {
            GPIO_BlueLedToggle();
        }
        else
        {
            /* xTicksToWait ticks passed without either events are set */
            GPIO_RedLedToggle();
        }
    }
}

/*-----------------------------------------------------------*/
