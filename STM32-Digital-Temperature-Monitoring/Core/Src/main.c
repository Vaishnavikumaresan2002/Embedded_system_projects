
#include "main.h"
#include <stdio.h>
#include <string.h>

ADC_HandleTypeDef hadc1;
UART_HandleTypeDef huart2;

uint32_t adc_value;
float voltage;
float temperature;

char message[80];

float Read_Temperature(void)
{
    HAL_ADC_Start(&hadc1);

    if(HAL_ADC_PollForConversion(&hadc1, 100) != HAL_OK)
    {
        HAL_ADC_Stop(&hadc1);
        return -999.0f;
    }

    adc_value = HAL_ADC_GetValue(&hadc1);

    HAL_ADC_Stop(&hadc1);

    voltage = (adc_value * 3.3f) / 4095.0f;

    temperature = ((voltage - 0.76f) / 0.0025f) + 25.0f;

    return temperature;
}

int main(void)
{
    HAL_Init();

    SystemClock_Config();

    MX_GPIO_Init();
    MX_ADC1_Init();
    MX_USART2_UART_Init();

    while(1)
    {
        temperature = Read_Temperature();

        if(temperature != -999.0f)
        {
            sprintf(message,
                    "Temperature: %.2f C\r\n",
                    temperature);
        }
        else
        {
            sprintf(message, "ADC Conversion Error\r\n");
        }

        HAL_UART_Transmit(&huart2,
                          (uint8_t *)message,
                          strlen(message),
                          HAL_MAX_DELAY);

        HAL_Delay(1000);
    }
}
