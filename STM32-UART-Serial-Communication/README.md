UART-Based Serial Communication System Using STM32

Project Overview

This project demonstrates UART serial communication using the STM32 NUCLEO-F401RE development board.

The microcontroller transmits messages to a computer and receives data through UART communication.

Hardware Requirements

- STM32 NUCLEO-F401RE
- USB Connection
- Computer

Software Requirements

- STM32CubeIDE
- Embedded C
- STM32 HAL Library
- Serial Terminal

Communication Configuration

- Peripheral: USART2
- TX Pin: PA2
- RX Pin: PA3
- Baud Rate: 115200
- Data Bits: 8
- Parity: None
- Stop Bits: 1

Working Principle

1. STM32 initializes USART2.
2. Microcontroller transmits a startup message.
3. Computer receives the message.
4. User sends a character through the serial terminal.
5. STM32 receives the character.
6. STM32 sends the received character back.

Key Concepts

- UART Communication
- Serial Data Transmission
- Serial Data Reception
- GPIO Configuration
- STM32 HAL Programming

Applications

- Embedded System Communication
- Device Monitoring
- Microcontroller Debugging
- Serial Data Exchange

Project Status

Source code prepared.
Compilation and hardware testing pending.

Author

Vaishnavi

Programming Language

Embedded C
