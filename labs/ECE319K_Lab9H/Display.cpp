#include "Display.h"
#include "../inc/ST7735.h"
#include "../inc/Clock.h"
#include "SmallFont.h"



#define gridx 1    // starts at 1
#define gridy 0    // starts at 0
#define cell  8    // each cell 8x8
#define sidepanel 11 // text column where side panel starts, because my adc stops working after column 10


void Display_Init(void){
    ST7735_InitR(INITR_BLACKTAB);
    ST7735_FillScreen(ST7735_BLACK);
    DrawBorder();
}

void DrawBorder(void){
    ST7735_DrawFastVLine(0, 0, 160, ST7735_WHITE);
    ST7735_DrawFastVLine(81, 0, 160, ST7735_WHITE);
    ST7735_DrawFastHLine(0, 159, 82, ST7735_WHITE);
}

void ClearBoard(void){
    ST7735_FillRect(1, 0, 80, 160, ST7735_BLACK);
}

//making blocks with color of choice 
void DrawCell(int col, int row, uint16_t color){
    ST7735_FillRect(gridx + col * cell, gridy + row * cell, cell, cell, color);
}

//gets rid of cells when game is over
void EraseCell(int col, int row){
    ST7735_FillRect(gridx + col * cell, gridy + row * cell, cell, cell, ST7735_BLACK);
}

void DrawScoreEnglish(void){
    ST7735_SetCursor(sidepanel+3, 1);
    ST7735_SetTextColor(ST7735_WHITE);
    ST7735_OutString((char *)"Score");
}

void DrawScoreNumber(uint32_t score){
    ST7735_FillRect(83, 20, 44, 10, ST7735_BLACK);
    ST7735_SetTextColor(ST7735_WHITE);
    SmallFont_OutVertical(score, 83, 28);  // keep at y=20 to match label
}

void DrawNextLabelEnglish(void){
    ST7735_SetCursor(sidepanel+4, 5);
    ST7735_SetTextColor(ST7735_YELLOW);
    ST7735_OutString((char *)"Next:");
}

void DrawScoreSpanish(void){  //ANNE: removed argument uint32_t score, replaced with void/
    ST7735_SetCursor(sidepanel+3, 1);
    ST7735_SetTextColor(ST7735_WHITE);
    ST7735_OutString((char *)"Puntos");
}

void DrawNextLabelSpanish(void){
    ST7735_SetCursor(sidepanel+4, 5);
    ST7735_SetTextColor(ST7735_YELLOW);
    ST7735_OutString((char *)"Prox:");
}

void DrawNextPiece(uint8_t pieceType){
    //next areaq on the panel gets cleared so that it can get updated
    ST7735_FillRect(83, 60, 44, 40, ST7735_BLACK);

    uint16_t color;
    if(pieceType == 0) {
        color =squarecol;
    }
    else if(pieceType == 1) {
        color = lcol;
    }
    else{
        color = linecol;
    }

//filling in the pieces based on what shape they are, piece type corresponds with the same thing as what I used for color
    if(pieceType == 0){        
        ST7735_FillRect(88, 64, 6, 6, color);
        ST7735_FillRect(95, 64, 6, 6, color);
        ST7735_FillRect(88, 71, 6, 6, color);
        ST7735_FillRect(95, 71, 6, 6, color);
    } else if(pieceType == 1){ 
        ST7735_FillRect(88, 60, 6, 6, color);
        ST7735_FillRect(88, 67, 6, 6, color);
        ST7735_FillRect(88, 74, 6, 6, color);
        ST7735_FillRect(95, 74, 6, 6, color);
    } else {                  
        ST7735_FillRect(83, 67, 6, 6, color);
        ST7735_FillRect(90, 67, 6, 6, color);
        ST7735_FillRect(97, 67, 6, 6, color);
        ST7735_FillRect(104, 67, 6, 6, color);
    }
}

void DrawNextPiece2(uint8_t pieceType){
    ST7735_FillRect(83, 105, 44, 40, ST7735_BLACK);

    uint16_t color;
    if(pieceType == 0) color = squarecol;
    else if(pieceType == 1) color = lcol;
    else color = linecol;

    if(pieceType == 0){        
        ST7735_FillRect(88, 109, 6, 6, color);
        ST7735_FillRect(95, 109, 6, 6, color);
        ST7735_FillRect(88, 116, 6, 6, color);
        ST7735_FillRect(95, 116, 6, 6, color);
    } else if(pieceType == 1){ 
        ST7735_FillRect(88, 105, 6, 6, color);
        ST7735_FillRect(88, 112, 6, 6, color);
        ST7735_FillRect(88, 119, 6, 6, color);
        ST7735_FillRect(95, 119, 6, 6, color);
    } else {                  
        ST7735_FillRect(83, 112, 6, 6, color);
        ST7735_FillRect(90, 112, 6, 6, color);
        ST7735_FillRect(97, 112, 6, 6, color);
        ST7735_FillRect(104, 112, 6, 6, color);
    }
}

void DrawGameOverEnglish(void){
    ClearBoard();
    // size 2 makes each character 12px wide 16px tall
    ST7735_DrawChar(10, 60, 'G', ST7735_RED, ST7735_BLACK, 2);
    ST7735_DrawChar(22, 60, 'A', ST7735_RED, ST7735_BLACK, 2);
    ST7735_DrawChar(34, 60, 'M', ST7735_RED, ST7735_BLACK, 2);
    ST7735_DrawChar(46, 60, 'E', ST7735_RED, ST7735_BLACK, 2);
    ST7735_DrawChar(10, 80, 'O', ST7735_RED, ST7735_BLACK, 2);
    ST7735_DrawChar(22, 80, 'V', ST7735_RED, ST7735_BLACK, 2);
    ST7735_DrawChar(34, 80, 'E', ST7735_RED, ST7735_BLACK, 2);
    ST7735_DrawChar(46, 80, 'R', ST7735_RED, ST7735_BLACK, 2);
}

void DrawGameOverSpanish(void){
    ClearBoard();
    ST7735_DrawChar(10, 60, 'F', ST7735_RED, ST7735_BLACK, 2);
    ST7735_DrawChar(22, 60, 'I', ST7735_RED, ST7735_BLACK, 2);
    ST7735_DrawChar(34, 60, 'N', ST7735_RED, ST7735_BLACK, 2);
    ST7735_DrawChar(10, 80, 'J', ST7735_RED, ST7735_BLACK, 2);
    ST7735_DrawChar(22, 80, 'U', ST7735_RED, ST7735_BLACK, 2);
    ST7735_DrawChar(34, 80, 'E', ST7735_RED, ST7735_BLACK, 2);
    ST7735_DrawChar(46, 80, 'G', ST7735_RED, ST7735_BLACK, 2);
    ST7735_DrawChar(58, 80, 'O', ST7735_RED, ST7735_BLACK, 2);
}


