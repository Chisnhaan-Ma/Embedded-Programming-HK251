#include "hal_data.h"
#define ICU_AGT0_IRQn (IRQn_Type) 0
#define ICU_AGTA0_IRQn (IRQn_Type) 1
#define ICU_AGTB0_IRQn (IRQn_Type) 2
#define ICU_SCI5_Rx_IRQn (IRQn_Type) 3
#define ICU_SCI5_Tx_IRQn (IRQn_Type) 4

    volatile uint32_t ms_ticks = 0;  // Biến đếm mili-giây

    // Hàm ngắt SysTick (tự động được gọi mỗi khi SysTick hết hạn)
    void SysTick_Handler(void) {
        ms_ticks++;
    }
    void delay_ms(uint32_t ms) {
        uint32_t start = ms_ticks;
        while ((ms_ticks - start) < ms); // Chờ đủ ms
    }

    // Hàm khởi tạo SysTick
    void systick_init(uint32_t tick_hz) {
        uint32_t reload = (SystemCoreClock / tick_hz) - 1;
        SysTick->LOAD  = reload;          // Nạp giá trị reload
        SysTick->VAL   = 0;               // Reset counter
        SysTick->CTRL  = SysTick_CTRL_CLKSOURCE_Msk |  // Chọn CPU clock
                         SysTick_CTRL_TICKINT_Msk   |  // Cho phép ngắt
                         SysTick_CTRL_ENABLE_Msk;     // Bật SysTick-
    }

    void System_ClockInit(void){
        /* Mở khóa thanh ghi bảo vệ */
        R_SYSTEM->PRCR = 0xA50B;

        /* Đặt PCLKA = ICLK / 2  → 60 MHz (nếu ICLK = 120 MHz từ PLL) */
        R_SYSTEM->SCKDIVCR_b.PCKA = 1;   // divide by 2
        R_SYSTEM->SCKDIVCR_b.ICK  = 0;   // ICLK = PLL /1 (120 MHz)
        R_SYSTEM->SCKDIVCR_b.BCK  = 1;   // Bus clock /2
        R_SYSTEM->SCKDIVCR_b.FCK  = 1;   // Flash clock /2

        /* Khóa lại */
        R_SYSTEM->PRCR = 0xA500;
    }
    void AGT0_Handler(void){
        R_ICU->IELSR_b[0].IR=0;
        R_AGT0->AGT16.CTRL.AGTCR_b.TUNDF = 0;
        Uart_Send_String("Hello from AGT0 Interrupt mode!\r\n");
    }

    void AGTA0_Handler(void){
        R_ICU->IELSR_b[1].IR=0;
        R_AGT0->AGT16.CTRL.AGTCR_b.TCMAF = 0;
        Uart_Send_String("Read sensor 2\r\n");
        READ_ICP10101();
        }

    void AGTB0_Handler(void){
        R_ICU->IELSR_b[2].IR=0;
        R_AGT0->AGT16.CTRL.AGTCR_b.TCMBF = 0;
        Uart_Send_String("Read sensor 1\r\n");
        READ_HS3001();
        }

    void Timer_Init (void){
        R_MSTP->MSTPCRD_b.MSTPD3 = 0; // Enable module AGT
        R_AGT0->AGT16.CTRL.AGTMR1_b.TMOD=0; // mode timer
        R_AGT0->AGT16.CTRL.AGTMR1_b.TCK =0b100; //chọn clock
        R_AGT0->AGT16.CTRL.AGTMR2_b.CKS =0; //chọn scale chia 1
        R_AGT0->AGT16.AGT = 0x4000;
        R_AGT0->AGT16.CTRL.AGTCMSR_b.TCMEA = 1;
        R_AGT0->AGT16.CTRL.AGTCMSR_b.TCMEB = 1;
        R_AGT0->AGT16.AGTCMA = 0x2000;
        R_AGT0->AGT16.AGTCMB = 0x1000;


        R_SYSTEM->PRCR = (0xA5u<<8)|(1<<4); // mở khóa SAIELSRn
        R_CPSCU->ICUSARG_b.SAIELSRn &= ~((uint32_t)0b111); // secure vùng ICU cho 3 handler
        NVIC->ITNS[0] &= ~((uint32_t)0b111); // secure vùng NVIC

        R_ICU->IELSR[0]|=0x040;
        NVIC_SetPriority(ICU_AGT0_IRQn, 3);
        NVIC_EnableIRQ(ICU_AGT0_IRQn);
        NVIC_SetVector(ICU_AGT0_IRQn, (uint32_t)&AGT0_Handler);
        R_ICU->IELSR[1]|=0x041;
        NVIC_SetPriority(ICU_AGTA0_IRQn, 4);
        NVIC_EnableIRQ(ICU_AGTA0_IRQn);
        NVIC_SetVector(ICU_AGTA0_IRQn, (uint32_t)&AGTA0_Handler);
        R_ICU->IELSR[2]|=0x042;

        NVIC_SetPriority(ICU_AGTB0_IRQn, 5);
        NVIC_EnableIRQ(ICU_AGTB0_IRQn);
        NVIC_SetVector(ICU_AGTB0_IRQn, (uint32_t)&AGTB0_Handler);

        R_AGT0->AGT16.CTRL.AGTCR_b.TSTART=1;
    }
