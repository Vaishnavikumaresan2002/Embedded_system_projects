Digital Temperature Monitoring System Using STM32

Project Overview

This project measures the internal temperature of an STM32 microcontroller using its internal temperature sensor.

The ADC converts the sensor's analog voltage into a digital value. The microcontroller calculates the temperature and transmits the result through UART serial communication.

Hardware

- STM32 NUCLEO-F401RE
- Internal Temperature Sensor
- Built-in ADC
- UART Communication Interface

Software Requirements

- STM32CubeIDE
- Embedded C
- STM32 HAL Library

Concepts Used

- ADC (Analog to Digital Conversion)
- GPIO Configuration
- UART Communication
- Sensor Interfacing
- STM32 HAL Programming

Working Principle

1. Internal temperature sensor senses the microcontroller's die temperature.
2. ADC converts the analog voltage into a digital value.
3. STM32 processes the ADC result.
4. Temperature is calculated using the sensor characteristics.
5. UART transmits the temperature value to the serial monitor.

Expected Output

Temperature: 28.50 C

Temperature: 29.00 C

Temperature: 29.25 C

Illustrative output only.

Applications

- Embedded system monitoring
- Microcontroller temperature monitoring
- Industrial monitoring systems

Project Status

Source code prepared. Compilation and simulation pending.

Author

Vaishnavi

Programming Language

Embedded C
