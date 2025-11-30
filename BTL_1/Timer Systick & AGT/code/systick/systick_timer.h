#ifndef SYSTICK_TIMER_H_
#define SYSTICK_TIMER_H_

#include <stdint.h>

void systick_init(void);
uint32_t systick_get_ms(void);

#endif /* SYSTICK_TIMER_H_ */
