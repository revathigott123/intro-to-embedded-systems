// Lab9HMain.cpp
// Runs on MSPM0G3507
// Lab 9 ECE319H
// Your name
// Last Modified: January 12, 2026

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <ti/devices/msp/msp.h>
#include "../inc/ST7735.h"
#include "../inc/Clock.h"
#include "../inc/LaunchPad.h"
#include "../inc/Timer.h"
#include "../inc/SlidePot.h"
#include "SmallFont.h"
#include "../inc/DAC5.h"
#include "Display.h"
#include "Sound.h"
#include "LED.h"
#include "Switch.h"

extern "C" void __disable_irq(void);
extern "C" void __enable_irq(void);
extern "C" void TIMG12_IRQHandler(void);

void PLL_Init(void){
    Clock_Init80MHz(0);
}

// =====================
// globals
// =====================
#define BOARD_ROWS 20
#define BOARD_COLS 10

uint8_t board[BOARD_ROWS][BOARD_COLS];
int anchor_row = 0;
int anchor_col = 4;
uint8_t currentPiece;
uint8_t nextPiece1;
uint8_t nextPiece2;
uint32_t score = 0;
uint32_t totalRows = 0;
uint32_t timeLeft = 3;
bool gameOver = false;
bool isEnglish = true;
int fullRows[BOARD_ROWS];
int numFullRows = 0;
volatile bool playDropSound = false;
volatile bool playGameoverSound = false;

typedef struct {
    int offsets[4][2];
} Piece;
Piece pieces[3];

SlidePot Joystick(1500, 0);


// piece color helper
uint16_t GetPieceColor(uint8_t piece){
    if(piece == 0) return squarecol;
    if(piece == 1) return lcol;
    return linecol;
}


// draw/erase helpers
void DrawPiece(void){
    for(int i = 0; i < 4; i++){
        DrawCell(anchor_col + pieces[currentPiece].offsets[i][1],
                 anchor_row + pieces[currentPiece].offsets[i][0],
                 GetPieceColor(currentPiece));
    }
}

void ErasePiece(void){
    for(int i = 0; i < 4; i++){
        EraseCell(anchor_col + pieces[currentPiece].offsets[i][1],
                  anchor_row + pieces[currentPiece].offsets[i][0]);
    }
}

// board init
void BoardInit(void){
    for(int i = 0; i < BOARD_ROWS; i++){
        for(int j = 0; j < BOARD_COLS; j++){
            board[i][j] = 0;
        }
    }
}


void PieceInit(void){
    // square 2x2
    pieces[0].offsets[0][0] = 0; pieces[0].offsets[0][1] = 0;
    pieces[0].offsets[1][0] = 0; pieces[0].offsets[1][1] = 1;
    pieces[0].offsets[2][0] = 1; pieces[0].offsets[2][1] = 0;
    pieces[0].offsets[3][0] = 1; pieces[0].offsets[3][1] = 1;

    // L-piece
    pieces[1].offsets[0][0] = 0; pieces[1].offsets[0][1] = 0;
    pieces[1].offsets[1][0] = 1; pieces[1].offsets[1][1] = 0;
    pieces[1].offsets[2][0] = 2; pieces[1].offsets[2][1] = 0;
    pieces[1].offsets[3][0] = 2; pieces[1].offsets[3][1] = 1;

    // line 4 tall
    pieces[2].offsets[0][0] = 0; pieces[2].offsets[0][1] = 0;
    pieces[2].offsets[1][0] = 1; pieces[2].offsets[1][1] = 0;
    pieces[2].offsets[2][0] = 2; pieces[2].offsets[2][1] = 0;
    pieces[2].offsets[3][0] = 3; pieces[2].offsets[3][1] = 0;
}



void PieceRandomize(void){
    currentPiece = nextPiece1;
    nextPiece1 = nextPiece2;
    nextPiece2 = rand() % 3;
}


// row checking
void CheckRows(void){
    numFullRows = 0;
    for(int y = 0; y < BOARD_ROWS; y++){
        bool rowFull = true;
        for(int x = 0; x < BOARD_COLS; x++){
            if(board[y][x] == 0){
                rowFull = false;
                break;
            }
        }
        if(rowFull){
            fullRows[numFullRows] = y;
            numFullRows++;
        }
    }
}


// clear full rows and shift down
void ClearRows(void){
    for(int i = 0; i < numFullRows; i++){
        int row = fullRows[i];
        for(int x = 0; x < BOARD_COLS; x++){
            EraseCell(x, row);
            board[row][x] = 0;
        }
        for(int y = row; y > 0; y--){
            for(int x = 0; x < BOARD_COLS; x++){
                board[y][x] = board[y-1][x];
                if(board[y][x] == 1){
                    DrawCell(x, y, ST7735_CYAN);
                } else {
                    EraseCell(x, y);
                }
            }
        }
        for(int j = i+1; j < numFullRows; j++){
            fullRows[j]++;
        }
    }
}


// score
uint32_t UpdateScore(uint32_t score, uint32_t rowsCleared){
    score += rowsCleared * 10;
    return score;
}


// game over check
bool CheckGameOver(void){
    for(int i = 0; i < BOARD_COLS; i++){
        if(board[0][i] == 1){
            return true;
        }
    }
    return false;
}


// piece move
void PieceMove(int32_t dir){
    int newCol = anchor_col + dir;
    for(int i = 0; i < 4; i++){
        int col = newCol + pieces[currentPiece].offsets[i][1];
        if(col < 0 || col >= BOARD_COLS){
            return;
        }
    }
    anchor_col = newCol;
}



void PieceRotate(void){
    if(currentPiece == 0) return;
    int newOffsets[4][2];
    for(int i = 0; i < 4; i++){
        int row = pieces[currentPiece].offsets[i][0];
        int col = pieces[currentPiece].offsets[i][1];
        newOffsets[i][0] = col;
        newOffsets[i][1] = -row;
    }
    for(int i = 0; i < 4; i++){
        int row = anchor_row + newOffsets[i][0];
        int col = anchor_col + newOffsets[i][1];
        if(row < 0 || row >= BOARD_ROWS || col < 0 || col >= BOARD_COLS) return;
        if(board[row][col] == 1) return;
    }
    for(int i = 0; i < 4; i++){
        pieces[currentPiece].offsets[i][0] = newOffsets[i][0];
        pieces[currentPiece].offsets[i][1] = newOffsets[i][1];
    }
}


void ToggleLanguage(void){
    isEnglish = !isEnglish;
    if(isEnglish){
        DrawScoreEnglish();
        DrawNextLabelEnglish();
    } else {
        DrawScoreSpanish();
        DrawNextLabelSpanish();
    }
    DrawScoreNumber(score);
}


// timer helpers
uint32_t GetTimeLimit(void){
    if(totalRows >= 10) return 2;
    if(totalRows >= 5)  return 2;
    return 3;
}

void GameOver(void){
    TIMG12->COUNTERREGS.CTRCTL &= ~0x01;
    playGameoverSound = true;
    LED_On(1<<17);
    gameOver = true;
    if(isEnglish) DrawGameOverEnglish();
    else DrawGameOverSpanish();
}


// timer interrupt
void TIMG12_IRQHandler(void){
    if((TIMG12->CPU_INT.IIDX) == 1){
        if(gameOver) return;
        timeLeft--;
        if(timeLeft == 0){
            bool canMoveDown = true;
            for(int i = 0; i < 4; i++){
                int row = anchor_row + 1 + pieces[currentPiece].offsets[i][0];
                int col = anchor_col + pieces[currentPiece].offsets[i][1];
                if(row >= BOARD_ROWS || board[row][col] == 1){
                    canMoveDown = false;
                    break;
                }
            }
            if(canMoveDown){
                ErasePiece();
                anchor_row++;
                DrawPiece();
            } else {
                // lock piece at current position
                for(int i = 0; i < 4; i++){
                    int row = anchor_row + pieces[currentPiece].offsets[i][0];
                    int col = anchor_col + pieces[currentPiece].offsets[i][1];
                    board[row][col] = 1;
                }
                playDropSound = true;
                LED_On(1<<16);
                CheckRows();
                if(numFullRows > 0){
                    ClearRows();
                    totalRows += numFullRows;
                    score = UpdateScore(score, numFullRows);
                    DrawScoreNumber(score);
                }
                LED_Off(1<<16);
                anchor_row = 0;
                anchor_col = 4;
                PieceRandomize();
                DrawPiece();
                DrawNextPiece(nextPiece1);
                DrawNextPiece2(nextPiece2);
                if(CheckGameOver()){
                    GameOver();
                    return;
                }
            }
            timeLeft = GetTimeLimit();
        }
    }
}


// main
int main(void){
    __disable_irq();
    PLL_Init();
    LaunchPad_Init();
    Display_Init();
    LED_Init();
    Switch_Init();
    Sound_Init();
    BoardInit();
    PieceInit();
    Joystick.Init();
    srand(SysTick->VAL);
    nextPiece1 = rand() % 3;
    nextPiece2 = rand() % 3;
    PieceRandomize();
    DrawScoreEnglish();
    DrawScoreNumber(0);
    DrawNextLabelEnglish();
    DrawNextPiece(nextPiece1);
    DrawNextPiece2(nextPiece2);
    DrawPiece();
    TimerG12_IntArm(40000000, 2);
    __enable_irq();

    static uint32_t lastButtons = 0xFF;
    while(1){
        if(gameOver){
            if(playGameoverSound){
                playGameoverSound = false;
                Sound_GameOver();
            }
            continue;
        }

        if(playDropSound){
            playDropSound = false;
            Sound_Drop();
        }

        // joystick
        Joystick.Save(Joystick.In());
        int32_t dir = Joystick.Direction();
        if(dir != 0){
            ErasePiece();
            PieceMove(dir);
            DrawPiece();
        }

        // buttons with debounce
        uint32_t buttons = Switch_In();
        if((buttons & 0x01) == 0 && (lastButtons & 0x01) != 0){
            ErasePiece();
            PieceRotate();
            DrawPiece();
        }
        if((buttons & 0x02) == 0 && (lastButtons & 0x02) != 0){
            ErasePiece();
            PieceRotate();
            DrawPiece();
        }
        if((buttons & 0x04) == 0 && (lastButtons & 0x04) != 0){
            ToggleLanguage();
        }
        lastButtons = buttons;

        Clock_Delay(2000000);
    }
}