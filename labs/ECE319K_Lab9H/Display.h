// Display.h
// Revathi Gottumukkala 
// holds my grid functions, and etc. 
#ifndef __Display_h
#define __Display_h
#include <stdint.h>
#include "../inc/ST7735.h"
#include "SmallFont.h"

#define squarecol  ST7735_YELLOW
#define lcol       ST7735_CYAN
#define linecol    ST7735_MAGENTA

void Display_Init(void);
void DrawCell(int col, int row, uint16_t color);
void EraseCell(int col, int row);
void DrawBorder(void);
void ClearBoard(void);
void DrawScoreNumber(uint32_t score);  
void DrawScoreEnglish(void);
void DrawScoreSpanish(void);
void DrawNextLabelEnglish(void);
void DrawNextLabelSpanish(void);
void DrawNextPiece(uint8_t pieceType);
void DrawNextPiece2(uint8_t pieceType);
void DrawGameOverEnglish(void);
void DrawGameOverSpanish(void);

#endif