/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"

/* MCAL includes. */
#include "uart0.h"

/* The HW setup function */
static void prvSetupHardware( void );

int main(void)
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

	/* Now all the tasks have been started - start the scheduler. */
	vTaskStartScheduler();
	
	/* Should never reach here!  If you do then there was not enough heap
	available for the idle task to be created. */
	for (;;);
	
}

static void prvSetupHardware( void )
{
    /* Place here any needed HW initialization such as GPIO, UART, etc.  */
    UART0_Init();
}

/* Tick Hook API */
void vApplicationTickHook(void)
{
    /* display tick value */
    UART0_SendData("tick = ");
    UART0_SendInteger(xTaskGetTickCount());
    UART0_SendData("\r\n");
}
/*-----------------------------------------------------------*/
