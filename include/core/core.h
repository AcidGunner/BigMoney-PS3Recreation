
#ifndef CORE_H
#define CORE_H

#include "libraries.h"

#define MAX_W 13
#define MAX_H 14
#define MAXIMUM 3

typedef struct
{
    bool active;
    int id;

    float vx, vy;
} Cell;

extern Cell board[MAX_W][MAX_H];

extern int cursorX;
extern int cursorY;

void GenerateBoard(void);
void MoveCursor(int dx, int dy);

void InitialBoardFill(void);
void AddBoardRow(void);

int FindConnected(int x, int y, int value);
int TryClearCombo(int x, int y);

void UpdateBoardAnimation(void);

#endif
