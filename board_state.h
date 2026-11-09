#ifndef BOARD_STATE_H
#define BOARD_STATE_H

#include "piece.h"
#define BOARD_SIZE 8

typedef struct{
    Piece squares[BOARD_SIZE][BOARD_SIZE];
    PieceColor current_turn;

}Board;

void InitializeBoard(Board *board);
void MovePiece(Board *board , int from_row , int from_col , int to_row , int to_col);
void StartingPosition(Board *board);

#endif
