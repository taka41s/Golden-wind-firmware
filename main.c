#include <stddef.h>
#include "stm32l4xx_hal.h"
#include "driver/buzzer.h"
#include "driver/timer.h"

#define MELODY_BPM 105U
#define NOTE_GAP_MS 25U

typedef struct {
    uint16_t frequency;
    uint8_t sixteenths;
} MelodyStep;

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
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    gpio.Alternate = GPIO_AF1_TIM2;
    HAL_GPIO_Init(GPIOA, &gpio);

    driver_timer_pwm_mode_timer_init();

    // https://flat.io/score/5d730513ae9b7e23cfb6c087-giorno-s-theme-meme-piano-part
    static const MelodyStep golden_wind[] = {
      // Tempo 3
      {740, 6}, {587, 6}, {0, 2}, {587, 1}, {659, 1},
      // Tempo 4
      {698, 3}, {659, 1}, {659, 2}, {587, 2},
      {554, 3}, {587, 1}, {587, 2}, {659, 2},
      // Tempo 5
      {740, 4}, {587, 2}, {988, 2}, {988, 4}, {494, 2}, {554, 2},
      // Tempo 6
      {587, 3}, {659, 1}, {659, 2}, {587, 2},
      {554, 3}, {880, 1}, {880, 2}, {784, 2},
      // Tempo 7
      {740, 6}, {587, 6}, {0, 2}, {587, 1}, {659, 1},
      // Tempo 8
      {698, 3}, {659, 1}, {659, 2}, {587, 2},
      {554, 3}, {587, 1}, {587, 2}, {659, 2},
      // Tempo 9
      {740, 6}, {988, 6}, {988, 2}, {1109, 2},
      // Tempo 10
      {1175, 3}, {784, 1}, {784, 2}, {740, 2},
      {740, 3}, {1175, 1}, {1175, 2}, {932, 2},
      // Tempo 11
      {988, 4}, {0, 12},
    };

    while (1) {
      for (size_t i = 0; i < sizeof(golden_wind) / sizeof(golden_wind[0]); ++i) {
        uint32_t duration_ms =
            60000U * golden_wind[i].sixteenths / (MELODY_BPM * 4U);

        if (golden_wind[i].frequency == 0) {
          driver_buzzer_play((BuzzerNote){0, duration_ms});
        } else {
          driver_buzzer_play((BuzzerNote){golden_wind[i].frequency,
                                          duration_ms - NOTE_GAP_MS});
          driver_buzzer_play((BuzzerNote){0, NOTE_GAP_MS});
        }
      }
    }
}







