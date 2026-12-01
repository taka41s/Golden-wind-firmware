#include "stm32l4xx_hal.h"
#include "stdint.h"

#include "driver/timer.h"

void buzzer_play(uint16_t frequency){

}

static uint16_t calculate_freq(uint16_t TimFreq, uint16_t PSC, uint16_t ARR){
  if(TimFreq == NULL || PSC == NULL || ARR == NULL){
    return;
  }

  uint16_t result = TimFreq / ((PSC + 1 ) * (ARR + 1));

  return result;
}

static uint16_t driver_buzzer_calculate_signal_period()
