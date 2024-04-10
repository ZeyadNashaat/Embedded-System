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
void vDepositTask(void *pvParameters);
void vWithdrawTask(void *pvParameters);

/* FreeRTOS Mutexes */
xSemaphoreHandle xAccountMutex;

int64_t ulAccountBalance = 0;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create a Mutex */
    xAccountMutex = xSemaphoreCreateMutex();

    /* Create Tasks here */
	xTaskCreate(vDepositTask, "Deposit Task 1", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
    xTaskCreate(vDepositTask, "Deposit Task 2", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
    xTaskCreate(vWithdrawTask, "Withdraw Task", configMINIMAL_STACK_SIZE, NULL, 1, NULL);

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

void vDepositTask(void *pvParameters)
{
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(1000);
    uint32_t uiDepositAmount;

    for (;;) {
        /* Simulate some work */
        vTaskDelay(xDelay);
        /* Deposit a random amount of money (between 100 and 1000) */
        uiDepositAmount = rand() % 901 + 100;
        /* Acquire the account mutex */
        if (xSemaphoreTake(xAccountMutex, portMAX_DELAY) == pdTRUE) {
            /* Access the account balance */
            ulAccountBalance += uiDepositAmount;

            UART0_SendString("Amount to Deposit: ");
            UART0_SendInteger(uiDepositAmount);
            UART0_SendString("\r\n");

            UART0_SendString("Account Balance After Deposit: ");
            UART0_SendInteger(ulAccountBalance);
            UART0_SendString("\r\n");

            /* Release the account mutex */
            xSemaphoreGive(xAccountMutex);
        }
    }
}

void vWithdrawTask(void *pvParameters)
{
    /* Establish the task's period. */
    const TickType_t xDelay = pdMS_TO_TICKS(500);
    uint32_t uiWithdrawAmount;

    for (;;) {
        /* Simulate some work */
        vTaskDelay(xDelay);
        /* Withdraw a random amount of money (between 100 and 1000) */
        uiWithdrawAmount = rand() % 901 + 100;
        /* Acquire the account mutex */
        if (xSemaphoreTake(xAccountMutex, portMAX_DELAY) == pdTRUE) {
            /* Access the account balance */
            ulAccountBalance -= uiWithdrawAmount;

            UART0_SendString("Amount to Withdraw: ");
            UART0_SendInteger(uiWithdrawAmount);
            UART0_SendString("\r\n");

            UART0_SendString("Account Balance After Withdraw: ");
            UART0_SendInteger(ulAccountBalance);
            UART0_SendString("\r\n");

            /* Release the account mutex */
            xSemaphoreGive(xAccountMutex);
        }
    }
}

/*-----------------------------------------------------------*/
