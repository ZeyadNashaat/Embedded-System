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
    xTaskCreate(vTask2, "Task 2", 256, NULL, 2, NULL);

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
    const TickType_t xDelay = pdMS_TO_TICKS(600);

    for (;;) {
        /* Task 1 acquires the MUTEX immediately. */
        if (xSemaphoreTake(xMutex, pdMS_TO_TICKS(500)) == pdTRUE) {
            UART0_SendString("Task 1 succeeded in acquiring the mutex\r\n");
            /* Simulate some work while acquiring the MUTEX */
            vTaskDelay(xDelay);

            /* Release the mutex */
            xSemaphoreGive(xMutex);
        }
        else {
            UART0_SendString("Task 1 failed in acquiring the mutex\r\n");
        }
    }
}

void vTask2(void *pvParameters)
{
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(600);

    for (;;) {
        /* Waits before aqcuiring the MUTEX. */
        vTaskDelay(xDelay);
        /* Trying to acquire the MUTEX with a maximum delay of 500ms which is less than the time task 1 acquires the mutex. */
        if (xSemaphoreTake(xMutex, pdMS_TO_TICKS(500)) == pdTRUE) {
            UART0_SendString("Task 2 succeeded in acquiring the mutex\r\n");

            /* Release the mutex */
            xSemaphoreGive(xMutex);
        }
        else {
            UART0_SendString("Task 2 failed in acquiring the mutex\r\n");
        }
    }
}
/*-----------------------------------------------------------*/
