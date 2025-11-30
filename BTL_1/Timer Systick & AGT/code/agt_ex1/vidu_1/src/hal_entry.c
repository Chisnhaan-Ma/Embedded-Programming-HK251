#include "hal_data.h"

/* Số lần timer hết kỳ (wrap về 0) trước khi đổi trạng thái LED.
 * - 1  -> đổi trạng thái mỗi 0.5 s  (chu kỳ nháy = 1 s)
 * - 2  -> đổi trạng thái mỗi 1.0 s  (chu kỳ nháy = 2 s)
 * - 4  -> đổi trạng thái mỗi 2.0 s  (chu kỳ nháy = 4 s)
 * - 8  -> đổi trạng thái mỗi 4.0 s  (chu kỳ nháy = 8 s)
 * (với Period FSP = 500 ms)
 */
#define WRAPS_PER_TOGGLE   8

void hal_entry(void)
{
    fsp_err_t      err;
    timer_status_t status;
    bool           prev_is_zero = false;
    uint32_t       wrap_count   = 0;

    /* Đảm bảo P609 là output */
    R_PORT6->PDR_b.PDR9 = 1;        /* 1 = output */

    /* Ban đầu tắt LED3 (active-low: 1 = OFF) */
    R_PORT6->PODR_b.PODR9 = 1;

    /***** 1. Mở AGT0 với cấu hình trong FSP *****/
    err = g_timer0.p_api->open(g_timer0.p_ctrl, g_timer0.p_cfg);
    if (FSP_SUCCESS != err)
    {
        /* Có lỗi thì chỉ kẹt lại ở đây, không điều khiển LED báo lỗi */
        while (1)
        {
            __NOP();
        }
    }

    /***** 2. Start AGT0 (chỉ truyền p_ctrl, không có p_cfg) *****/
    err = g_timer0.p_api->start(g_timer0.p_ctrl);
    if (FSP_SUCCESS != err)
    {
        while (1)
        {
            __NOP();
        }
    }

    /***** 3. Vòng lặp chính: đếm số lần counter về 0 *****/
    while (1)
    {
        /* Đọc trạng thái timer qua API FSP */
        g_timer0.p_api->statusGet(g_timer0.p_ctrl, &status);

        bool is_zero = (status.counter == 0U);

        /* Khi counter vừa chuyển từ !=0 sang =0 => hết 1 period (500 ms) */
        if (is_zero && !prev_is_zero)
        {
            wrap_count++;

            if (wrap_count >= WRAPS_PER_TOGGLE)
            {
                wrap_count = 0;
                /* Đủ WRAPS_PER_TOGGLE lần -> đổi trạng thái LED3 */
                R_PORT6->PODR_b.PODR9 ^= 1;
            }
        }

        prev_is_zero = is_zero;
    }
}
