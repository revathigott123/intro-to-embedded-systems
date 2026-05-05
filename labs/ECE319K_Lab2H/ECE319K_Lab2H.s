// ****************** ECE319K_Lab2H.s ***************
// Your solution to Lab 2 in assembly code
// Author: Your name
// Last Modified: Your date
// ECE319H Spring 2026 (ECE319K students do Lab2)
.include "../inc/msp.s"
.data
.align 2
// Declare global variables here if needed
// with the .space assembly directive
.text
.thumb
.align 2
.global EID
EID:   .string "RG49733" // replace ZZZ123 with your EID here
 .align 2
//.equ dot,100
.equ dot, 2000000
.equ dash,(3*dot)
.equ shortgap,(2*dot)  // because it will send an interelement too
.equ interelement,dot
Morse:
  .long  dot,  dash,    0,    0, 0 // A
  .long  dash,  dot,  dot,  dot, 0 // B
  .long  dash,  dot, dash,  dot, 0 // C
  .long  dash,  dot,  dot,    0, 0 // D
  .long  dot,     0,    0,    0, 0 // E
  .long  dot,   dot, dash,  dot, 0 // F
  .long  dash, dash,  dot,    0, 0 // G
  .long  dot,   dot,  dot,  dot, 0 // H
  .long  dot,   dot,    0,    0, 0 // I
  .long  dot,  dash, dash, dash, 0 // J
  .long  dash,  dot, dash,    0, 0 // K
  .long  dot,  dash,  dot,  dot, 0 // L
  .long  dash, dash,    0,    0, 0 // M
  .long  dash,  dot,    0,    0, 0 // N
  .long  dash, dash, dash,    0, 0 // O
  .long  dot,  dash, dash,  dot, 0 // P
  .long  dash, dash,  dot, dash, 0 // Q
  .long  dot,  dash,  dot,    0, 0 // R
  .long  dot,   dot,  dot,    0, 0 // S
  .long  dash,    0,    0,    0, 0 // T
  .long  dot,   dot, dash,    0, 0 // U
  .long  dot,   dot,  dot, dash, 0 // V
  .long  dot,  dash, dash,    0, 0 // W
  .long  dash,  dot,  dot, dash, 0 // X
  .long  dash,  dot, dash, dash, 0 // Y
  .long  dash, dash,  dot,  dot, 0 // Z


  .align 2
  .global Lab2Grader
  .global Lab2
  .global Debug_Init // Lab3 programs
  .global Dump       // Lab3 programs


// Switch input: PB2 PB1 or PB0, depending on EID
// LED output:   PB18 PB17 or PB16, depending on EID
// logic analyzer pins PB18 PB17 PB16 PB2 PB1 PB0
// analog scope pin PB20
Lab2:
// Initially the main program will
//   set bus clock at 80 MHz,
//   reset and power enable both Port A and Port B
// Lab2Grader will
//   configure interrupts  on TIMERG0 for grader or TIMERG7 for TExaS
//   initialize ADC0 PB20 for scope,
//   initialize UART0 for grader or TExaS
BL   Lab2Grader
MOVS R0,#10
BL   Lab2Init   // you initialize input pin and output pin
BL Debug_Init
loop:
//BL ButtonSwitch 
MOVS R0,#10 // 0 for info, 1 debug with logic analyzer, 2 debug with scope, 10 for grade
BL   Lab2Grader
MOVS R0,#'O' 
//BL Debug_Init
BL   SendLetter
// wait 1 sec
// BL  SendDot  // L is dot,dash,dot,dot
//  BL  SendDash
//  BL  SendDot
//  BL  SendDot
B   loop

SendLetter:
  PUSH {R4-R7,LR}
  LDR R6, = 0x41 
  SUBS R4, R0, R6 
  LDR R6, = Morse 
  MOVS R5, #20 
  MULS R4, R5 
  ADDS R6, R6, R4
  
CharLoop:
  LDR R2, [R6]
  CMP R2, #0
  BEQ SendLetterDone  

  LDR R7, =dot
  CMP R2, R7
  BEQ DotStruct

  LDR R7, =dash
  CMP R2, R7
  BEQ DashStruct

  B SendLetterDone

SendLetterDone:
  POP {R4-R7,PC}    //return to loop

DotStruct:
BL PB18_Set
LDR R0, =dot
BL Delay
B interelStruct

DashStruct: 
BL PB18_Set
LDR R0, =dash
BL Delay
B interelStruct

interelStruct:
BL PB18_Clr
LDR R0, = interelement
BL Delay
ADDS R6, R6, #4
B CharLoop


//Subroutines used in the BLs of the main loop
PB18_Set://PB18 high
PUSH {R0-R7,LR}
LDR R0, = GPIOB_DOUT31_0
LDR R1, [R0]
LDR R2, = 0x40000
ORRS R1, R1, R2
STR R1, [R0]
BL   Dump 

POP  {R0-R7,PC}


PB18_Clr://PB18 low
PUSH {R0-R7,LR}
LDR R0, = GPIOB_DOUT31_0
LDR R1, [R0]
LDR R2, = 0x40000
BICS R1, R1, R2
STR R1, [R0]
BL   Dump 

POP  {R0-R7,PC}


Delay: //to determine duty cycle pay around with this one
PUSH {R4-R7,LR}
MOVS R4, R0
NOP
dloop:
SUBS R4, #1
NOP
BNE dloop
POP  {R4-R7,PC}


// make switch an input, LED an output
// PortB is already reset and powered
// Set IOMUX for your input and output
// Set GPIOB_DOE31_0 for your output (be friendly)

Lab2Init:
PUSH{R0-R7, LR} 
//Pb18 Init
LDR  R0, =GPIOB_DOE31_0
LDR  R1, [R0]
LDR  R2, =0x00040000    // bit 18
ORRS R1, R1, R2
STR  R1, [R0]

//PB2_Init
LDR  R0, =0x00040081 // GPIO + pull-up enabled 
LDR R1, = IOMUXPB2
STR R0, [R1]

//Pb18 
MOVS R1, #0x81          // GPIO function
LDR  R0, =IOMUXPB18
STR  R1, [R0]
POP {R0-R7, PC} 

ButtonSwitch:
  PUSH {R4-R7,LR}
  LDR  R5, =GPIOB_DIN31_0
  MOVS R6, #0x04          // PB2 mask

WaitPress:                 // wait until PB2 == 0 (pressed)
  LDR  R4, [R5]
  ANDS R4, R4, R6
  CMP  R4, #0 
  BNE  WaitPress           // if still high, keep waiting

WaitRelease:               // wait until PB2 != 0 (released)
  LDR  R4, [R5]
  ANDS R4, R4, R6
  CMP  R4, #0
  BEQ  WaitRelease         // if still low, keep waiting

  POP  {R4-R7,PC}


// ***do not reset/power Port A or Port B, already done****
   


  END:


   .end
