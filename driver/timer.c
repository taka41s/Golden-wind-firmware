#include "driver/timer.h"

#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_tim.h"

static TIM_HandleTypeDef m_tim_handler = {
    .Instance = TIM2,
    .Init = {
        .Prescaler = (TIM_CLOCK_HZ / TIM_COUNTER_HZ) - 1,
        .CounterMode = TIM_COUNTERMODE_UP,
        .Period = 999,
        .ClockDivision = TIM_CLOCKDIVISION_DIV1,
        .AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE,
    },
};

TIM_OC_InitTypeDef m_config = {
  .OCMode = TIM_OCMODE_PWM1,
  .Pulse = 500,
  .OCPolarity = TIM_OCPOLARITY_HIGH,
  .OCFastMode = TIM_OCFAST_DISABLE,
};

HAL_StatusTypeDef driver_timer_pwm_mode_timer_init(void)
{
    __HAL_RCC_TIM2_CLK_ENABLE();

    HAL_StatusTypeDef status =
        HAL_TIM_PWM_Init(&m_tim_handler);

    if (status != HAL_OK)
        return status;

    return HAL_TIM_PWM_ConfigChannel(
        &m_tim_handler,
        &m_config,
        TIM_CHANNEL_1
    );
}

void driver_timer_start_tim_pwm(void){
  HAL_TIM_PWM_Start(&m_tim_handler, TIM_CHANNEL_1);
}

void driver_timer_stop_tim_pwm(void){
  HAL_TIM_PWM_Stop(&m_tim_handler, TIM_CHANNEL_1);
}

void driver_timer_set_frequency(uint32_t frequency_hz)
{
    if (frequency_hz == 0 ||
        frequency_hz > TIM_COUNTER_HZ / 2)
        return;

    uint32_t period = TIM_COUNTER_HZ / frequency_hz;

    __HAL_TIM_SET_AUTORELOAD(
        &m_tim_handler,
        period - 1
    );

    __HAL_TIM_SET_COMPARE(
        &m_tim_handler,
        TIM_CHANNEL_1,
        period / 2
    );

    HAL_TIM_GenerateEvent(
        &m_tim_handler,
        TIM_EVENTSOURCE_UPDATE
    );
}

