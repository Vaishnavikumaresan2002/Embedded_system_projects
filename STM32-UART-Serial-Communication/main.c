/*
 * Corrected user code: UART-Based Serial Communication System (STM32 NUCLEO-F401RE, HAL)
 * Adds a framed packet protocol on top of your original echo program.
 *
 * Packet: [0xAA] [CMD] [LEN] [DATA x LEN] [CHK]     CHK = XOR of CMD, LEN and all DATA bytes
 * CMD 0x01 PING -> reply ACK (0x06)    CMD 0x02 ECHO -> reply same data
 * Bad checksum / bad length / unknown command -> reply NACK (0x15)
 *
 * SETUP: STM32CubeIDE -> New project from NUCLEO-F401RE board (default peripherals). USART2 is
 * already 115200 8N1 on PA2/PA3. Paste each block into the matching USER CODE markers in main.c.
 */

/* ---------- paste into: USER CODE BEGIN Includes ---------- */
#include <string.h>
#include <stdint.h>

/* ---------- paste into: USER CODE BEGIN PD ---------- */
#define START_BYTE 0xAA
#define CMD_PING   0x01
#define CMD_ECHO   0x02
#define RSP_ACK    0x06
#define RSP_NACK   0x15
#define MAX_DATA   32

/* ---------- paste into: USER CODE BEGIN 0 ---------- */
static void send_packet(uint8_t cmd, const uint8_t *data, uint8_t len)
{
    uint8_t buf[4 + MAX_DATA];
    uint8_t chk = cmd ^ len;
    buf[0] = START_BYTE; buf[1] = cmd; buf[2] = len;
    for (uint8_t i = 0; i < len; i++) { buf[3 + i] = data[i]; chk ^= data[i]; }
    buf[3 + len] = chk;
    HAL_UART_Transmit(&huart2, buf, (uint16_t)(4 + len), HAL_MAX_DELAY);
}

/* Returns 1 = valid packet, 0 = invalid packet, -1 = nothing received (timeout) */
static int receive_packet(uint8_t *cmd, uint8_t *data, uint8_t *len)
{
    uint8_t b = 0;

    /* wait for the start byte; ignore any other byte (this resynchronises after noise) */
    if (HAL_UART_Receive(&huart2, &b, 1, 1000) != HAL_OK) return -1;
    if (b != START_BYTE) return -1;

    if (HAL_UART_Receive(&huart2, cmd, 1, 100) != HAL_OK) return 0;
    if (HAL_UART_Receive(&huart2, len, 1, 100) != HAL_OK) return 0;
    if (*len > MAX_DATA) return 0;                      /* protect the buffer from overflow */

    uint8_t chk = *cmd ^ *len;
    for (uint8_t i = 0; i < *len; i++)
    {
        if (HAL_UART_Receive(&huart2, &data[i], 1, 100) != HAL_OK) return 0;
        chk ^= data[i];
    }
    if (HAL_UART_Receive(&huart2, &b, 1, 100) != HAL_OK) return 0;
    return (b == chk) ? 1 : 0;
}

/* ---------- paste into: USER CODE BEGIN 2 (before the while loop) ---------- */
    uint8_t startup[] = "STM32 UART Communication Started\r\n";
    HAL_UART_Transmit(&huart2, startup, strlen((char *)startup), HAL_MAX_DELAY);

/* ---------- paste into: USER CODE BEGIN WHILE (inside while(1)) ---------- */
    uint8_t cmd, len, data[MAX_DATA];
    int r = receive_packet(&cmd, data, &len);
    if (r == 1)
    {
        if (cmd == CMD_PING)      send_packet(RSP_ACK, 0, 0);
        else if (cmd == CMD_ECHO) send_packet(CMD_ECHO, data, len);
        else                      send_packet(RSP_NACK, 0, 0);
    }
    else if (r == 0)
    {
        send_packet(RSP_NACK, 0, 0);                    /* tell the host to resend */
    }
