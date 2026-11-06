#include  "board_state.h"
#include "piece.h"

static const peice_type back_rank[BOARD_SIZE] = {
    ROOK,KNIGHT,BISHOP,QUEEN,KING,BISHOP,KNIGHT,ROOK
};

void InitializeBoard(Board *board){
    for(int i = 0 ; i<BOARD_SIZE ; i++){
        for(int j = 0 ; j<BOARD_SIZE ; j++){
            board->squares[i][j].type = NONE;
            board->squares[i][j].who = NO_ONE;
        }
    }
}

void movePiece(Board *board , int from_row , int from_col , int to_row , int to_col){
    board->squares[to_row][to_col] = board->squares[from_row][from_col];
    board->squares[from_row][from_col].type = NONE;
    board->squares[from_row][from_col].who = NO_ONE;
}

void StartingPosition(Board *board){
    InitializeBoard(board);
        for(int j = 0 ; j<BOARD_SIZE;j++){
            board->squares[0][j].type = back_rank[j];
            board->squares[0][j].who = black_peice;
            board->squares[1][j].who = black_peice;
            board->squares[1][j].type = PAWN;
            board->squares[6][j].type = PAWN;
            board->squares[6][j].who = white_peice;
            board->squares[7][j].type = back_rank[j];
            board->squares[7][j].who = white_peice;
        }
}

