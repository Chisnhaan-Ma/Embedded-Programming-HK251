/*
 * RTC.c
 *
 *  Created on: Nov 23, 2025
 *      Author: chisn
 */
#include "hal_data.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

/*
#define RTC_BASE        0x40083000UL


#define RTC_R64CNT_OFF  0x00
#define RTC_RSECCNT_OFF 0x02
#define RTC_RMINCNT_OFF 0x04
#define RTC_RHRCNT_OFF  0x06
#define RTC_RDAYCNT_OFF 0x0A
#define RTC_RMONCNT_OFF 0x0C
#define RTC_RYRCNT_OFF  0x0E
#define RTC_RCR2_OFF    0x24

#include <stdint.h>

#define RTC_BASE        0x40083000UL
#define RCR1_OFF        0x20
#define RCR2_OFF        0x24
#define RCR3_OFF        0x28
#define RCR4_OFF        0x28
*/

void rtc_init(void){
    R_SYSTEM->PRCR = 0xA501;
    R_SYSTEM->LOCOCR_b.LCSTP = 0;
    R_SYSTEM->PRCR = 0xA500;
    R_RTC->RCR2_b.START = 0;
    while(R_RTC->RCR2_b.START == 0){}
    R_RTC->RCR4_b.RCKSEL = 1;
    R_RTC->RFRH_b.RFC16 = 0;
    R_RTC->RFRL_b.RFC = 0x00FF;

    for (volatile int i = 0; i < 100000; i++);

    R_RTC->RCR2_b.CNTMD = 0;
    while(R_RTC->RCR2_b.CNTMD) {}

    R_RTC->RCR2_b.RESET = 1;
    while(R_RTC->RCR2_b.RESET == 1) {}
}



/* Ví dụ sử dụng trong rtc_set_time */
void rtc_set_time(int year_tens, int year_ones,
        int month_tens,int month_ones,
        int day_tens, int day_ones,
        int hour_tens,int hour_ones,
        int minute_tens, int minute_ones)
{
    R_RTC->RYRCNT_b.YR10   = year_tens;
    for (volatile int i = 0; i < 1000; i++);
    R_RTC->RYRCNT_b.YR1    = year_ones;

    R_RTC->RMONCNT_b.MON10  = month_tens;
    for (volatile int i = 0; i < 1000; i++);
    R_RTC->RMONCNT_b.MON1   = month_ones;

    R_RTC->RDAYCNT_b.DATE10 = day_tens;
    for (volatile int i = 0; i < 1000; i++);
    R_RTC->RDAYCNT_b.DATE1  = day_ones;

    R_RTC->RHRCNT_b.HR10    = hour_tens;
    for (volatile int i = 0; i < 1000; i++);
    R_RTC->RHRCNT_b.HR1     = hour_ones;

    R_RTC->RMINCNT_b.MIN10  = minute_tens;
    for (volatile int i = 0; i < 1000; i++);
    R_RTC->RMINCNT_b.MIN1   = minute_ones;
    R_RTC->RSECCNT_b.SEC10  = 0;
    R_RTC->RSECCNT_b.SEC1   = 0;

    /* Bật RTC */
    R_RTC->RCR2_b.START = 1;
    while(!R_RTC->RCR2_b.START) {}
}

void rtc_get_time(char *str_time)
{
    // Đọc từng thanh ghi chục và đơn vị
    uint8_t y_t  = R_RTC->RYRCNT_b.YR10;
    uint8_t y_u  = R_RTC->RYRCNT_b.YR1;
    uint8_t mo_t = R_RTC->RMONCNT_b.MON10;
    uint8_t mo_u = R_RTC->RMONCNT_b.MON1;
    uint8_t d_t  = R_RTC->RDAYCNT_b.DATE10;
    uint8_t d_u  = R_RTC->RDAYCNT_b.DATE1;
    uint8_t h_t  = R_RTC->RHRCNT_b.HR10;
    uint8_t h_u  = R_RTC->RHRCNT_b.HR1;
    uint8_t m_t  = R_RTC->RMINCNT_b.MIN10;
    uint8_t m_u  = R_RTC->RMINCNT_b.MIN1;
    uint8_t s_t  = R_RTC->RSECCNT_b.SEC10;
    uint8_t s_u  = R_RTC->RSECCNT_b.SEC1;

    // Ghép lại các giá trị BCD thành số
    int year   = 2000 + y_t * 10 + y_u;
    int month  = mo_t * 10 + mo_u;
    int day    = d_t  * 10 + d_u;
    int hour   = h_t  * 10 + h_u;
    int minute = m_t  * 10 + m_u;
    int second = s_t  * 10 + s_u;

    // Tạo chuỗi định dạng "YYYY-MM-DD HH:MM:SS"
    sprintf(str_time, "%04d-%02d-%02d %02d:%02d:%02d",
            year, month, day, hour, minute, second);
}
