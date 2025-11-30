#include "timer.h"
#include "hal_data.h"

#define AGT0_IRQn   (IRQn_Type) 0  // ánh xạ IRQ số 0 → AGT0 underflow

/* =============================
 *  AGT0 Underflow IRQ Handler
 * ============================= */
void AGT0_Underflow_Handler(void)
{
    /* Xóa cờ underflow */
    R_ICU->IELSR_b[0].IR = 0;
    R_AGT0->AGT16.CTRL.AGTCR_b.TUNDF = 0;

    /* Toggle LED2 (P602) */
    R_PORT6->PODR_b.PODR2 ^= 1;

    /* Reload counter */
    R_AGT0->AGT16.AGT = 0x4000;
}


/* =============================
 *     Khởi tạo Timer AGT0
 * ============================= */
void timer_init(void)
{
    /* Bật module AGT0 */
    R_MSTP->MSTPCRD_b.MSTPD3 = 0;

    /* Chọn Timer Mode */
    R_AGT0->AGT16.CTRL.AGTMR1_b.TMOD = 0;

    R_AGT0->AGT16.CTRL.AGTMR1_b.TCK = 0b100;

    /* Prescaler CKS = 0 → chia 1 */
    R_AGT0->AGT16.CTRL.AGTMR2_b.CKS = 0;

    /* Nạp giá trị đếm (half-period của LED) */
    R_AGT0->AGT16.AGT = 0x4000;

    /* Mở khóa cấu hình Secure -> NonSecure */
    R_SYSTEM->PRCR = (0xA5u << 8) | (1 << 4);
    R_CPSCU->ICUSARG_b.SAIELSRn &= ~(0b1);
    NVIC->ITNS[0] &= ~(0b1);

    /* Ánh xạ IRQ AGT0 underflow vào IELSR0 */
    R_ICU->IELSR[0] = 0x040;  // vector số 0x40 = AGT0 underflow

    /* Cấu hình NVIC */
    NVIC_SetPriority(AGT0_IRQn, 3);
    NVIC_EnableIRQ(AGT0_IRQn);
    NVIC_SetVector(AGT0_IRQn, (uint32_t) &AGT0_Underflow_Handler);

    /* Start timer */
    R_AGT0->AGT16.CTRL.AGTCR_b.TSTART = 1;
}
