#include <string.h>
#include <stdint.h>

#define START_BYTE 0xAA
#define CMD_PING   0x01
#define CMD_ECHO   0x02
#define RSP_ACK    0x06
#define RSP_NACK   0x15
#define MAX_DATA   32

static void send_packet(uint8_t cmd, const uint8_t *data, uint8_t len)
{
    uint8_t buf[4 + MAX_DATA];
    uint8_t chk = cmd ^ len;
    buf[0] = START_BYTE; buf[1] = cmd; buf[2] = len;
    for (uint8_t i = 0; i < len; i++) { buf[3 + i] = data[i]; chk ^= data[i]; }
    buf[3 + len] = chk;
    HAL_UART_Transmit(&huart2, buf, (uint16_t)(4 + len), HAL_MAX_DELAY);
}

static int receive_packet(uint8_t *cmd, uint8_t *data, uint8_t *len)
{
    uint8_t b = 0;

    if (HAL_UART_Receive(&huart2, &b, 1, 1000) != HAL_OK) return -1;
    if (b != START_BYTE) return -1;

    if (HAL_UART_Receive(&huart2, cmd, 1, 100) != HAL_OK) return 0;
    if (HAL_UART_Receive(&huart2, len, 1, 100) != HAL_OK) return 0;
    if (*len > MAX_DATA) return 0;                    

    uint8_t chk = *cmd ^ *len;
    for (uint8_t i = 0; i < *len; i++)
    {
        if (HAL_UART_Receive(&huart2, &data[i], 1, 100) != HAL_OK) return 0;
        chk ^= data[i];
    }
    if (HAL_UART_Receive(&huart2, &b, 1, 100) != HAL_OK) return 0;
    return (b == chk) ? 1 : 0;
}

    uint8_t startup[] = "STM32 UART Communication Started\r\n";
    HAL_UART_Transmit(&huart2, startup, strlen((char *)startup), HAL_MAX_DELAY);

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
        send_packet(RSP_NACK, 0, 0);                
    }
