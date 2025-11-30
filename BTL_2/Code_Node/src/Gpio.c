/*
 * Gpio.c
 *
 *  Created on: Oct 12, 2025
 *      Author: chisn
 */
#include "hal_data.h"
void Gpio_Init (void){
    R_PORT6->PCNTR1 = (1<<1); //Cấu hình output
    R_PORT6->PCNTR1 = (1<<9);
    R_PORT6->PDR_b.PDR10 = 1; //P610 <-- LED Red

    //R_PORT6->PODR_b.PODR9 =1;
}


