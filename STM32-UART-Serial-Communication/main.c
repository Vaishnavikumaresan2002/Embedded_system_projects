#include "main.h"
#include <string.h>
#include <stdio.h>

UART_HandleTypeDef huart2;

uint8_t tx_message[] =
    "STM32 UART Communication Started\r\n";

uint8_t rx_data;

uint8_t response[] =
    "Received Data: ";

int main(void)
{
    HAL_Init();

    SystemClock_Config();

    MX_GPIO_Init();
    MX_USART2_UART_Init();

    // Send startup message
    HAL_UART_Transmit(&huart2,
                      tx_message,
                      strlen((char *)tx_message),
                      HAL_MAX_DELAY);

    while(1)
    {
        // Receive one character
        if(HAL_UART_Receive(&huart2,
                            &rx_data,
                            1,
                            1000) == HAL_OK)
        {
            // Send response message
            HAL_UART_Transmit(&huart2,
                              response,
                              strlen((char *)response),
                              HAL_MAX_DELAY);

            // Send received character back
            HAL_UART_Transmit(&huart2,
                              &rx_data,
                              1,
                              HAL_MAX_DELAY);

            // New line
            uint8_t newline[] = "\r\n";

            HAL_UART_Transmit(&huart2,
                              newline,
                              2,
                              HAL_MAX_DELAY);
        }
    }
}
