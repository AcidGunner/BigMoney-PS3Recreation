
#include "core.h"

#include <stdlib.h>
#include <string.h>

Cell board[MAX_W][MAX_H];

int cursorX = 12;
int cursorY = 13;

static bool finder[MAX_W][MAX_H];

static int RandomTile(void)
{
    return (rand() % MAXIMUM) + 1;
}

void GenerateBoard(void)
{
    int x, y;

    memset(board, 0, sizeof(board));
    memset(finder, 0, sizeof(finder));

    for (x = 0; x < MAX_W; x++)
    {
        for (y = 0; y < MAX_H; y++)
        {
            board[x][y].id = 0;
            board[x][y].active = false;

            board[x][y].vx = (float)x;
            board[x][y].vy = (float)y;
        }
    }

    cursorX = 12;
    cursorY = 13;
}

void AddBoardRow(void)
{
    int x, y;
    for (x = 0; x < MAX_W; x++)
    {
        for (y = 1; y < MAX_H; y++)
        {
            board[x][y - 1].id = board[x][y].id;
            board[x][y - 1].active = board[x][y].active;
        }

        board[x][MAX_H - 1].id = RandomTile();
        board[x][MAX_H - 1].active = true;
    }
}

void InitialBoardFill(void)
{
    int z, x, y;

    for (z = 0; z < 5; z++)
    {
        for (x = 0; x < MAX_W; x++)
        {
            for (y = 1; y < MAX_H; y++)
            {
                board[x][y - 1].id = board[x][y].id;
                board[x][y - 1].active = board[x][y].active;
                board[x][y - 1].vx = (float)x;
            }

            board[x][MAX_H - 1].id = RandomTile();
            board[x][MAX_H - 1].active = true;
        }
    }
}

void MoveCursor(int dx, int dy)
{
    int nx = cursorX;
    int ny = cursorY;

    do
    {
        nx += dx;
        ny += dy;

        if (nx < 0 || ny < 0 || nx >= MAX_W || ny >= MAX_H) return;
    } while (!board[nx][ny].active);

    cursorX = nx;
    cursorY = ny;
}

int FindConnected(int x, int y, int value)
{
    int stackX[MAX_W * MAX_H];
    int stackY[MAX_W * MAX_H];

    int stackSize = 0;
    int found = 0;

    int cx, cy;
    int nx, ny;
    int i;

    static const int dx[4] = { -1, 1, 0, 0 };
    static const int dy[4] = { 0, 0, -1, 1 };

    memset(finder, 0, sizeof(finder));
    if (x < 0 || y < 0 || x >= MAX_W || y >= MAX_H) return 0;
    if (!board[x][y].active || board[x][y].id != value) return 0;

    stackX[stackSize] = x;
    stackY[stackSize] = y;
    stackSize++;

    finder[x][y] = true;

    while (stackSize > 0)
    {
        stackSize--;
        cx = stackX[stackSize];
        cy = stackY[stackSize];
        found++;
		
        for (i = 0; i < 4; i++)
        {
            nx = cx + dx[i];
            ny = cy + dy[i];

            if (nx < 0 || ny < 0 || nx >= MAX_W || ny >= MAX_H) continue;
            if (finder[nx][ny]) continue;
            if (!board[nx][ny].active || board[nx][ny].id != value) continue;

            finder[nx][ny] = true;
            stackX[stackSize] = nx;
            stackY[stackSize] = ny;
            stackSize++;
        }
    }

    return found;
}

int TryClearCombo(int x, int y)
{
    int value;
    int connected;

    int x1, y1;
    int x2, y2;

    int writeY;

    int columns[MAX_W];
    int columnCount = 0;

    int startX;
    int src, dst;

    int temp[MAX_W][MAX_H];

    if (x < 0 || y < 0 || x >= MAX_W || y >= MAX_H) return 0;

    value = board[x][y].id;
    if (!board[x][y].active || value == 0) return 0;

    connected = FindConnected(x, y, value);
    if (connected < 3) return 0;

    for (x1 = 0; x1 < MAX_W; x1++)
    {
        for (y1 = 0; y1 < MAX_H; y1++)
        {
            if (finder[x1][y1])
            {
                board[x1][y1].id = 0;
                board[x1][y1].active = false;
            }
        }
    }

    for (x2 = 0; x2 < MAX_W; x2++)
    {
        writeY = MAX_H - 1;
        for (y2 = MAX_H - 1; y2 >= 0; y2--)
        {
            if (board[x2][y2].active)
            {
                if (writeY != y2)
                {
                    board[x2][writeY].id = board[x2][y2].id;
                    board[x2][writeY].active = true;

                    board[x2][y2].id = 0;
                    board[x2][y2].active = false;

                    board[x2][writeY].vx = (float)x2;
                    board[x2][writeY].vy = (float)y2;
                }

                writeY--;
            }
        }
    }

    /* Find columns that still contain tiles. */
    for (x1 = 0; x1 < MAX_W; x1++)
    {
        int empty = 1;
        for (y1 = 0; y1 < MAX_H; y1++)
        {
            if (board[x1][y1].active)
            {
                empty = 0;
                break;
            }
        }

        if (!empty) columns[columnCount++] = x1;
    }

    memset(temp, 0, sizeof(temp));
    startX = (MAX_W - columnCount) / 2;

    for (x1 = 0; x1 < columnCount; x1++)
    {
        src = columns[x1];
        dst = startX + x1;

        for (y1 = 0; y1 < MAX_H; y1++)
        {
            temp[dst][y1] = board[src][y1].active ? board[src][y1].id : 0;
        }
    }

    for (x1 = 0; x1 < MAX_W; x1++)
    {
        for (y1 = 0; y1 < MAX_H; y1++)
        {
            board[x1][y1].id = temp[x1][y1];
            board[x1][y1].active = (temp[x1][y1] != 0);
        }
    }

    return 1;
}

void UpdateBoardAnimation(void)
{
    int x, y;

    for (x = 0; x < MAX_W; x++)
    {
        for (y = 0; y < MAX_H; y++)
        {
            board[x][y].vx += ((float)x - board[x][y].vx) * 0.1f;
            board[x][y].vy += ((float)y - board[x][y].vy) * 0.1f;
        }
    }
}