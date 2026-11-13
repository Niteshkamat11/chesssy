#include <stdbool.h>
#include "board_state.h"
#include "piece.h"
#include <stdlib.h>

bool IsPawnMoveValid(Board *board , int from_row , int from_col , int to_row , int to_col){

    /* since the pawn moves in same column so if column is different move is invalid */
    if(from_col != to_col) return false;
    
    /* storing color of pawn in variable */
    int color = board->squares[from_row][from_col].color;

    /* pawn can only move to destination square if it is empty . so if it is not then move is invalid */
    if(board->squares[to_row][to_col].type != PIECE_NONE) return false;
    
    /* so according to color set direction -1 or 1 since white goes on decreasing row and black on increasing */
    int direction = (color == PIECE_WHITE) ? -1 : 1;
    int start_row = (color == PIECE_WHITE) ? 6 :1;

    int row_diff = to_row - from_row;

    int middle_row = from_row + direction;

    if(row_diff == direction) return true;

    if(from_row == start_row && row_diff == 2 * direction) {
         
        /*can't move pawn two square up if middle square has piece */
        if(board->squares[middle_row][from_col].type != PIECE_NONE) return false;
       
        return true;
    }


    return false; 

}


bool IsKnightMoveValid(Board *board, int from_row, int from_col, int to_row, int to_col){
    
    /*Storing color of Knight in variable*/
    PieceColor color = board -> squares[from_row][from_col].color;

    /* Knight can only move to destination if the square is empty or the piece is black but cant move if there is white piece*/
    if (board->squares[to_row][to_col].type != PIECE_NONE && board->squares[to_row][to_col].color == color) return false;

    int row_difference = abs(to_row - from_row);
    int col_difference = abs(to_col - from_col);

    if ((row_difference == 2  && col_difference == 1) || (row_difference == 1 && col_difference == 2)){ 
    return true; } 

    return false;
}


bool IsRookMoveValid(Board *board, int from_row, int from_col, int to_row, int to_col){
    
    PieceColor color = board->squares[from_row][from_col].color;
    if (board->squares[to_row][to_col].type != PIECE_NONE &&
    board->squares[to_row][to_col].color == color) return false;

    if ((from_row == to_row) ^ (from_col == to_col)){
        return true;
    }
    return false;
}


bool IsBishopMoveValid(Board *board, int from_row, int from_col, int to_row, int to_col){

    PieceColor color = board->squares[from_row][from_col].color;
    if (board->squares[to_row][to_col].type != PIECE_NONE && board->squares[to_row][to_col].color == color) return false;

    int row_difference = abs(to_row - from_row);
    int col_difference = abs(to_col - from_col);

    if (row_difference == col_difference){
        return true;
    }
    return false;    
}


bool IsKingMoveValid(Board *board, int from_row, int from_col, int to_row, int to_col){

    PieceColor color = board->squares[from_row][from_col].color;
    if (board->squares[to_row][to_col].type != PIECE_NONE && board->squares[to_row][to_col].color == color) return false;

    int row_difference = abs(to_row - from_row);
    int col_difference = abs(to_col - from_col);

    if ((row_difference <= 1) && (col_difference <= 1)){
        return true;
    }
    return false;
}



bool IsMoveValid(Board *board , int from_row , int from_col , int to_row , int to_col){


    /* Boundary check */
    if(from_row < 0 || from_col < 0 || 
            from_row >= BOARD_SIZE || from_col >=BOARD_SIZE || 
            to_row < 0 || to_col <0 || 
            to_row >= BOARD_SIZE || to_col >= BOARD_SIZE) return false;
    
    /* Check turn movement must be done according to turn */
    if(board->squares[from_row][from_col].color != board->current_turn) return false;
    
    /* prevent vanishing piece when source and destination are same */
    if(from_row == to_row && from_col == to_col) return false ;
    
    /* prevent move piece from empty squares */
    if(board->squares[from_row][from_col].type == PIECE_NONE) return false;

    /* prevent capturing its own friendly piece */
    if(board->squares[from_row][from_col].color  == board->squares[to_row][to_col].color) 
        return false;

    /* if we are trying to move pawn then call this function below whether movement is valid or not */
    if(board->squares[from_row][from_col].type == PIECE_PAWN){
        if(!IsPawnMoveValid(board , from_row , from_col , to_row , to_col)) return false;
    }

    if (board->squares[from_row][from_col].type == PIECE_KNIGHT){
        if (!IsKnightMoveValid(board, from_row, from_col, to_row, to_col))
            return false;
    }

    if (board->squares[from_row][from_col].type == PIECE_ROOK){
        if (!IsRookMoveValid(board, from_row, from_col, to_row, to_col))
            return false;
    }

    if (board->squares[from_row][from_col].type == PIECE_BISHOP){
        if (!IsBishopMoveValid(board, from_row, from_col, to_row, to_col))
            return false;
    }   

    if (board->squares[from_row][from_col].type == PIECE_KING){
        if (!IsKingMoveValid(board, from_row, from_col, to_row, to_col))
            return false;
    }

    return true;
}
