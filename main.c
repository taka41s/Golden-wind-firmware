#include "stm32l4xx_hal.h"
#include "driver/buzzer.h"
#include "driver/timer.h"

typedef struct {
    uint16_t frequency;
    uint16_t duration_ms;
} Note;

static const Note melody[] = {
    {330, 150},
    {392, 150},
    {440, 300},
    {0,   100}, // Silence
    {523, 150},
    {494, 300},
};

void SysTick_Handler(void)
{
    HAL_IncTick();
}

int main(void)
{
    HAL_Init();

    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {0};
    gpio.Pin = GPIO_PIN_0;
    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &gpio);

    while (1) {
        // HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_SET);
        // HAL_Delay(2);

        // HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_RESET);
        // HAL_Delay(2);
    }
}



