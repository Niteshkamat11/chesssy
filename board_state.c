#include "movement.h"
#include "stdbool.h"
#include  "board_state.h"
#include "piece.h"
static const PieceType back_rank[BOARD_SIZE] = {
    PIECE_ROOK,
    PIECE_KNIGHT,
    PIECE_BISHOP,
    PIECE_QUEEN,
    PIECE_KING,
    PIECE_BISHOP,
    PIECE_KNIGHT,
    PIECE_ROOK
};

void InitializeBoard(Board *board)
{
    for(int row = 0 ; row<BOARD_SIZE ;row++)
    {
        for(int col = 0 ; col<BOARD_SIZE ; col++)
        {
            board->squares[row][col].type = PIECE_NONE;
            board->squares[row][col].color = COLOR_NONE;
        }
    }
    board->current_turn = PIECE_WHITE;
}

bool MovePiece(Board *board ,
        int from_row , int from_col ,
        int to_row , int to_col)
{
    if(IsMoveValid(board , from_row , from_col , to_row , to_col)){

        board->squares[to_row][to_col] = 
            board->squares[from_row][from_col];
    }else {
        return false;
    }

    board->current_turn = (board->current_turn == PIECE_WHITE)? PIECE_BLACK : PIECE_WHITE;

    board->squares[from_row][from_col].type =PIECE_NONE;
    board->squares[from_row][from_col].color = COLOR_NONE;

    return true;

}

void StartingPosition(Board *board)
{
    InitializeBoard(board);
        for(int col = 0 ; col<BOARD_SIZE;col++)
        {
            board->squares[0][col].type = back_rank[col];
            board->squares[0][col].color = PIECE_BLACK;
            board->squares[1][col].type = PIECE_PAWN;
            board->squares[1][col].color = PIECE_BLACK;
            board->squares[6][col].type = PIECE_PAWN;
            board->squares[6][col].color = PIECE_WHITE;
            board->squares[7][col].type = back_rank[col];
            board->squares[7][col].color = PIECE_WHITE;
        }
}

