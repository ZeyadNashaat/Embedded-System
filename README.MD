# Embedded Systems Portfolio

Welcome to my Embedded Systems repository! This repository holds a comprehensive collection of my hardware design, software development, and systems engineering projects.

## 📂 Repository Structure

### 1. `FreeRTOS projects/`
Practical implementations and coursework completed during the **RTOS Programming Training** at EdgesAcademy (Giza, Egypt | Jan 2024 – Mar 2024). 
* **Concepts Covered:** FreeRTOS features and common issue resolution, RTOS runtime measurements, system design, and an introduction to OSEK/VDX and AUTOSAR OS.
* **Project Contents:** Demonstrations of task management, event semaphores, software triggers, hooks, and runtime measurements to showcase a deep understanding of RTOS components.

### 2. `Hardware/`
This directory contains all hardware design projects, schematics, and circuit simulations.
* **LDR Module:** Hardware design of an LDR module using Altium.
* **Prostatic Arm:** Design of a dimension-constrained buck converter for a prosthetic arm. Includes C-code for testing analog and digital signals, along with comprehensive documentation (PR request) covering the system, hardware, and software design procedures.
* **PWM_555:** A PWM hardware module designed in Altium.
* **Smart Home Gadget:** Altium hardware designs including breakout boards for testing, an optical indication board, and custom component footprints/schematics.
* **LT Spice Simulations:** Reports and assignments demonstrating circuit analysis using LTspice.
* **Proteus Simulations:** Simulation files for ADC, External Interrupts, and R-2R DAC implementations.

### 3. `Port_AUTOSAR/`
Development of the PORT Microcontroller Abstraction Layer (MCAL) in compliance with AUTOSAR standards. 
* **Features:** A fully implemented layered architecture model for DIO (Digital Input/Output) and Port AUTOSAR Drivers.

### 4. `Software/`
A collection of embedded software projects, driver developments, and microcontroller applications.
* **Digital Weight Scale:** Hardware Abstraction Layer (HAL) drivers developed for the MSP430 microcontroller. Includes a Battery Gauge (using the MCAL ADC module), a Display Driver (using SPI communication), and a Keypad driver.
* **C-Projects:** Various standard embedded projects built entirely using pure C code.
* **MCU Projects:** Microcontroller projects developed in Eclipse IDE, including drivers and applications for DIO, ADC, keypads, interrupts, seven-segment displays, and timers.
* **COTS:** Development of Commercial Off-The-Shelf standard modules including MCAL, HAL, and standard libraries for MCUs.
* **4DOF Robotic Arm:** control code for operating a 4-Degree-of-Freedom robotic arm.

### 5. `Software Engineering/`
Demonstrates system architecture design capabilities for translating client ideas into structured engineering projects.
* **Component Selection:** Excel spreadsheets detailing comparisons and the engineering rationale for electronic component selection.
* **DIY Filling Machine:** Flowcharts using xml outlining the selection of design approaches and system architecture for an automated filling machine.

---

## 🛠️ Tools & Technologies Used
* **Languages:** C, Embedded C
* **OS / RTOS:** FreeRTOS, AUTOSAR / OSEK OS basics
* **Hardware Design:** Altium Designer, LTspice, Proteus
* **IDEs & Compilers:** Eclipse IDE, various MCU toolchains
* **Model-Base Designing :** XMl tools