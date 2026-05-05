// ****************** ECE319K_Lab1.s ***************
// Your solution to Lab 1 in assembly code
// Author: Revathi Gottumukkala
// Last Modified: 1/29/2026
// Spring 2026
        .data
        .align 2
// Declare global variables here if needed
// with the .space assembly directive

        .text
        .thumb
        .align 2
        .global EID
EID:    .string "RG49733" // replace ZZZ123 with your EID here

        .global Phase
        .align 2
Phase:  .long 10
// Phase= 0 will display your objective and some of the test cases, 
// Phase= 1 to 5 will run one test case (the ones you have been given)
// Phase= 6 to 7 will run one test case (the inputs you have not been given)
// Phase=10 will run the grader (all cases 1 to 7)
        .global Lab1
// Input: R0 points to the list
// Return: R0 as specified in Lab 1 assignment and terminal window
// According to AAPCS, you must save/restore R4-R7
// If your function calls another function, you must save/restore LR
Lab1: PUSH {R4-R7,LR}
// your solution goes here
MOVS R2, R0
BIGL:
       LDR R0, = EID
       LDR R1, [R2]
       CMP R1, #0
       BEQ FAIL 
       BL EQUAL
       ADDS R0, #0
       CMP R0, #0
       BEQ FINISH
       ADDS R2, R2, #8
       B BIGL
FAIL:
        MOVS R0, #1
        RSBS R0, R0, #0   // R0 = -1// figure out if it needs to be stored somewhere
        POP  {R4-R7,PC}//idk about this either
FINISH:
        ADDS R2, R2, #4
        LDR R3, [R2]
        MOVS R0, R3
        POP  {R4-R7,PC}//idk about this

//EQUAL
//Input: R0 has address of whatever user is trying to compare to
//Input: R1 has address of array to compare to
//Output: R0 = 0 if match, R0 = 1 if no match
i .req R4
EQUAL:
PUSH {R4-R7,LR}
        MOVS i, #0
NEXT:
        LDRB R5, [R1, i]//idk about this might need to do an ldr before
        CMP R5, #0
        BEQ CHECK2
        LDRB R6, [R0, i]//check same for this thing 
        CMP R5, R6
        BNE NOTEQUAL
        ADDS i, i, #1
        B NEXT
CHECK2:
        LDRB R6, [R0, i]
        CMP R6, #0
        BEQ DONE
NOTEQUAL:
        MOVS R0, #1
        POP  {R4-R7,PC}
DONE:
        MOVS R0, #0
        POP  {R4-R7,PC} // return


        .align 2
        .global myClass
myClass: .long pAB123  // pointer to EID
         .long 95      // Score
         .long pXYZ1   // pointer to EID
         .long 96      // Score
         .long pAB5549 // pointer to EID
         .long 94      // Score
         .long 0       // null pointer means end of list
         .long 0
pAB123:  .string "AB123"
pXYZ1:   .string "XYZ1"
pAB5549: .string "AB5549"
        .end
