#include "hal_data.h"
#include "systick_timer.h"

/* Biến đếm mili-giây toàn cục */
static volatile uint32_t g_ms_ticks = 0U;

/* Hàm khởi tạo SysTick: tạo tick 1 ms */
void systick_init(void)
{
    /* Lấy tần số clock lõi (ICLK) do FSP/CMSIS cung cấp */
    uint32_t core_clock_hz = SystemCoreClock;

    /* Số tick cho 1 ms */
    uint32_t reload = (core_clock_hz / 1000U) - 1U;

    /* Nạp giá trị reload (24 bit) */
    SysTick->LOAD = reload & 0x00FFFFFFUL;

    /* Clear counter hiện tại và COUNTFLAG */
    SysTick->VAL = 0U;

    /* Chọn clock nguồn = CPU clock, bật interrupt, bật counter
     * CTRL bit:
     *  [2] CLKSOURCE = 1 (ICLK)
     *  [1] TICKINT   = 1 (enable interrupt)
     *  [0] ENABLE    = 1 (start)
     */
    SysTick->CTRL = (1UL << SysTick_CTRL_CLKSOURCE_Pos) |
                    (1UL << SysTick_CTRL_TICKINT_Pos)   |
                    (1UL << SysTick_CTRL_ENABLE_Pos);
}

/* Hàm đọc số mili-giây đã trôi qua */
uint32_t systick_get_ms(void)
{
    return g_ms_ticks;
}

/* ===== SysTick Exception Handler ===== */
void SysTick_Handler(void)
{
    g_ms_ticks++;  /* Tăng mỗi 1 ms */
}
