#include <stdlib.h>

/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "event_groups.h"

/* MCAL includes. */
#include "uart0.h"

/* Definitions for the event bits in the event group. */
#define mainFIRST_TASK_BIT  ( 1UL << 0UL ) /* Event bit 0, which is set by the first task. */
#define mainSECOND_TASK_BIT ( 1UL << 1UL ) /* Event bit 1, which is set by the second task. */
#define mainTHIRD_TASK_BIT  ( 1UL << 2UL ) /* Event bit 2, which is set by the third task. */

/* Declare the event group used to synchronize the three tasks. */
EventGroupHandle_t xEventGroup;

/*
 * The HW setup function
 */
static void prvSetupHardware(void);

/* Three instances of this task are created. */
static void vSyncingTask( void *pvParameters );

int main()
{
    prvSetupHardware();
    /* Before an event group can be used it must first be created. */
    xEventGroup = xEventGroupCreate();

    /* Create three instances of the task.  Each task is given a different name,
     which is later printed out to give a visual indication of which task is
     executing.  The event bit to use when the task reaches its synchronization
     point is passed into the task using the task parameter. */
    xTaskCreate(vSyncingTask, "Task 1", 256, (void*) mainFIRST_TASK_BIT, 1, NULL);
    xTaskCreate(vSyncingTask, "Task 2", 256, (void*) mainSECOND_TASK_BIT, 2,NULL);
    xTaskCreate(vSyncingTask, "Task 3", 256, (void*) mainTHIRD_TASK_BIT, 3, NULL);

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

static void vSyncingTask(void *pvParameters)
{
    const EventBits_t uxAllSyncBits = ( mainFIRST_TASK_BIT | mainSECOND_TASK_BIT | mainTHIRD_TASK_BIT);

    const TickType_t xMaxDelay = pdMS_TO_TICKS(4000UL);
    const TickType_t xMinDelay = pdMS_TO_TICKS(200UL);
    TickType_t xDelayTime;
    EventBits_t uxThisTasksSyncBit;

    /* Three instances of this task are created - each task uses a different
     event bit in the synchronization.  The event bit to use by this task
     instance is passed into the task using the task's parameter.  Store it in
     the uxThisTasksSyncBit variable. */
    uxThisTasksSyncBit = (EventBits_t) pvParameters;

    for (;;)
    {
        /* Simulate this task taking some time to perform an action by delaying
         for a random time.  This prevents all three instances of this
         task from reaching the synchronization point at the same time, and
         allows the example's behavior to be observed more easily. */
        xDelayTime = (rand() % xMaxDelay) + xMinDelay;
        vTaskDelay(xDelayTime);

        /* pcTaskGetTaskName() is an API function that returns the name
           assigned to the task when the task was created. */
        UART0_SendString((const uint8 *)pcTaskGetTaskName( NULL));
        UART0_SendString(" reached sync point \r\n");

        /* Wait for all the tasks to have reached their respective
         synchronization points. */
        xEventGroupSync( xEventGroup,
                        uxThisTasksSyncBit,
                        uxAllSyncBits,
                        portMAX_DELAY);

        /* As an indefinite delay was used the following line will only be
         reached after all the tasks reached their respective synchronization
         points. */
        UART0_SendString((const uint8 *)pcTaskGetTaskName( NULL));
        UART0_SendString(" exited sync point \r\n");
    }
}

/*-----------------------------------------------------------*/
