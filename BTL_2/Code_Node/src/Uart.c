/*
 * Uart.c
 *
 *  Created on: Oct 12, 2025
 *      Author: chisn
 */
#include "hal_data.h"
#define ICU_SCI5_Rx_IRQn (IRQn_Type) 3
#define ICU_SCI5_Tx_IRQn (IRQn_Type) 4
#define UART_TIMEOUT_MS 200   // timeout 100 ms

volatile const char *uart5_tx_buf;
volatile uint16_t uart5_tx_pos;
volatile uint16_t uart5_tx_len;

/* Hàm khởi tạo truyền chuỗi */
void Uart_Send_String_Interrupt(const char *str)
{
    uart5_tx_buf = str;
    uart5_tx_pos = 0;

    /* Đếm độ dài chuỗi */
    while (str[uart5_tx_len]) uart5_tx_len++;

    /* Gửi ký tự đầu tiên */
    R_SCI5->TDR = uart5_tx_buf[uart5_tx_pos++];

    /* Cho phép ngắt TXI */
    R_SCI5->SCR_b.TIE = 1;
}
void UART5_Rx_Handler_Interrupt(void){
    R_ICU->IELSR_b[3].IR=0;
    char c = R_SCI5->RDR_b.RDR;
    //R_PORT6->PODR_b.PODR9 ^=1;
    R_SCI5->TDR_b.TDR = c;
}
void UART5_Tx_Handler_Interrupt(void){
    R_ICU->IELSR_b[4].IR=0;
    R_PORT6->PODR_b.PODR9 ^=1;

    /* Gửi ký tự tiếp theo nếu còn */
    if (uart5_tx_pos < uart5_tx_len)
    {
        R_SCI5->TDR = uart5_tx_buf[uart5_tx_pos++];
    }
    else
    {
        /* Hết chuỗi -> tắt ngắt TXI */
        R_SCI5->SCR_b.TIE = 0;
        uart5_tx_len = 0;
    }

}
void Uart5_Send_Char(char c)
{
    /* Chờ đến khi TDR rỗng (TDRE = 1) */
    while (R_SCI5->SSR_b.TDRE == 0);

    /* Ghi ký tự vào thanh ghi TDR */
    R_SCI5->TDR = c;
}
char Uart5_Receive_Char(void)
{
    /* Chờ có dữ liệu (RDRF = 1) */
    while (R_SCI5->SSR_b.RDRF == 0);

    /* Đọc ký tự từ RDR */
    return (char)R_SCI5->RDR_b.RDR;
}

void Uart5_Send_String(const char *str)
{
    while (*str)
    {
        Uart5_Send_Char(*str);   // gửi từng ký tự
        str++;
    }
}

char Uart5_Receive_Char_Timeout(void)
{
    uint32_t count = 0;

    // Chờ dữ liệu đến hoặc timeout
    while (R_SCI5->SSR_b.RDRF == 0)
    {
        R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS); // delay 1 ms
        count++;
        if(count >= UART_TIMEOUT_MS)
        {
            return 0;  // timeout
        }
    }

    // Có dữ liệu → đọc và trả về ký tự
    return (char)R_SCI5->RDR_b.RDR;
}

int UART_Handshake_Timeout(void)
{
    char rx_buf[16];
    int rx_pos;

    for(int i = 0; i < 5; i++)
    {
        // Gửi Handshake
        Uart5_Send_String("Handshake\n");

        // Reset buffer
        memset(rx_buf, 0, sizeof(rx_buf));
        rx_pos = 0;

        // Đọc tối đa 1000 ký tự (hoặc timeout)
        for(int j = 0; j < 10; j++)
        {
            char c = Uart5_Receive_Char_Timeout();

            if(c == 0)
            {
                // Timeout, coi như không có ký tự → tiếp tục vòng đọc
                continue;
            }

            if(c == '\n' || c == '\r')
            {
                rx_buf[rx_pos] = '\0';
                if(strstr(rx_buf, "ACK") != NULL) // hoặc 'A' nếu bạn muốn
                {
                    return 1; // handshake thành công
                }
                rx_pos = 0; // reset buffer
            }
            else
            {
                if(rx_pos < sizeof(rx_buf) - 1)
                    rx_buf[rx_pos++] = c;
            }
        }

        // Delay giữa các lần handshake
        R_BSP_SoftwareDelay(100, BSP_DELAY_UNITS_MILLISECONDS);
    }

    // Không nhận được ACK sau 10 lần
    return 0;
}
int UART_Handshake_Old(void)
{
    char rx_buf[16];
    int rx_pos;

    for(int i = 0; i < 10; i++)
    {
        // Gửi Handshake
        Uart5_Send_String("Handshake\n");

        // Reset buffer
        memset(rx_buf, 0, sizeof(rx_buf));
        rx_pos = 0;

        // Chờ tối đa ~100ms (khoảng 1000 ký tự max)
        for(int timeout = 0; timeout < 1000; timeout++)
        {
            char c = Uart5_Receive_Char();

            if(c == '\n' || c == '\r')
            {
                rx_buf[rx_pos] = '\0';
                if(strstr(rx_buf, "ACK") != NULL)
                {
                    // Nhận ACK thành công
                    return 1;
                }
                rx_pos = 0; // reset để đọc dòng tiếp theo
            }
            else
            {
                if(rx_pos < sizeof(rx_buf) - 1)
                    rx_buf[rx_pos++] = c;
            }
        }

        // Delay giữa các lần handshake
        R_BSP_SoftwareDelay(100, BSP_DELAY_UNITS_MILLISECONDS);
    }

    // Không nhận được ACK sau 10 lần
    return 0;
}
void Uart_Init(void)
{
    /* Bật module SCI5 */
    R_MSTP->MSTPCRB_b.MSTPB26 = 0;

    /* Tắt Tx, Rx trước khi cấu hình */
    R_SCI5->SCR = 0;

    /* Chọn chế độ UART (async) */
    R_SCI5->SMR_b.CM   = 0;      // Async
    R_SCI5->SCMR_b.CHR1 = 1;     // 8-bit data
    R_SCI5->SMR_b.CHR  = 0;
    R_SCI5->SMR_b.PE   = 0;      // No parity
    R_SCI5->SMR_b.STOP = 0;      // 1 stop bit

    /* Clock = PCLKA = 100MHz
     * CKS = 1 → divisor = 4
     * BRR = 80
     * Baud = 100M / (64 × (BRR + 1)) = 9600
     */
    R_SCI5->SMR_b.CKS = 0b01;
    R_SCI5->BRR_b.BRR = 80;

    /* Cấu hình PIN P50 (TX) và P51 (RX) sang mode ngoại vi (SCI5) */
    R_PMISC->PWPR_b.B0WI = 0;
    R_PMISC->PWPR_b.PFSWE = 1;

    R_PFS->PORT[5].PIN[01].PmnPFS_b.PMR  = 1;   // P51 RX
    R_PFS->PORT[5].PIN[01].PmnPFS_b.PSEL = 0b00101;

    R_PFS->PORT[5].PIN[02].PmnPFS_b.PMR  = 1;   // P52 TX
    R_PFS->PORT[5].PIN[02].PmnPFS_b.PSEL = 0b00101;

    /* Tắt ngắt (vì ta dùng polling) */
    R_SCI5->SCR_b.RIE = 0;     // Disable RX interrupt
    R_SCI5->SCR_b.TIE = 0;     // Disable TX interrupt
    R_SCI5->SCR_b.RE  = 1;     // Enable receiver
    R_SCI5->SCR_b.TE  = 1;     // Enable transmitter
}

/*
 * PCLKA 100Mhz , n = 1, N = 80, baud rate = 9600
 * SCI5-->UART5-->J20 (nhớ nối dây micro vào J20 nhó)
 */
