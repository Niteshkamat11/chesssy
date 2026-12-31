#ifndef MOVEMENT_H
#define MOVEMENT_H

#include "board_state.h"

bool IsKingInCheck(Board *board, PieceColor color);
bool IsMoveValid(Board *board , int from_row , int from_col , int to_row , int to_col);
bool IsPawnMoveValid(Board *board , int from_row , int from_col , int to_row , int to_col);

bool IsKnightMoveValid(Board *board, int from_row, int from_col, int to_row, int to_col);
bool IsRookMoveValid(Board *board, int from_row, int from_col, int to_row, int to_col);
bool IsBishopMoveValid(Board *board, int from_row, int from_col, int to_row, int to_col);
bool IsKingMoveValid(Board *board, int from_row, int from_col, int to_row, int to_col);
bool IsQueenMoveValid(Board *board, int from_row, int from_col, int to_row, int to_col);
bool IsKingInCheck(Board *board, PieceColor color);
bool FindKing(Board *board , PieceColor color,int *king_row , int *king_col);
bool IsPawnAttackingSquare(Board *board,int from_row, int from_col,int to_row, int to_col);
bool IsCastlingMoveValid(Board *board,int from_row, int from_col,int to_row, int to_col);
#endif
