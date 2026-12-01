#include "stdint.h"

typedef struct {
    uint16_t frequency;
    uint32_t duration_ms;
} BuzzerNote;

void driver_buzzer_play(BuzzerNote note);
void driver_buzzer_stop(void);