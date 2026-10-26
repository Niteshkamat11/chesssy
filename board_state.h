#ifndef BOARD_STATE_H
#define BOARD_STATE_H
#include "piece.h"
#define BOARD_SIZE 8

typedef struct{
    piece squares[8][8];
}Board;

void InitializeBoard(Board *board);

void StartingPosition(Board *board);

#endif
