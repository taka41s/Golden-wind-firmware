#include "stm32l4xx_hal.h"

#include "driver/buzzer.h"
#include "driver/timer.h"

void driver_buzzer_play(BuzzerNote note){

  if(note.duration_ms == 0){
    return;
  }

  if (note.frequency == 0) {
    driver_timer_stop_tim_pwm();
    HAL_Delay(note.duration_ms);
    return;
  }

  driver_timer_set_frequency(note.frequency);
  driver_timer_start_tim_pwm();

  HAL_Delay(note.duration_ms);

  driver_timer_stop_tim_pwm();
}

void driver_buzzer_stop(void){
  driver_timer_stop_tim_pwm();
}
