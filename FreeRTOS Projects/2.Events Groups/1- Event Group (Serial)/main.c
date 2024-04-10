/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "event_groups.h"

/* MCAL includes. */
#include "uart0.h"

/* Definitions for the event bits in the event group. */
#define mainFIRST_TASK_BIT ( 1UL << 0UL )  /* Event bit 0, which is set by a task. */
#define mainSECOND_TASK_BIT ( 1UL << 1UL ) /* Event bit 1, which is set by a task. */

EventGroupHandle_t xEventGroup;

/*
 * The HW setup function
 */
static void prvSetupHardware(void);


void vEventBitSettingTask(void *pvParameters);
void vEventBitReadingTask(void *pvParameters);

int main()
{
    prvSetupHardware();
    /* Before an event group can be used it must first be created. */
    xEventGroup = xEventGroupCreate();

    /* Create the task that sets event bits in the event group. */
    xTaskCreate(vEventBitSettingTask, "Bit Setter", 256, NULL, 1, NULL);

    /* Create the task that waits for event bits to get set in the event group. */
    xTaskCreate(vEventBitReadingTask, "Bit Reader", 256, NULL, 2, NULL);

    /* Start the scheduler so the created tasks start executing. */
    vTaskStartScheduler();
    /* The following line should never be reached. */
    for (;;);

}

static void prvSetupHardware(void)
{
    /* Place here any needed HW initialization such as GPIO, UART, etc.  */
    UART0_Init();

}

void vEventBitSettingTask(void *pvParameters)
{
    const TickType_t xDelay200ms = pdMS_TO_TICKS(200UL);
    for (;;)
    {
        /* Delay for a short while before starting the next loop. */
        vTaskDelay(xDelay200ms);

        /* Print out a message to say event bit 0 is about to be set by the task, then set event bit 0. */
        UART0_SendString("Bit setting task - about to set bit 0.\r\n");
        xEventGroupSetBits(xEventGroup, mainFIRST_TASK_BIT);

        /* Delay for a short while before setting the other bit. */
        vTaskDelay(xDelay200ms);

        /* Print out a message to say event bit 1 is about to be set by the task, then set event bit 1. */
        UART0_SendString("Bit setting task - about to set bit 1.\r\n");
        xEventGroupSetBits(xEventGroup, mainSECOND_TASK_BIT);
    }
}

void vEventBitReadingTask(void *pvParameters)
{
    EventBits_t xEventGroupValue;
    const EventBits_t xBitsToWaitFor = ( mainFIRST_TASK_BIT | mainSECOND_TASK_BIT);

    for (;;)
    {
        /* Block to wait for event bits to become set within the event group. */
        xEventGroupValue = xEventGroupWaitBits( xEventGroup,    /* The event group to read. */
                                                xBitsToWaitFor, /* Bits to test. */
                                                pdTRUE,         /* Clear bits on exit if the unblock condition is met. */
                                                pdFALSE,        /* Don't wait for all bits. */
                                                portMAX_DELAY); /* Don't time out. */
        /* Print a message for each bit that was set. */
        if ((xEventGroupValue & mainFIRST_TASK_BIT) != 0)
        {
            UART0_SendString("Bit reading task - Event bit 0 was set\r\n");
        }
        if ((xEventGroupValue & mainSECOND_TASK_BIT) != 0)
        {
            UART0_SendString("Bit reading task - Event bit 1 was set\r\n");
        }
    }
}

/*-----------------------------------------------------------*/
