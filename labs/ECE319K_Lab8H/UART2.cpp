/* UART2.cpp
 * Your name
 * Data:
 * PA22 UART2 Rx from other microcontroller PA8 IR output<br>
 */


#include <ti/devices/msp/msp.h>
#include "UART2.h"
#include "../inc/Clock.h"
#include "../inc/LaunchPad.h"
#include "../inc/FIFO2.h"

uint32_t LostData;
uint32_t RxCounter;
Queue FIFO2;

void UART2_Init(void){
   // RSTCLR to GPIOA and UART2 peripherals
  // write this
  LostData = 0; //starting count at 0
  UART2->GPRCM.RSTCTL = 0xB1000003; //resets uart
  UART2->GPRCM.PWREN = 0x26000001; // starts again
  Clock_Delay(24); //little bit of leeway before starts
  //bits 5-0=2 for UART2_Tx
  IOMUX->SECCFG.PINCM[PA22INDEX] = 0x00040082; //enables uart2, input enable, and gpio configuration
  UART2->CLKSEL = 0x08; //sets clock UART uses so 38,000
  UART2->CLKDIV = 0x00; // no divide
  UART2->CTL0 &= ~0x01; // turns UART off
  UART2->CTL0 = 0x00020018; //bit 17 enables FIFO, turns on transmit and recieve enable cb two way (4 and 3)
//40000000/(2375*16) : IBRD = 1052, FBRD = 40 
  UART2->IBRD = 1052;
  UART2->FBRD = 40;
  UART2->LCRH = 0x00000030; //sets 8 bit data and no parity

  UART2->CPU_INT.IMASK = (1 << 10) | (1 << 0); //enabling reciever interrupt
  UART2->IFLS = 0x0400; //FIFO threshold 

  NVIC->ICPR[0] = 1<<14; //clearing interrupt flag
  NVIC->ISER[0] = 1<<14; //turn on interrupt
  NVIC->IP[3] = (NVIC->IP[3] & ~0x00C00000) | (2 << 22);  // priority 
  UART2->CTL0 |= 0x01; // turns UART2 on
}


//------------UART2_InChar------------
// Get new serial port receive data from FIFO2
// Input: none
// Output: Return 0 if the FIFO2 is empty
//         Return nonzero data from the FIFO1 if available
char UART2_InChar(void){
  char out;
  while(FIFO2.IsEmpty()){

  }
  FIFO2.Get(&out);
  return out;
  
  // char out;
  // while (FIFO2.Get(&out) == false) {}
  // return out;
}

extern "C" void UART2_IRQHandler(void);
void UART2_IRQHandler(void){
  uint32_t status;
  status = UART2->CPU_INT.IIDX; // reading clears interrupt
  if(status == 0x01){            // 0x01 = RTOUT receive timeout
    GPIOB->DOUTTGL31_0 = BLUE;  // toggle 1
    GPIOB->DOUTTGL31_0 = BLUE;  // toggle 2
    while((UART2->STAT & (1 << 2)) == 0){ // while RXFE=0 (data available)
      if(FIFO2.Put(UART2->RXDATA) == false){
        LostData++;
      }
    }
    RxCounter++;
    UART2->CPU_INT.ICLR = 0x01; // clear RTOUT flag
    GPIOB->DOUTTGL31_0 = BLUE;  // toggle 3
  }
  //return;
}
