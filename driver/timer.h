#include "stm32l4xx_hal.h"

#define TIM_CLOCK_HZ 4000000U
#define TIM_COUNTER_HZ 1000000U

HAL_StatusTypeDef driver_timer_pwm_mode_timer_init(void);
void driver_timer_start_tim_pwm(void);
void driver_timer_stop_tim_pwm(void);
void driver_timer_set_frequency(uint32_t frequency_hz);
