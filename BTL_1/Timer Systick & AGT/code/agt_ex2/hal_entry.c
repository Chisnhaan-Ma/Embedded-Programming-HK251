#include "hal_data.h"
#include "timer.h"

void hal_entry(void)
{
    /* Cấu hình P602 là output */
    R_PORT6->PDR_b.PDR2 = 1;   // LED2

    timer_init();

    while (1)
    {
    }
}
