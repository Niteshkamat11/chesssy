#ifndef BOARD_STATE_H
#define BOARD_STATE_H
#include "piece.h"
#define BOARD_SIZE 8

typedef struct{
    piece squares[8][8];
}Board;

void InitializeBoard(Board *board);
void movePiece(Board *board , int from_row , int from_col , int to_row , int to_col);
void StartingPosition(Board *board);

#endif
