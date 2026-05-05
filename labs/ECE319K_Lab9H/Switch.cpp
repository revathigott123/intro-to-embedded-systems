/*
 * Switch.cpp
 *
 *  Created on: Nov 5, 2023
 *      Author:
 */
#include <ti/devices/msp/msp.h>
#include "../inc/LaunchPad.h"
// LaunchPad.h defines all the indices into the PINCM table
void Switch_Init(void){
    // write this
  IOMUX->SECCFG.PINCM[PA25INDEX] = 0x00060081;  // rotate left
    IOMUX->SECCFG.PINCM[PA27INDEX] = 0x00060081;  // rotate right
    IOMUX->SECCFG.PINCM[PA24INDEX] = 0x00060081;  // language
}
// return current state of switches
uint32_t Switch_In(void){
    uint32_t data = GPIOA->DIN31_0;
    uint32_t left     = (data >> 25) & 1;  // PA25
    uint32_t right    = (data >> 27) & 1;  // PA27
    uint32_t language = (data >> 24) & 1;  // PA24
    return (left) | (right << 1) | (language << 2);
}
