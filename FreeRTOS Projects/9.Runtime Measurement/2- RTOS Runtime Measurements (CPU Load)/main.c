/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"

/* MCAL includes. */
#include "uart0.h"
#include "GPTM.h"

#define RUNTIME_MEASUREMENTS_TASK_PERIODICITY (1000U)
#define LOAD1_TASK_PERIODICITY                (100U)
#define LOAD2_TASK_PERIODICITY                (50U)

#define LOAD1_TASK_EXECUTION_TIME             (50U)
#define LOAD2_TASK_EXECUTION_TIME             (10U)

#define NUMBER_OF_ITERATIONS_PER_ONE_MILI_SECOND 369

void Delay_MS(unsigned long long n)
{
    volatile unsigned long long count = 0;
    while(count++ < (NUMBER_OF_ITERATIONS_PER_ONE_MILI_SECOND * n) );
}

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS tasks */
void vRunTimeMeasurementsTask(void *pvParameters);
void vLoad1Task(void *pvParameters);
void vLoad2Task(void *pvParameters);

uint32 ullTasksOutTime[4];
uint32 ullTasksInTime[4];
uint32 ullTasksTotalTime[4];

/* Used to hold the handle of tasks */
TaskHandle_t xTask0Handle;
TaskHandle_t xTask1Handle;
TaskHandle_t xTask2Handle;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create Tasks here */
    xTaskCreate(vRunTimeMeasurementsTask, "Run time", 256, NULL, 1, &xTask0Handle);
    xTaskCreate(vLoad1Task, "Load 1", 256, NULL, 2, &xTask1Handle);
    xTaskCreate(vLoad2Task, "Load 2", 256, NULL, 3, &xTask2Handle);

    vTaskSetApplicationTaskTag( xTask0Handle, ( void * ) 1 );
    vTaskSetApplicationTaskTag( xTask1Handle, ( void * ) 2 );
    vTaskSetApplicationTaskTag( xTask2Handle, ( void * ) 3 );

	/* Now all the tasks have been started - start the scheduler.

	NOTE : Tasks run in system mode and the scheduler runs in Supervisor mode.
	The processor MUST be in supervisor mode when vTaskStartScheduler is 
	called.  The demo applications included in the FreeRTOS.org download switch
	to supervisor mode prior to main being called.  If you are not using one of
	these demo application projects then ensure Supervisor mode is used here. */ 
	vTaskStartScheduler();
	
	/* Should never reach here!  If you do then there was not enough heap
	available for the idle task to be created. */
	for (;;);
	
}


static void prvSetupHardware( void )
{
	/* Place here any needed HW initialization such as GPIO, UART, etc.  */
    UART0_Init();
    GPTM_WTimer0Init();
}

void vRunTimeMeasurementsTask(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    for (;;)
    {
        uint8 ucCounter, ucCPU_Load;
        uint32 ullTotalTasksTime = 0;
        vTaskDelayUntil(&xLastWakeTime, RUNTIME_MEASUREMENTS_TASK_PERIODICITY);
        for(ucCounter = 1; ucCounter < 4; ucCounter++)
        {
            ullTotalTasksTime += ullTasksTotalTime[ucCounter];
        }
        ucCPU_Load = (ullTotalTasksTime * 100) /  GPTM_WTimer0Read();

        taskENTER_CRITICAL();
        UART0_SendString("CPU Load is ");
        UART0_SendInteger(ucCPU_Load);
        UART0_SendString("% \r\n");
        taskEXIT_CRITICAL();
    }
}

void vLoad1Task(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    for (;;)
    {
        Delay_MS(LOAD1_TASK_EXECUTION_TIME);

        vTaskDelayUntil(&xLastWakeTime, LOAD1_TASK_PERIODICITY);
    }

}

void vLoad2Task(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    for (;;)
    {
        Delay_MS(LOAD2_TASK_EXECUTION_TIME);

        vTaskDelayUntil(&xLastWakeTime, LOAD2_TASK_PERIODICITY);
    }

}

/*-----------------------------------------------------------*/
