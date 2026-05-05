// FIFO2.cpp
// Runs on any microcontroller
// Provide functions that initialize a FIFO, put data in, get data out,
// and return the current size.  The file includes a transmit FIFO
// using index implementation and a receive FIFO using pointer
// implementation.  Other index or pointer implementation FIFOs can be
// created using the macros supplied at the end of the file.
// Created: 1/16/2020 
// Student names: change this to your names or look very silly
// Last modification date: change this to the last modification date or look very silly


#include <stdint.h>

#include "../inc/FIFO2.h"
#include "../inc/ST7735.h"




// A class named Queue that defines a FIFO
Queue::Queue(){
PutI = FIFOSIZE - 1;
GetI = FIFOSIZE - 1;

  // Constructor - set PutI and GetI as FIFOSIZE - 1. 
  // We are assuming that for an empty Queue, both PutI and GetI will be equal
    // add code here to initialize on creation
}

// To check whether Queue is empty or not
bool Queue::IsEmpty(void){
  if(PutI == GetI){
    return true;
  }
  return false;
}

  // To check whether Queue is full or not
bool Queue::IsFull(void){
  int temp = PutI - 1;
  if(temp < 0){
    temp = FIFOSIZE - 1;
  }
  if(temp == GetI){
    return true;
  }
  return false;
}

  // Inserts an element in queue at rear end
bool Queue::Put(char x){
  if(IsFull() == true){
    return false;
  }
  Buf[PutI] = x;
  PutI -= 1;
  if(PutI < 0){
    PutI = FIFOSIZE - 1;
  }
  return true;
}

  // Removes an element in Queue from front end. 
bool Queue::Get(char *pt){
  if(IsEmpty() == true){
    return false;
  }
  *pt = Buf[GetI];
  GetI -= 1;
  if(GetI < 0){
    GetI = FIFOSIZE - 1;
  }
  return true;
}



  /* 
     Printing the elements in queue from front to rear. 
     This function is only to test the code. 
     This is not a standard function for Queue implementation. 
  */
void Queue::Print(void){
  int front = GetI;
  int end = PutI;
  int x = 0;

  while(front != end){
    ST7735_DrawChar(x, 0, Buf[front], ST7735_MAGENTA, ST7735_BLACK, 1);
    front--;
    x += 6;
    if(front < 0){
      front = FIFOSIZE - 1;
    }
  }
    // Finding number of elements in queue  
    // output to ST7735R
}

