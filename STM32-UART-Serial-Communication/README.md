# UART-Based Serial Communication System using STM32

Packet-based serial communication between an STM32 NUCLEO-F401RE and a PC, using USART2 and the STM32 HAL library.

## Hardware / Software
- STM32 NUCLEO-F401RE (ST-LINK virtual COM port over USB), STM32CubeIDE, Embedded C, HAL, Python 3 with pyserial for the test script

## Configuration
USART2, PA2 (TX), PA3 (RX), 115200 baud, 8 data bits, no parity, 1 stop bit

## Packet format
`[0xAA] [CMD] [LEN] [DATA x LEN] [CHK]` where CHK is the XOR of CMD, LEN and all data bytes.

| CMD | Meaning | Reply |
|---|---|---|
| 0x01 | PING | ACK (0x06) |
| 0x02 | ECHO | same data back |
| other / bad checksum | invalid | NACK (0x15) |


## Status
Packet parser logic tested on a PC with a simulated UART.
