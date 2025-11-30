#include "hal_data.h"
#include "systick_timer.h"

void hal_entry(void)
{
    /* Cấu hình P602 là output (LED2) */
    R_PORT6->PDR_b.PDR2 = 1;    // LED2 output

    /* Tắt LED2 ban đầu */
    R_PORT6->PODR_b.PODR2 = 0;

    /* Khởi tạo SysTick 1 ms */
    systick_init();

    uint32_t last_toggle = 0;

    while (1)
    {
        uint32_t now = systick_get_ms();

        /* Mỗi 500 ms thì đổi trạng thái LED2 */
        if ((now - last_toggle) >= 500U)
        {
            last_toggle = now;
            R_PORT6->PODR_b.PODR2 ^= 1;   // toggle LED2
        }

    }
}
