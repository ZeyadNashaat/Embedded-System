 /******************************************************************************
 *
 * Module: Port
 *
 * File Name: Port.h
 *
 * Description: Header file for TM4C123GH6PM Microcontroller - Port Driver
 *
 * Author: Zeyad Mohamed
 ******************************************************************************/

#ifndef PORT_H_
#define PORT_H_

/* Id for the company in the AUTOSAR*/
#define PORT_VENDOR_ID    (1000U)

/* Port Module Id */
#define PORT_MODULE_ID    (124U)

/* PORT Instance Id */
#define PORT_INSTANCE_ID  (0U)

/*
 * Module Version 1.0.0
 */
#define PORT_SW_MAJOR_VERSION           (1U)
#define PORT_SW_MINOR_VERSION           (0U)
#define PORT_SW_PATCH_VERSION           (0U)

/*
 * AUTOSAR Version 4.0.3
 */
#define PORT_AR_RELEASE_MAJOR_VERSION   (4U)
#define PORT_AR_RELEASE_MINOR_VERSION   (0U)
#define PORT_AR_RELEASE_PATCH_VERSION   (3U)

/*
 * Macros for Port Status
 */
#define PORT_INITIALIZED                (1U)
#define PORT_NOT_INITIALIZED            (0U)

/* Standard AUTOSAR types */
#include "Std_Types.h"

/* AUTOSAR checking between Std Types and Port Modules */
#if ((STD_TYPES_AR_RELEASE_MAJOR_VERSION != PORT_AR_RELEASE_MAJOR_VERSION)\
 ||  (STD_TYPES_AR_RELEASE_MINOR_VERSION != PORT_AR_RELEASE_MINOR_VERSION)\
 ||  (STD_TYPES_AR_RELEASE_PATCH_VERSION != PORT_AR_RELEASE_PATCH_VERSION))
  #error "The AR version of Std_Types.h does not match the expected version"
#endif

/* Port Pre-Compile Configuration Header file */
#include "Port_Cfg.h"

/* AUTOSAR Version checking between Port_Cfg.h and Port.h files */
#if ((PORT_CFG_AR_RELEASE_MAJOR_VERSION != PORT_AR_RELEASE_MAJOR_VERSION)\
 ||  (PORT_CFG_AR_RELEASE_MINOR_VERSION != PORT_AR_RELEASE_MINOR_VERSION)\
 ||  (PORT_CFG_AR_RELEASE_PATCH_VERSION != PORT_AR_RELEASE_PATCH_VERSION))
  #error "The AR version of Port_Cfg.h does not match the expected version"
#endif

/* Software Version checking between Port_Cfg.h and Port.h files */
#if ((PORT_CFG_SW_MAJOR_VERSION != PORT_SW_MAJOR_VERSION)\
 ||  (PORT_CFG_SW_MINOR_VERSION != PORT_SW_MINOR_VERSION)\
 ||  (PORT_CFG_SW_PATCH_VERSION != PORT_SW_PATCH_VERSION))
  #error "The SW version of Port_Cfg.h does not match the expected version"
#endif

/* Non AUTOSAR files */
#include "Common_Macros.h"

/******************************************************************************
 *                      API Service Id Macros                                 *
 ******************************************************************************/
/*Service ID for Port_init*/
#define PORT_INIT_SID                       (uint8)0x00

/*Service ID for Port_SetPinDirection*/
#define PORT_SET_PIN_DIRECTION_SID          (uint8)0x01

/*Service ID for Port_RefreshPortDirection*/
#define PORT_REFRESH_PORT_DIRECTION_SID     (uint8)0x02

/*Service ID for Port_GetVersionInfo*/
#define PORT_GET_VERSION_INFO_SID           (uint8)0x03

/*Service ID for Port_SetPinMode*/
#define PORT_SET_PIN_MODE_SID               (uint8)0x04

/*******************************************************************************
 *                      DET Error Codes                                        *
 *******************************************************************************/
/*DET code to report invalid port pin ID requested*/
#define PORT_E_PARAM_PIN                    (uint8)0x0A

/*DET code to report port pin not configured as changeable*/
#define PORT_E_DIRECTION_UNCHANGEABLE       (uint8)0x0B

/*DET code to report API Port_Init service called with wrong parameter*/
#define PORT_E_PARAM_CONFIG                 (uint8)0x0C

/*DET code to report API Port_SetPinMode service called when mode is unchangeable*/
#define PORT_E_PARAM_INVALID_MODE           (uint8)0x0D
#define PORT_E_MODE_UNCHANGEABLE            (uint8)0x0E

/*DET code to report API service called without module initialization*/
#define PORT_E_UNINIT                       (uint8)0x0F

/*DET code to report APIs called with a Null Pointer*/
#define PORT_E_PARAM_POINTER                (uint8)0x10

/*******************************************************************************
 *                              Module Data Types                              *
 *******************************************************************************/
/*Type definition for available port pins*/
typedef uint8 Port_PinType;

/*Type definition for available pin modes*/
typedef uint8 Port_PinModeType;

/*Type definition for pin directions*/
typedef enum
{
    PORT_PIN_IN,
    PORT_PIN_OUT
}Port_PinDirectionType;

/*Type definition for available initial pin mode*/
typedef enum
{
    PORT_PIN_MODE_DIO,
    PORT_PIN_MODE_UART_A,
    PORT_PIN_MODE_UART_B,
    PORT_PIN_MODE_SPI_A,
    PORT_PIN_MODE_SPI_B,
    PORT_PIN_MODE_I2C,
    PORT_PIN_MODE_PWM_A,
    PORT_PIN_MODE_PWM_B,
    PORT_PIN_MODE_QEI,
    PORT_PIN_MODE_GPT,
    PORT_PIN_MODE_CAN,
    PORT_PIN_MODE_NMI,
    PORT_PIN_MODE_USB,
    PORT_PIN_MODE_COMPARATOR_OUT,
    PORT_PIN_MODE_TRACE_CLK,
    PORT_PIN_MODE_ADC
}Port_PinInitialMode;

/*Type definition for available pin level values*/
typedef enum
{
    PORT_PIN_LEVEL_LOW,
    PORT_PIN_LEVEL_HIGH
}Port_PinLevelValue;

/*Type definition for available internal resistor options*/
typedef enum
{
    OFF,
    PULL_UP,
    PULL_DOWN
}Port_InternalResistor;

/*Data structure for pin configurations*/
typedef struct
{
    uint8 Port_ID;
    Port_PinType Pin_ID;
    Port_PinDirectionType Pin_direction;
    Port_InternalResistor Pin_Internal_Resistor;
    Port_PinLevelValue Pin_Level_Value;
    Port_PinInitialMode Pin_Initial_Mode;
    uint8 Pin_Mode_Changeable;
    uint8 Pin_Direction_Changeable;
}Port_ConfigPin;

/*Data structure for initializing Port driver*/
typedef struct
{
    Port_ConfigPin Pins[PORT_CONFIGURED_PINS];
}Port_ConfigType;

/*******************************************************************************
 *                      Function Prototypes                                    *
 *******************************************************************************/

/*Function for Port initialization*/
void Port_Init
(
        const Port_ConfigType* ConfigPtr
);

/*Function to refresh port direction*/
void Port_RefreshPortDirection(void);

#if (PORT_SET_PIN_DIRECTION_API==STD_ON)
/*Function to set pin direction*/
void Port_SetPinDirection
(
        Port_PinType Pin,
        Port_PinDirectionType Direction
);
#endif

#if(PORT_VERSION_INFO_API==STD_ON)
/*Function to get version information of port module*/
void Port_GetVersionInfo
(
        Std_VersionInfoType* versioninfo
);
#endif

#if (PORT_SET_PIN_MODE_API==STD_ON)
/*Function to set the port pin mode*/
void Port_SetPinMode
(
        Port_PinType Pin,
        Port_PinModeType Mode
);
#endif

/*******************************************************************************
 *                       External Variables                                    *
 *******************************************************************************/
extern const Port_ConfigType Port_Configuration;
#endif /* PORT_H_ */
