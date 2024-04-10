 /******************************************************************************
 *
 * Module: Port
 *
 * File Name: Port_Cfg.h
 *
 * Description: Pre-Compile Configuration Header file for TM4C123GH6PM Microcontroller - Port Driver
 *
 * Author: Zeyad Mohamed
 ******************************************************************************/

#ifndef PORT_CFG_H_
#define PORT_CFG_H_

/*
 * Module Version 1.0.0
 */
#define PORT_CFG_SW_MAJOR_VERSION               (1U)
#define PORT_CFG_SW_MINOR_VERSION               (0U)
#define PORT_CFG_SW_PATCH_VERSION               (0U)

/*
 * AUTOSAR Version 4.0.3
 */
#define PORT_CFG_AR_RELEASE_MAJOR_VERSION       (4U)
#define PORT_CFG_AR_RELEASE_MINOR_VERSION       (0U)
#define PORT_CFG_AR_RELEASE_PATCH_VERSION       (3U)

/*Pre-compile option for Development Error Detect*/
#define PORT_DEV_ERROR_DETECT                   (STD_ON)

/*Pre-compile option for Port_SetPinDirection API*/
#define PORT_SET_PIN_DIRECTION_API              (STD_ON)

/*Pre-compile option for Port_SetPinMode API*/
#define PORT_SET_PIN_MODE_API                   (STD_ON)

/*Pre-compile option for Port_VersionInfo API*/
#define PORT_VERSION_INFO_API                   (STD_ON)

/*Total Number of Configured Pins*/
#define PORT_CONFIGURED_PINS                    (43U)

/*Port IDs*/
#define PORT_PORTA                              (0U)
#define PORT_PORTB                              (1U)
#define PORT_PORTC                              (2U)
#define PORT_PORTD                              (3U)
#define PORT_PORTE                              (4U)
#define PORT_PORTF                              (5U)

/*Pin IDs of the port pin*/
#define PORT_PIN_0                              (0U)
#define PORT_PIN_1                              (1U)
#define PORT_PIN_2                              (2U)
#define PORT_PIN_3                              (3U)
#define PORT_PIN_4                              (4U)
#define PORT_PIN_5                              (5U)
#define PORT_PIN_6                              (6U)
#define PORT_PIN_7                              (7U)


#endif /* PORT_CFG_H_ */
