#ifndef BOARD_STATE_H
#define BOARD_STATE_H

#include "piece.h"
#include "sound.h"
#define BOARD_SIZE 8

typedef struct{
    int from_row;
    int from_col;
    int to_row;
    int to_col;
    PieceType piece_type;
}PreviousMove;

typedef struct{
    bool Active;
    int from_row;
    int to_row;
    int from_col;
    int to_col;
}PawnPromotion;

typedef struct {
    bool white_kingside;
    bool white_queenside;
    bool black_kingside;
    bool black_queenside;
} CastlingRights;

typedef struct{
    Piece squares[BOARD_SIZE][BOARD_SIZE];
    PieceColor current_turn;
    PreviousMove previous_move;
    PawnPromotion promotion;
    CastlingRights castling;
}Board;

void InitializeBoard(Board *board);
bool MovePiece(Board *board , int from_row , int from_col , int to_row , int to_col , ChessSound *sound , PieceType promotion_type);
void StartingPosition(Board *board);
bool IsMoveLegal(Board *board,int from_row, int from_col,int to_row, int to_col);
bool HasAnyLegalMove(Board *board);
#endif

