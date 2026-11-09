#include <stdbool.h>
#include "board_state.h"
#include "piece.h"

bool IsPawnMoveValid(Board *board , int from_row , int from_col , int to_row , int to_col){


    if(from_col != to_col) return false;
    int color = board->squares[from_row][from_col].color;
    if(board->squares[to_row][to_col].type != PIECE_NONE) return false;

    int direction = (color == PIECE_WHITE) ? -1 : 1;
    int start_row = (color == PIECE_WHITE) ? 6 :1;

    int row_diff = to_row - from_row;

    if(row_diff == direction) return true;

    if(from_row == start_row && row_diff == 2 * direction) return true;

    return false;

}

bool IsMoveValid(Board *board , int from_row , int from_col , int to_row , int to_col){

    if(from_row < 0 || from_col < 0 || 
            from_row >= BOARD_SIZE || from_col >=BOARD_SIZE || 
            to_row < 0 || to_col <0 || 
            to_row >= BOARD_SIZE || to_col >= BOARD_SIZE) return false;

    if(board->squares[from_row][from_col].color != board->current_turn) return false;

    if(from_row == to_row && from_col == to_col) return false ;

    if(board->squares[from_row][from_col].type == PIECE_NONE) return false;

    if(board->squares[from_row][from_col].color  == board->squares[to_row][to_col].color) 
        return false;

    if(board->squares[from_row][from_col].type == PIECE_PAWN){
        if(!IsPawnMoveValid(board , from_row , from_col , to_row , to_col)) return false;
    }
    

    return true;
}
