 /******************************************************************************
 *
 * Module: Port
 *
 * File Name: Port.c
 *
 * Description: Source file for TM4C123GH6PM Microcontroller - Port Driver
 *
 * Author: Zeyad Mohamed
 ******************************************************************************/

#include "Port.h"
#include "Port_Regs.h"

#if (PORT_DEV_ERROR_DETECT==STD_ON)

#include "Det.h"
/* AUTOSAR Version checking between Det and Port Modules */
#if ((DET_AR_MAJOR_VERSION != PORT_AR_RELEASE_MAJOR_VERSION)\
 || (DET_AR_MINOR_VERSION != PORT_AR_RELEASE_MINOR_VERSION)\
 || (DET_AR_PATCH_VERSION != PORT_AR_RELEASE_PATCH_VERSION))
  #error "The AR version of Det.h does not match the expected version"
#endif

#endif

/*Global Variables used by source file*/
STATIC uint8 Port_Status = PORT_NOT_INITIALIZED;
STATIC const Port_ConfigPin* Port_Pins=NULL_PTR;
/************************************************************************************
* Service Name: Port_Init
* Service ID[hex]: 0x00
* Sync/Async: Synchronous
* Reentrancy: Non Reentrant
* Parameters (in): ConfigPtr - Pointer to configuration set.
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description: Initializes the Port Driver module
************************************************************************************/
void Port_Init(const Port_ConfigType* ConfigPtr)
{
    /*DET errors checking*/
#if (PORT_DEV_ERROR_DETECT==STD_ON)
    if (NULL_PTR==ConfigPtr)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_INIT_SID, PORT_E_PARAM_CONFIG);
    }
    else
#endif
    {
        /*Main Function body*/

        /*Assign the configuration array for pins to global pointer to be used by whole driver API*/
        Port_Pins=ConfigPtr->Pins;

        Port_PinType index;
        /*Loop on whole pins of the MCU to initialize them*/
        for (index=0; index<PORT_CONFIGURED_PINS; index++)
        {

            /*Pointer to hold the base address of the pin*/
            volatile uint32* PortGpio_Ptr=NULL_PTR;
            uint8 Pin_mode=0;
            /*Checking on the suitable port for the pin*/
            switch(Port_Pins[index].Port_ID)
            {
            case PORT_PORTA:
                PortGpio_Ptr=(volatile uint32*)GPIO_PORTA_BASE_ADDRESS;
                break;
            case PORT_PORTB:
                PortGpio_Ptr=(volatile uint32*)GPIO_PORTB_BASE_ADDRESS;
                break;
            case PORT_PORTC:
                PortGpio_Ptr=(volatile uint32*)GPIO_PORTC_BASE_ADDRESS;
                break;
            case PORT_PORTD:
                PortGpio_Ptr=(volatile uint32*)GPIO_PORTD_BASE_ADDRESS;
                break;
            case PORT_PORTE:
                PortGpio_Ptr=(volatile uint32*)GPIO_PORTE_BASE_ADDRESS;
                break;
            case PORT_PORTF:
                PortGpio_Ptr=(volatile uint32*)GPIO_PORTF_BASE_ADDRESS;
                break;
            }

            /*Port A pins*/
            if (Port_Pins[index].Port_ID==PORT_PORTA && Port_Pins[index].Pin_ID==PORT_PIN_0)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_UART_A:
                    Pin_mode=1;
                    break;
                case PORT_PIN_MODE_CAN:
                    Pin_mode=8;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }

            else if (Port_Pins[index].Port_ID==PORT_PORTA && Port_Pins[index].Pin_ID==PORT_PIN_1)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_UART_A:
                    Pin_mode=1;
                    break;
                case PORT_PIN_MODE_CAN:
                    Pin_mode=8;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTA && Port_Pins[index].Pin_ID==PORT_PIN_2)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_SPI_A:
                    Pin_mode=2;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTA && Port_Pins[index].Pin_ID==PORT_PIN_3)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_SPI_A:
                    Pin_mode=2;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTA && Port_Pins[index].Pin_ID==PORT_PIN_4)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_SPI_A:
                    Pin_mode=2;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTA && Port_Pins[index].Pin_ID==PORT_PIN_5)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_SPI_A:
                    Pin_mode=2;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTA && Port_Pins[index].Pin_ID==PORT_PIN_6)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_I2C :
                    Pin_mode=3;
                    break;
                case PORT_PIN_MODE_PWM_A:
                    Pin_mode=5;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTA && Port_Pins[index].Pin_ID==PORT_PIN_7)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_I2C :
                    Pin_mode=3;
                    break;
                case PORT_PIN_MODE_PWM_A:
                    Pin_mode=5;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }

            else if (Port_Pins[index].Port_ID==PORT_PORTB && Port_Pins[index].Pin_ID==PORT_PIN_0)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_UART_A:
                    Pin_mode=1;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }

            else if (Port_Pins[index].Port_ID==PORT_PORTB && Port_Pins[index].Pin_ID==PORT_PIN_1)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_UART_A:
                    Pin_mode=1;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTB && Port_Pins[index].Pin_ID==PORT_PIN_2)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_I2C:
                    Pin_mode=3;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTB && Port_Pins[index].Pin_ID==PORT_PIN_3)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_I2C:
                    Pin_mode=3;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTB && Port_Pins[index].Pin_ID==PORT_PIN_4)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_SPI_A:
                    Pin_mode=2;
                    break;
                case PORT_PIN_MODE_PWM_A:
                    Pin_mode=4;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                case PORT_PIN_MODE_CAN:
                    Pin_mode=8;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTB && Port_Pins[index].Pin_ID==PORT_PIN_5)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_SPI_A:
                    Pin_mode=2;
                    break;
                case PORT_PIN_MODE_PWM_A:
                    Pin_mode=4;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                case PORT_PIN_MODE_CAN:
                    Pin_mode=8;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTB && Port_Pins[index].Pin_ID==PORT_PIN_6)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_SPI_A:
                    Pin_mode=2;
                    break;
                case PORT_PIN_MODE_PWM_A:
                    Pin_mode=4;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTB && Port_Pins[index].Pin_ID==PORT_PIN_7)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_SPI_A:
                    Pin_mode=2;
                    break;
                case PORT_PIN_MODE_PWM_A:
                    Pin_mode=4;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }

            else if (Port_Pins[index].Port_ID==PORT_PORTC && Port_Pins[index].Pin_ID==PORT_PIN_0)
            {
                Pin_mode=0;

            }

            else if (Port_Pins[index].Port_ID==PORT_PORTC && Port_Pins[index].Pin_ID==PORT_PIN_1)
            {
                Pin_mode=0;
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTC && Port_Pins[index].Pin_ID==PORT_PIN_2)
            {
                Pin_mode=0;
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTC && Port_Pins[index].Pin_ID==PORT_PIN_3)
            {
                Pin_mode=0;
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTC && Port_Pins[index].Pin_ID==PORT_PIN_4)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_UART_A:
                    Pin_mode=1;
                    break;
                case PORT_PIN_MODE_UART_B:
                    Pin_mode=2;
                    break;
                case PORT_PIN_MODE_PWM_A:
                    Pin_mode=4;
                    break;
                case PORT_PIN_MODE_QEI:
                    Pin_mode=6;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTC && Port_Pins[index].Pin_ID==PORT_PIN_5)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_UART_A:
                    Pin_mode=1;
                    break;
                case PORT_PIN_MODE_UART_B:
                    Pin_mode=2;
                    break;
                case PORT_PIN_MODE_PWM_A:
                    Pin_mode=4;
                    break;
                case PORT_PIN_MODE_QEI:
                    Pin_mode=6;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTC && Port_Pins[index].Pin_ID==PORT_PIN_6)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_UART_A:
                    Pin_mode=1;
                    break;
                case PORT_PIN_MODE_QEI:
                    Pin_mode=6;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                case PORT_PIN_MODE_USB:
                    Pin_mode=8;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTC && Port_Pins[index].Pin_ID==PORT_PIN_7)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_UART_A:
                    Pin_mode=1;
                    break;
                case PORT_PIN_MODE_QEI:
                    Pin_mode=6;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                case PORT_PIN_MODE_USB:
                    Pin_mode=8;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }

            else if (Port_Pins[index].Port_ID==PORT_PORTD && Port_Pins[index].Pin_ID==PORT_PIN_0)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_SPI_A:
                    Pin_mode=1;
                    break;
                case PORT_PIN_MODE_SPI_B:
                    Pin_mode=2;
                    break;
                case PORT_PIN_MODE_I2C:
                    Pin_mode=3;
                    break;
                case PORT_PIN_MODE_PWM_A:
                    Pin_mode=4;
                    break;
                case PORT_PIN_MODE_PWM_B:
                    Pin_mode=5;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }

            else if (Port_Pins[index].Port_ID==PORT_PORTD && Port_Pins[index].Pin_ID==PORT_PIN_1)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_SPI_A:
                    Pin_mode=1;
                    break;
                case PORT_PIN_MODE_SPI_B:
                    Pin_mode=2;
                    break;
                case PORT_PIN_MODE_I2C:
                    Pin_mode=3;
                    break;
                case PORT_PIN_MODE_PWM_A:
                    Pin_mode=4;
                    break;
                case PORT_PIN_MODE_PWM_B:
                    Pin_mode=5;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTD && Port_Pins[index].Pin_ID==PORT_PIN_2)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_SPI_A:
                    Pin_mode=1;
                    break;
                case PORT_PIN_MODE_SPI_B:
                    Pin_mode=2;
                    break;
                case PORT_PIN_MODE_PWM_A:
                    Pin_mode=4;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                case PORT_PIN_MODE_USB:
                    Pin_mode=8;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTD && Port_Pins[index].Pin_ID==PORT_PIN_3)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_SPI_A:
                    Pin_mode=1;
                    break;
                case PORT_PIN_MODE_SPI_B:
                    Pin_mode=2;
                    break;
                case PORT_PIN_MODE_QEI:
                    Pin_mode=6;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                case PORT_PIN_MODE_USB:
                    Pin_mode=8;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTD && Port_Pins[index].Pin_ID==PORT_PIN_4)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_UART_A:
                    Pin_mode=1;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTD && Port_Pins[index].Pin_ID==PORT_PIN_5)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_UART_A:
                    Pin_mode=1;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTD && Port_Pins[index].Pin_ID==PORT_PIN_6)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_UART_A:
                    Pin_mode=1;
                    break;
                case PORT_PIN_MODE_PWM_A:
                    Pin_mode=4;
                    break;
                case PORT_PIN_MODE_QEI:
                    Pin_mode=6;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTD && Port_Pins[index].Pin_ID==PORT_PIN_7)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_UART_A:
                    Pin_mode=1;
                    break;
                case PORT_PIN_MODE_QEI:
                    Pin_mode=6;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                case PORT_PIN_MODE_NMI:
                    Pin_mode=8;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTE && Port_Pins[index].Pin_ID==PORT_PIN_0)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_UART_A:
                    Pin_mode=1;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTE && Port_Pins[index].Pin_ID==PORT_PIN_1)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_UART_A:
                    Pin_mode=1;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTE && Port_Pins[index].Pin_ID==PORT_PIN_2)
            {
                Pin_mode=0;
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTE && Port_Pins[index].Pin_ID==PORT_PIN_3)
            {
                Pin_mode=0;
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTE && Port_Pins[index].Pin_ID==PORT_PIN_4)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_UART_A:
                    Pin_mode=1;
                    break;
                case PORT_PIN_MODE_I2C:
                    Pin_mode=3;
                    break;
                case PORT_PIN_MODE_PWM_A:
                    Pin_mode=4;
                    break;
                case PORT_PIN_MODE_PWM_B:
                    Pin_mode=5;
                    break;
                case PORT_PIN_MODE_CAN:
                    Pin_mode=8;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTE && Port_Pins[index].Pin_ID==PORT_PIN_5)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_UART_A:
                    Pin_mode=1;
                    break;
                case PORT_PIN_MODE_I2C:
                    Pin_mode=3;
                    break;
                case PORT_PIN_MODE_PWM_A:
                    Pin_mode=4;
                    break;
                case PORT_PIN_MODE_PWM_B:
                    Pin_mode=5;
                    break;
                case PORT_PIN_MODE_CAN:
                    Pin_mode=8;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTF && Port_Pins[index].Pin_ID==PORT_PIN_0)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_UART_A:
                    Pin_mode=1;
                    break;
                case PORT_PIN_MODE_SPI_A:
                    Pin_mode=2;
                    break;
                case PORT_PIN_MODE_CAN:
                    Pin_mode=3;
                    break;
                case PORT_PIN_MODE_PWM_A:
                    Pin_mode=5;
                    break;
                case PORT_PIN_MODE_QEI:
                    Pin_mode=6;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                case PORT_PIN_MODE_NMI:
                    Pin_mode=8;
                    break;
                case PORT_PIN_MODE_COMPARATOR_OUT:
                    Pin_mode=9;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTF && Port_Pins[index].Pin_ID==PORT_PIN_1)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_UART_A:
                    Pin_mode=1;
                    break;
                case PORT_PIN_MODE_SPI_A:
                    Pin_mode=2;
                    break;
                case PORT_PIN_MODE_PWM_A:
                    Pin_mode=5;
                    break;
                case PORT_PIN_MODE_QEI:
                    Pin_mode=6;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                case PORT_PIN_MODE_COMPARATOR_OUT:
                    Pin_mode=9;
                    break;
                case PORT_PIN_MODE_TRACE_CLK:
                    Pin_mode=14;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTF && Port_Pins[index].Pin_ID==PORT_PIN_2)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_SPI_A:
                    Pin_mode=2;
                    break;
                case PORT_PIN_MODE_PWM_A:
                    Pin_mode=4;
                    break;
                case PORT_PIN_MODE_PWM_B:
                    Pin_mode=5;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                case PORT_PIN_MODE_TRACE_CLK:
                    Pin_mode=14;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTF && Port_Pins[index].Pin_ID==PORT_PIN_3)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                    {
                    case PORT_PIN_MODE_SPI_A:
                        Pin_mode=2;
                        break;
                    case PORT_PIN_MODE_CAN:
                        Pin_mode=3;
                        break;
                    case PORT_PIN_MODE_PWM_A:
                        Pin_mode=5;
                        break;
                    case PORT_PIN_MODE_GPT:
                        Pin_mode=7;
                        break;
                    case PORT_PIN_MODE_TRACE_CLK:
                        Pin_mode=14;
                        break;
                    default: /*default value of mode to GPIO*/
                        Pin_mode=0;
                        break;
                }
            }
            else if (Port_Pins[index].Port_ID==PORT_PORTF && Port_Pins[index].Pin_ID==PORT_PIN_4)
            {
                switch (Port_Pins[index].Pin_Initial_Mode)
                {
                case PORT_PIN_MODE_PWM_A:
                    Pin_mode=5;
                    break;
                case PORT_PIN_MODE_QEI:
                    Pin_mode=6;
                    break;
                case PORT_PIN_MODE_GPT:
                    Pin_mode=7;
                    break;
                case PORT_PIN_MODE_USB:
                    Pin_mode=8;
                    break;
                default: /*default value of mode to GPIO*/
                    Pin_mode=0;
                    break;
                }
            }
            /*Locking and Committing of special pins*/
            if( ( ((Port_Pins[index].Port_ID)==PORT_PORTD) && ((Port_Pins[index].Pin_ID)==PORT_PIN_7) ) || ( ((Port_Pins[index].Port_ID)==PORT_PORTF) && ((Port_Pins[index].Pin_ID)==PORT_PIN_0) ))
            {
                /*For PD7 or PF0, you can lock and commit*/
                *(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_LOCK_REG_OFFSET)=0x4C4F434B; /*Locking*/
                SET_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_COMMIT_REG_OFFSET)),(Port_Pins[index].Pin_ID)); /*Committing*/
            }
            else if ( ((Port_Pins[index].Port_ID)==PORT_PORTC)&& ((Port_Pins[index].Pin_ID)<=PORT_PIN_3))
            {
                /*Do not commit or lock for JTAG Pins from PC0 to PC3*/
            }
            else
            {
                /*Do nothing no need to lock or commit*/
            }

            /*Checking the initial mode of pin*/
            if ((Port_Pins[index].Pin_Initial_Mode)==PORT_PIN_MODE_DIO)
            {
                /*Clear the bit AMSEL register to disable analog mode*/
                CLEAR_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_ANALOG_MODE_SEL_REG_OFFSET)),(Port_Pins[index].Pin_ID));

                /*Clear the bit in AFSEL to disable other digital modes*/
                CLEAR_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_ALT_FUNC_REG_OFFSET)),(Port_Pins[index].Pin_ID));

                /*Clear PCTL bits for the corresponding pin*/
                *(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_CTL_REG_OFFSET)&= ~(0x0000000F<<((Port_Pins[index].Pin_ID)*4));

                /*Enable digital pin from DEN register*/
                SET_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_DIGITAL_ENABLE_REG_OFFSET)),(Port_Pins[index].Pin_ID));

            }
            else if ((Port_Pins[index].Pin_Initial_Mode)==PORT_PIN_MODE_ADC)
            {
                /*Clear digital enable pin from DEN register*/
                CLEAR_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_DIGITAL_ENABLE_REG_OFFSET)),(Port_Pins[index].Pin_ID));

                /*Clear the bit in AFSEL to disable other modes*/
                CLEAR_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_ALT_FUNC_REG_OFFSET)),(Port_Pins[index].Pin_ID));

                /*Clear PCTL bits for the corresponding pin*/
                *(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_CTL_REG_OFFSET)&= ~(0x0000000F<<((Port_Pins[index].Pin_ID)*4));

                /*Enable analog pin from AMSEL register*/
                SET_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_ANALOG_MODE_SEL_REG_OFFSET)),(Port_Pins[index].Pin_ID));

            }
            else
            {
                /*Clear the bit AMSEL register to disable analog mode*/
                CLEAR_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_ANALOG_MODE_SEL_REG_OFFSET)),(Port_Pins[index].Pin_ID));

                /*Set the bit in AFSEL to enable other digital modes*/
                SET_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_ALT_FUNC_REG_OFFSET)),(Port_Pins[index].Pin_ID));

                /*Choose PCTL bits for the corresponding pin*/
                *(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_CTL_REG_OFFSET) |= (Pin_mode & 0x0000000F) << ((Port_Pins[index].Pin_ID) * 4));
                /*Enable digital pin from DEN register*/
                SET_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_DIGITAL_ENABLE_REG_OFFSET)),(Port_Pins[index].Pin_ID));
            }

            /*Adjusting Pin Direction*/
            if ((Port_Pins[index].Pin_direction)==PORT_PIN_OUT)
            {
                /*Set the corresponding bit in the DIR register*/
                SET_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_DIR_REG_OFFSET)),(Port_Pins[index].Pin_ID));

                /*Check the initial level of the pin*/
                if ((Port_Pins[index].Pin_Level_Value)==PORT_PIN_LEVEL_HIGH)
                {
                    /*Set DATA register*/
                    SET_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_DATA_REG_OFFSET)),(Port_Pins[index].Pin_ID));
                }
                else if ((Port_Pins[index].Pin_Level_Value)==PORT_PIN_LEVEL_LOW)
                {
                    CLEAR_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_DATA_REG_OFFSET)),(Port_Pins[index].Pin_ID));
                }
                else
                {
                    /*Do Nothing*/
                }
            }
            else if ((Port_Pins[index].Pin_direction)==PORT_PIN_IN)
            {
                /*Set the corresponding bit in the DIR register*/
                CLEAR_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_DIR_REG_OFFSET)),(Port_Pins[index].Pin_ID));

                /*Checking internal resistor mode*/
                if ((Port_Pins[index].Pin_Internal_Resistor)==PULL_UP)
                {
                    /*Set corresponding bit in the PUR register*/
                    SET_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_PULL_UP_REG_OFFSET)),(Port_Pins[index].Pin_ID));
                }
                else if ((Port_Pins[index].Pin_Internal_Resistor)==PULL_DOWN)
                {
                    /*Set corresponding bit in the PDR register*/
                    SET_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_PULL_DOWN_REG_OFFSET)),(Port_Pins[index].Pin_ID));
                }
                else
                {
                    /*Clear both registers to close internal resistor option*/
                    CLEAR_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_PULL_UP_REG_OFFSET)),(Port_Pins[index].Pin_ID));
                    CLEAR_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_PULL_DOWN_REG_OFFSET)),(Port_Pins[index].Pin_ID));
                }
            }
            else
            {
                /*Do nothing*/
            }
        }
    }
}

/************************************************************************************
* Service Name: Port_RefreshPortDirection
* Service ID[hex]: 0x02
* Sync/Async: Synchronous
* Reentrancy: Non Reentrant
* Parameters (in): None
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description: Refreshes port direction.
************************************************************************************/
void Port_RefreshPortDirection(void)
{
    /*DET errors checking*/
#if (PORT_DEV_ERROR_DETECT==STD_ON)
    if (PORT_NOT_INITIALIZED==Port_Status)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_REFRESH_PORT_DIRECTION_SID, PORT_E_UNINIT);
    }
    else
#endif
    {
        /*Main Function body*/
        /*Loop on all pins*/
        Port_PinType index;
        for (index=0; index<PORT_CONFIGURED_PINS;index++)
        {
            volatile uint32* PortGpio_Ptr=NULL_PTR;
            /*Checking suitable port register*/
            switch(Port_Pins[index].Port_ID)
            {
            case PORT_PORTA:
                PortGpio_Ptr=(volatile uint32*)GPIO_PORTA_BASE_ADDRESS;
                break;
            case PORT_PORTB:
                PortGpio_Ptr=(volatile uint32*)GPIO_PORTB_BASE_ADDRESS;
                break;
            case PORT_PORTC:
                PortGpio_Ptr=(volatile uint32*)GPIO_PORTC_BASE_ADDRESS;
                break;
            case PORT_PORTD:
                PortGpio_Ptr=(volatile uint32*)GPIO_PORTD_BASE_ADDRESS;
                break;
            case PORT_PORTE:
                PortGpio_Ptr=(volatile uint32*)GPIO_PORTE_BASE_ADDRESS;
                break;
            case PORT_PORTF:
                PortGpio_Ptr=(volatile uint32*)GPIO_PORTF_BASE_ADDRESS;
                break;
            }
            /*refresh direction of pins configured as non changeable only*/
            if ((Port_Pins[index].Pin_Direction_Changeable)==STD_OFF)
            {
                if ((Port_Pins[index].Pin_direction)==PORT_PIN_OUT)
                {
                    SET_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_DIR_REG_OFFSET)),(Port_Pins[index].Pin_ID));
                }
                else if((Port_Pins[index].Pin_direction)==PORT_PIN_IN)
                {
                    CLEAR_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_DIR_REG_OFFSET)),(Port_Pins[index].Pin_ID));
                }
                else
                {
                    /*Do Nothing*/
                }
            }
            else
            {
                /*Do nothing*/
            }
        }
    }
}

/************************************************************************************
* Service Name: Port_SetPinDirection
* Service ID[hex]: 0x01
* Sync/Async: Synchronous
* Reentrancy: Reentrant
* Parameters (in): Pin - Port Pin ID number
*                  Direction - Port Pin Direction
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description: Sets the port pin direction.
************************************************************************************/
#if (PORT_SET_PIN_DIRECTION_API==STD_ON)
void Port_SetPinDirection(Port_PinType Pin,Port_PinDirectionType Direction)
{
    boolean error= FALSE;
    /*DET errors checking*/
#if (PORT_DEV_ERROR_DETECT==STD_ON)
    if (PORT_NOT_INITIALIZED==Port_Status)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SET_PIN_DIRECTION_SID, PORT_E_UNINIT);
        error=TRUE;
    }
    else
    {
        /*Do Nothing*/
    }

    if (PORT_CONFIGURED_PINS<=Pin)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SET_PIN_DIRECTION_SID, PORT_E_PARAM_PIN);
        error=TRUE;
    }
    else
    {
        /*Do Nothing*/
    }

    if ((Port_Pins[Pin].Pin_Direction_Changeable)==STD_OFF)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SET_PIN_DIRECTION_SID, PORT_E_DIRECTION_UNCHANGEABLE);
        error=TRUE;
    }
    else
    {
        /*Do Nothing*/
    }
#endif

    if (FALSE==error)
    {
        /*Main Function Body*/
        volatile uint32* PortGpio_Ptr=NULL_PTR;

        /*Checking suitable port register*/
        switch(Port_Pins[Pin].Port_ID)
        {
        case PORT_PORTA:
            PortGpio_Ptr=(volatile uint32*)GPIO_PORTA_BASE_ADDRESS;
            break;
        case PORT_PORTB:
            PortGpio_Ptr=(volatile uint32*)GPIO_PORTB_BASE_ADDRESS;
            break;
        case PORT_PORTC:
            PortGpio_Ptr=(volatile uint32*)GPIO_PORTC_BASE_ADDRESS;
            break;
        case PORT_PORTD:
            PortGpio_Ptr=(volatile uint32*)GPIO_PORTD_BASE_ADDRESS;
            break;
        case PORT_PORTE:
            PortGpio_Ptr=(volatile uint32*)GPIO_PORTE_BASE_ADDRESS;
            break;
        case PORT_PORTF:
            PortGpio_Ptr=(volatile uint32*)GPIO_PORTF_BASE_ADDRESS;
            break;
        }

        /*Adjust pin direction as given*/
        if (PORT_PIN_OUT==Direction)
        {
            SET_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_DIR_REG_OFFSET)),(Port_Pins[Pin].Pin_ID));
        }
        else if (PORT_PIN_IN==Direction)
        {
            CLEAR_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_DIR_REG_OFFSET)),(Port_Pins[Pin].Pin_ID));
        }
        else
        {
            /*Do Nothing*/
        }
    }
    else
    {
        /*Do Nothing*/
    }
}
#endif

/************************************************************************************
* Service Name: Port_GetVersionInfo
* Service ID[hex]: 0x03
* Sync/Async: Synchronous
* Reentrancy: Non Reentrant
* Parameters (in): None
* Parameters (inout): None
* Parameters (out): versioninfo - Pointer to where to store the version information of this module
* Return value: None
* Description: Returns the version information of this module.
************************************************************************************/
#if(PORT_VERSION_INFO_API==STD_ON)
void Port_GetVersionInfo(Std_VersionInfoType* versioninfo)
{
    boolean error=FALSE;
    /*DET errors checking*/
#if (PORT_DEV_ERROR_DETECT==STD_ON)
    if (PORT_NOT_INITIALIZED==Port_Status)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_GET_VERSION_INFO_SID, PORT_E_UNINIT);
        error=TRUE;
    }
    else
    {
        /*Do Nothing*/
    }

    if (NULL_PTR==versioninfo)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_GET_VERSION_INFO_SID, PORT_E_PARAM_POINTER);
        error=TRUE;
    }
    else
    {
        /*Do Nothing*/
    }
#endif

    if(FALSE==error)
    {
        /*Main Body function*/

        versioninfo->vendorID = (uint16)PORT_VENDOR_ID;
        /* Copy the module Id */
        versioninfo->moduleID = (uint16)PORT_MODULE_ID;
        /* Copy Software Major Version */
        versioninfo->sw_major_version = (uint8)PORT_SW_MAJOR_VERSION;
        /* Copy Software Minor Version */
        versioninfo->sw_minor_version = (uint8)PORT_SW_MINOR_VERSION;
        /* Copy Software Patch Version */
        versioninfo->sw_patch_version = (uint8)PORT_SW_PATCH_VERSION;
    }
    else
    {
        /*Do Nothing*/
    }

}
#endif

/************************************************************************************
* Service Name: Port_SetPinMode
* Service ID[hex]: 0x04
* Sync/Async: Synchronous
* Reentrancy: Reentrant
* Parameters (in): Pin - Port Pin ID number
*                  Mode - New Port Pin mode to be set on port pin
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description: Sets the port pin mode
************************************************************************************/
#if (PORT_SET_PIN_MODE_API==STD_ON)
void Port_SetPinMode(Port_PinType Pin,Port_PinModeType Mode)
{
    boolean error=FALSE;
    /*DET errors checking*/
#if (PORT_DEV_ERROR_DETECT==STD_ON)
    if (PORT_NOT_INITIALIZED==Port_Status)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SET_PIN_MODE_SID, PORT_E_UNINIT);
        error=TRUE;
    }
    else
    {
        /*Do Nothing*/
    }

    if (PORT_CONFIGURED_PINS<=Pin)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SET_PIN_MODE_SID, PORT_E_PARAM_PIN);
        error=TRUE;
    }
    else
    {
        /*Do Nothing*/
    }

    if ((Port_Pins[Pin].Pin_Mode_Changeable)==STD_OFF)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SET_PIN_MODE_SID, PORT_E_MODE_UNCHANGEABLE);
        error=TRUE;
    }
    else
    {
        /*Do Nothing*/
    }

    if (Mode>PORT_PIN_MODE_ADC)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SET_PIN_MODE_SID, PORT_E_PARAM_INVALID_MODE);
        error=TRUE;
    }
    else
    {
        /*Do Nothing*/
    }
#endif

    if (FALSE==error)
    {
        /*Main Function body*/
        volatile uint32* PortGpio_Ptr=NULL_PTR;
        uint8 Pin_mode;
        /*Checking suitable port register*/
        switch(Port_Pins[Pin].Port_ID)
        {
        case PORT_PORTA:
            PortGpio_Ptr=(volatile uint32*)GPIO_PORTA_BASE_ADDRESS;
            break;
        case PORT_PORTB:
            PortGpio_Ptr=(volatile uint32*)GPIO_PORTB_BASE_ADDRESS;
            break;
        case PORT_PORTC:
            PortGpio_Ptr=(volatile uint32*)GPIO_PORTC_BASE_ADDRESS;
            break;
        case PORT_PORTD:
            PortGpio_Ptr=(volatile uint32*)GPIO_PORTD_BASE_ADDRESS;
            break;
        case PORT_PORTE:
            PortGpio_Ptr=(volatile uint32*)GPIO_PORTE_BASE_ADDRESS;
            break;
        case PORT_PORTF:
            PortGpio_Ptr=(volatile uint32*)GPIO_PORTF_BASE_ADDRESS;
            break;
        }
        ///////////////////////////////////////////////////////////////////////////////remove every index and place Pin
        /*Port A pins*/
        if (Port_Pins[Pin].Port_ID==PORT_PORTA && Port_Pins[Pin].Pin_ID==PORT_PIN_0)
        {
            switch (Port_Pins[Pin].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_UART_A:
                Pin_mode=1;
                break;
            case PORT_PIN_MODE_CAN:
                Pin_mode=8;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }

        else if (Port_Pins[index].Port_ID==PORT_PORTA && Port_Pins[index].Pin_ID==PORT_PIN_1)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_UART_A:
                Pin_mode=1;
                break;
            case PORT_PIN_MODE_CAN:
                Pin_mode=8;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTA && Port_Pins[index].Pin_ID==PORT_PIN_2)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_SPI_A:
                Pin_mode=2;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTA && Port_Pins[index].Pin_ID==PORT_PIN_3)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_SPI_A:
                Pin_mode=2;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTA && Port_Pins[index].Pin_ID==PORT_PIN_4)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_SPI_A:
                Pin_mode=2;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTA && Port_Pins[index].Pin_ID==PORT_PIN_5)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_SPI_A:
                Pin_mode=2;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTA && Port_Pins[index].Pin_ID==PORT_PIN_6)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_I2C :
                Pin_mode=3;
                break;
            case PORT_PIN_MODE_PWM_A:
                Pin_mode=5;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTA && Port_Pins[index].Pin_ID==PORT_PIN_7)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_I2C :
                Pin_mode=3;
                break;
            case PORT_PIN_MODE_PWM_A:
                Pin_mode=5;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }

        else if (Port_Pins[index].Port_ID==PORT_PORTB && Port_Pins[index].Pin_ID==PORT_PIN_0)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_UART_A:
                Pin_mode=1;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }

        else if (Port_Pins[index].Port_ID==PORT_PORTB && Port_Pins[index].Pin_ID==PORT_PIN_1)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_UART_A:
                Pin_mode=1;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTB && Port_Pins[index].Pin_ID==PORT_PIN_2)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_I2C:
                Pin_mode=3;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTB && Port_Pins[index].Pin_ID==PORT_PIN_3)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_I2C:
                Pin_mode=3;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTB && Port_Pins[index].Pin_ID==PORT_PIN_4)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_SPI_A:
                Pin_mode=2;
                break;
            case PORT_PIN_MODE_PWM_A:
                Pin_mode=4;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            case PORT_PIN_MODE_CAN:
                Pin_mode=8;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTB && Port_Pins[index].Pin_ID==PORT_PIN_5)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_SPI_A:
                Pin_mode=2;
                break;
            case PORT_PIN_MODE_PWM_A:
                Pin_mode=4;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            case PORT_PIN_MODE_CAN:
                Pin_mode=8;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTB && Port_Pins[index].Pin_ID==PORT_PIN_6)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_SPI_A:
                Pin_mode=2;
                break;
            case PORT_PIN_MODE_PWM_A:
                Pin_mode=4;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTB && Port_Pins[index].Pin_ID==PORT_PIN_7)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_SPI_A:
                Pin_mode=2;
                break;
            case PORT_PIN_MODE_PWM_A:
                Pin_mode=4;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }

        else if (Port_Pins[index].Port_ID==PORT_PORTC && Port_Pins[index].Pin_ID==PORT_PIN_0)
        {
            Pin_mode=0;

        }

        else if (Port_Pins[index].Port_ID==PORT_PORTC && Port_Pins[index].Pin_ID==PORT_PIN_1)
        {
            Pin_mode=0;
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTC && Port_Pins[index].Pin_ID==PORT_PIN_2)
        {
            Pin_mode=0;
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTC && Port_Pins[index].Pin_ID==PORT_PIN_3)
        {
            Pin_mode=0;
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTC && Port_Pins[index].Pin_ID==PORT_PIN_4)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_UART_A:
                Pin_mode=1;
                break;
            case PORT_PIN_MODE_UART_B:
                Pin_mode=2;
                break;
            case PORT_PIN_MODE_PWM_A:
                Pin_mode=4;
                break;
            case PORT_PIN_MODE_QEI:
                Pin_mode=6;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTC && Port_Pins[index].Pin_ID==PORT_PIN_5)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_UART_A:
                Pin_mode=1;
                break;
            case PORT_PIN_MODE_UART_B:
                Pin_mode=2;
                break;
            case PORT_PIN_MODE_PWM_A:
                Pin_mode=4;
                break;
            case PORT_PIN_MODE_QEI:
                Pin_mode=6;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTC && Port_Pins[index].Pin_ID==PORT_PIN_6)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_UART_A:
                Pin_mode=1;
                break;
            case PORT_PIN_MODE_QEI:
                Pin_mode=6;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            case PORT_PIN_MODE_USB:
                Pin_mode=8;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTC && Port_Pins[index].Pin_ID==PORT_PIN_7)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_UART_A:
                Pin_mode=1;
                break;
            case PORT_PIN_MODE_QEI:
                Pin_mode=6;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            case PORT_PIN_MODE_USB:
                Pin_mode=8;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }

        else if (Port_Pins[index].Port_ID==PORT_PORTD && Port_Pins[index].Pin_ID==PORT_PIN_0)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_SPI_A:
                Pin_mode=1;
                break;
            case PORT_PIN_MODE_SPI_B:
                Pin_mode=2;
                break;
            case PORT_PIN_MODE_I2C:
                Pin_mode=3;
                break;
            case PORT_PIN_MODE_PWM_A:
                Pin_mode=4;
                break;
            case PORT_PIN_MODE_PWM_B:
                Pin_mode=5;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }

        else if (Port_Pins[index].Port_ID==PORT_PORTD && Port_Pins[index].Pin_ID==PORT_PIN_1)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_SPI_A:
                Pin_mode=1;
                break;
            case PORT_PIN_MODE_SPI_B:
                Pin_mode=2;
                break;
            case PORT_PIN_MODE_I2C:
                Pin_mode=3;
                break;
            case PORT_PIN_MODE_PWM_A:
                Pin_mode=4;
                break;
            case PORT_PIN_MODE_PWM_B:
                Pin_mode=5;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTD && Port_Pins[index].Pin_ID==PORT_PIN_2)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_SPI_A:
                Pin_mode=1;
                break;
            case PORT_PIN_MODE_SPI_B:
                Pin_mode=2;
                break;
            case PORT_PIN_MODE_PWM_A:
                Pin_mode=4;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            case PORT_PIN_MODE_USB:
                Pin_mode=8;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTD && Port_Pins[index].Pin_ID==PORT_PIN_3)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_SPI_A:
                Pin_mode=1;
                break;
            case PORT_PIN_MODE_SPI_B:
                Pin_mode=2;
                break;
            case PORT_PIN_MODE_QEI:
                Pin_mode=6;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            case PORT_PIN_MODE_USB:
                Pin_mode=8;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTD && Port_Pins[index].Pin_ID==PORT_PIN_4)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_UART_A:
                Pin_mode=1;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTD && Port_Pins[index].Pin_ID==PORT_PIN_5)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_UART_A:
                Pin_mode=1;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTD && Port_Pins[index].Pin_ID==PORT_PIN_6)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_UART_A:
                Pin_mode=1;
                break;
            case PORT_PIN_MODE_PWM_A:
                Pin_mode=4;
                break;
            case PORT_PIN_MODE_QEI:
                Pin_mode=6;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTD && Port_Pins[index].Pin_ID==PORT_PIN_7)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_UART_A:
                Pin_mode=1;
                break;
            case PORT_PIN_MODE_QEI:
                Pin_mode=6;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            case PORT_PIN_MODE_NMI:
                Pin_mode=8;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTE && Port_Pins[index].Pin_ID==PORT_PIN_0)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_UART_A:
                Pin_mode=1;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTE && Port_Pins[index].Pin_ID==PORT_PIN_1)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_UART_A:
                Pin_mode=1;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTE && Port_Pins[index].Pin_ID==PORT_PIN_2)
        {
            Pin_mode=0;
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTE && Port_Pins[index].Pin_ID==PORT_PIN_3)
        {
            Pin_mode=0;
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTE && Port_Pins[index].Pin_ID==PORT_PIN_4)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_UART_A:
                Pin_mode=1;
                break;
            case PORT_PIN_MODE_I2C:
                Pin_mode=3;
                break;
            case PORT_PIN_MODE_PWM_A:
                Pin_mode=4;
                break;
            case PORT_PIN_MODE_PWM_B:
                Pin_mode=5;
                break;
            case PORT_PIN_MODE_CAN:
                Pin_mode=8;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTE && Port_Pins[index].Pin_ID==PORT_PIN_5)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_UART_A:
                Pin_mode=1;
                break;
            case PORT_PIN_MODE_I2C:
                Pin_mode=3;
                break;
            case PORT_PIN_MODE_PWM_A:
                Pin_mode=4;
                break;
            case PORT_PIN_MODE_PWM_B:
                Pin_mode=5;
                break;
            case PORT_PIN_MODE_CAN:
                Pin_mode=8;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTF && Port_Pins[index].Pin_ID==PORT_PIN_0)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_UART_A:
                Pin_mode=1;
                break;
            case PORT_PIN_MODE_SPI_A:
                Pin_mode=2;
                break;
            case PORT_PIN_MODE_CAN:
                Pin_mode=3;
                break;
            case PORT_PIN_MODE_PWM_A:
                Pin_mode=5;
                break;
            case PORT_PIN_MODE_QEI:
                Pin_mode=6;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            case PORT_PIN_MODE_NMI:
                Pin_mode=8;
                break;
            case PORT_PIN_MODE_COMPARATOR_OUT:
                Pin_mode=9;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTF && Port_Pins[index].Pin_ID==PORT_PIN_1)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_UART_A:
                Pin_mode=1;
                break;
            case PORT_PIN_MODE_SPI_A:
                Pin_mode=2;
                break;
            case PORT_PIN_MODE_PWM_A:
                Pin_mode=5;
                break;
            case PORT_PIN_MODE_QEI:
                Pin_mode=6;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            case PORT_PIN_MODE_COMPARATOR_OUT:
                Pin_mode=9;
                break;
            case PORT_PIN_MODE_TRACE_CLK:
                Pin_mode=14;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTF && Port_Pins[index].Pin_ID==PORT_PIN_2)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_SPI_A:
                Pin_mode=2;
                break;
            case PORT_PIN_MODE_PWM_A:
                Pin_mode=4;
                break;
            case PORT_PIN_MODE_PWM_B:
                Pin_mode=5;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            case PORT_PIN_MODE_TRACE_CLK:
                Pin_mode=14;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTF && Port_Pins[index].Pin_ID==PORT_PIN_3)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_SPI_A:
                Pin_mode=2;
                break;
            case PORT_PIN_MODE_CAN:
                Pin_mode=3;
                break;
            case PORT_PIN_MODE_PWM_A:
                Pin_mode=5;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            case PORT_PIN_MODE_TRACE_CLK:
                Pin_mode=14;
                break;
            default: /*default value of mode to GPIO*/
            Pin_mode=0;
            break;
            }
        }
        else if (Port_Pins[index].Port_ID==PORT_PORTF && Port_Pins[index].Pin_ID==PORT_PIN_4)
        {
            switch (Port_Pins[index].Pin_Initial_Mode)
            {
            case PORT_PIN_MODE_PWM_A:
                Pin_mode=5;
                break;
            case PORT_PIN_MODE_QEI:
                Pin_mode=6;
                break;
            case PORT_PIN_MODE_GPT:
                Pin_mode=7;
                break;
            case PORT_PIN_MODE_USB:
                Pin_mode=8;
                break;
            default: /*default value of mode to GPIO*/
                Pin_mode=0;
                break;
            }
        }
        if (PORT_PIN_MODE_DIO==Mode)
        {
            /*Clear the bit AMSEL register to disable analog mode*/
            CLEAR_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_ANALOG_MODE_SEL_REG_OFFSET)),(Port_Pins[Pin].Pin_ID));

            /*Clear the bit in AFSEL to disable other digital modes*/
            CLEAR_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_ALT_FUNC_REG_OFFSET)),(Port_Pins[Pin].Pin_ID));

            /*Clear PCTL bits for the corresponding pin*/
            *(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_CTL_REG_OFFSET)&= ~(0x0000000F<<((Port_Pins[Pin].Pin_ID)*4));

            /*Enable digital pin from DEN register*/
            SET_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_DIGITAL_ENABLE_REG_OFFSET)),(Port_Pins[Pin].Pin_ID));

        }
        else if (PORT_PIN_MODE_ADC==Mode)
        {
            /*Clear digital enable pin from DEN register*/
            CLEAR_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_DIGITAL_ENABLE_REG_OFFSET)),(Port_Pins[Pin].Pin_ID));

            /*Clear the bit in AFSEL to disable other modes*/
            CLEAR_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_ALT_FUNC_REG_OFFSET)),(Port_Pins[Pin].Pin_ID));

            /*Clear PCTL bits for the corresponding pin*/
            *(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_CTL_REG_OFFSET)&= ~(0x0000000F<<((Port_Pins[Pin].Pin_ID)*4));

            /*Enable analog pin from AMSEL register*/
            SET_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_ANALOG_MODE_SEL_REG_OFFSET)),(Port_Pins[Pin].Pin_ID));

        }
        else
        {
            /*Clear the bit AMSEL register to disable analog mode*/
            CLEAR_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_ANALOG_MODE_SEL_REG_OFFSET)),(Port_Pins[Pin].Pin_ID));

            /*Set the bit in AFSEL to enable other digital modes*/
            SET_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_ALT_FUNC_REG_OFFSET)),(Port_Pins[Pin].Pin_ID));

            /*Choose PCTL bits for the corresponding pin*/
            *(volatile uint32 *)((volatile uint8 *)PortGpio_Ptr + PORT_CTL_REG_OFFSET) |= (((Pin_Mode_Arr[Pin][Mode]) & 0x0000000F) << ((Port_Pins[Pin].Pin_ID) * 4));
            /*Enable digital pin from DEN register*/
            SET_BIT((*(volatile uint32*)((volatile uint8*)PortGpio_Ptr+PORT_DIGITAL_ENABLE_REG_OFFSET)),(Port_Pins[Pin].Pin_ID));
        }
    }
    else
    {
        /*Do Nothing*/
    }
}
#endif
