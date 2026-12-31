#include "movement.h"
#include <stdbool.h>
#include "board_state.h"
#include "piece.h"
#include <stdlib.h>
#include <stdio.h>

bool IsPawnMoveValid(Board *board , int from_row , int from_col , int to_row , int to_col){

    /* storing color of pawn in a enum variable */
    PieceColor color = board->squares[from_row][from_col].color;

    
    /* so according to color set direction -1 or 1 since white goes on decreasing row and black on increasing */
    int direction = (color == PIECE_WHITE) ? -1 : 1;
    int start_row = (color == PIECE_WHITE) ? 6 :1;

    int row_diff = to_row - from_row;

    int middle_row = from_row + direction;

    /* for single square up pawn validation */
    if(row_diff == direction && from_col == to_col){
        /* pawn can only move to destination square if it is empty . so if it is not then move is invalid */
       if(board->squares[to_row][to_col].type != PIECE_NONE) return false;
        return true;
    } 
    
    /* for two square up pawn move validation  */
    if(from_row == start_row && row_diff == 2 * direction && from_col == to_col) {
         
        /* pawn can only move to destination square if it is empty . so if it is not then move is invalid */
        if(board->squares[to_row][to_col].type != PIECE_NONE) return false;
        /*can't move pawn two square up if middle square has piece */
        if(board->squares[middle_row][from_col].type != PIECE_NONE) return false;

       
        return true;
    }

    //En Pasant
    PreviousMove prev = board->previous_move;

    if(prev.piece_type == PIECE_PAWN && abs(prev.to_row - prev.from_row) == 2 &&
            from_row == prev.to_row && abs(from_col - prev.to_col) ==1 &&
            to_row == from_row + direction && 
            to_col == prev.to_col &&
            board->squares[to_row][to_col].type == PIECE_NONE &&
            board->squares[prev.to_row][prev.to_col].color != color)
    {
        return true;
    }

    //diagonal capture
    if(board->squares[to_row][to_col].type != PIECE_NONE
            && to_row == from_row + direction 
            && (to_col == from_col -1 || to_col == from_col +1)
            ) return true;

    return false;

}


bool IsKnightMoveValid(Board *board, int from_row, int from_col, int to_row, int to_col){
    
    /*Storing color of Knight in variable*/
    PieceColor color = board -> squares[from_row][from_col].color;

    /* Knight can only move to destination if the square is empty or the piece is black but cant move if there is white piece*/
    if (board->squares[to_row][to_col].type != PIECE_NONE && board->squares[to_row][to_col].color == color) return false;

    int row_difference = abs(to_row - from_row);
    int col_difference = abs(to_col - from_col);
    
    //for movement of knight we move row 2 row up/down and 1 column right/ left or 1 row up/down and 2 column right/left
    if ((row_difference == 2  && col_difference == 1) || (row_difference == 1 && col_difference == 2)) return true;  

    return false;
}


bool IsRookMoveValid(Board *board, int from_row, int from_col, int to_row, int to_col){
    
    PieceColor color = board->squares[from_row][from_col].color;
    if (board->squares[to_row][to_col].type != PIECE_NONE &&
    board->squares[to_row][to_col].color == color) return false;

    if (!((from_row == to_row) ^ (from_col == to_col))) return false;

    int row_direction = (to_row > from_row) - (to_row < from_row);
    int col_direction = (to_col > from_col) - (to_col < from_col);

    int row = from_row + row_direction;
    int col = from_col + col_direction;

    while (row != to_row || col != to_col){
        if (board->squares[row][col].type != PIECE_NONE)
            return false;

        row += row_direction;
        col += col_direction;
    }

    return true;
}


bool IsBishopMoveValid(Board *board, int from_row, int from_col, int to_row, int to_col){

    PieceColor color = board->squares[from_row][from_col].color;
    if (board->squares[to_row][to_col].type != PIECE_NONE && board->squares[to_row][to_col].color == color) return false;

    int row_difference = abs(to_row - from_row);
    int col_difference = abs(to_col - from_col);

    if (!(row_difference == col_difference)) return false;

    int row_direction = (to_row > from_row) - (to_row < from_row);
    int col_direction = (to_col > from_col) - (to_col < from_col);

    int row = from_row + row_direction;
    int col = from_col + col_direction;

    while (row != to_row || col != to_col){
        if (board->squares[row][col].type != PIECE_NONE)
            return false;

        row += row_direction;
        col += col_direction;
    }

    return true;    
}

static bool IsSquareAttacked(Board *board, int row, int col, PieceColor attacker)
{
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {

            if (board->squares[r][c].color != attacker)
                continue;

            PieceType type = board->squares[r][c].type;

            if (type == PIECE_ROOK &&
                    IsRookMoveValid(board, r, c, row, col))
                return true;

            if (type == PIECE_BISHOP &&
                    IsBishopMoveValid(board, r, c, row, col))
                return true;

            if (type == PIECE_QUEEN &&
                    IsQueenMoveValid(board, r, c, row, col))
                return true;

            if (type == PIECE_KNIGHT &&
                    IsKnightMoveValid(board, r, c, row, col))
                return true;

            if (type == PIECE_PAWN &&
                    IsPawnAttackingSquare(board, r, c, row, col))
                return true;

            if (type == PIECE_KING &&
                    abs(r - row) <= 1 && abs(c - col) <= 1)
                return true;
        }
    }

    return false;
}

bool IsCastlingMoveValid(Board *board,int from_row, int from_col,int to_row, int to_col)
{
    PieceColor color = board->squares[from_row][from_col].color;

    PieceColor opponent = (color == PIECE_WHITE) ?
    PIECE_BLACK : PIECE_WHITE;

    int home_row = (color == PIECE_WHITE) ? 7 : 0;
    int step = (to_col == 6) ? 1 : -1;
    if (IsSquareAttacked(board, home_row, 4 + step, opponent) || IsSquareAttacked(board, home_row, 4 + 2 * step, opponent)) return false;
    
    if(IsKingInCheck(board,color)) return false;


    // King must be on its starting square.
    if (from_row != home_row || from_col != 4)
        return false;

    // Kingside castling.
    if (to_row == home_row && to_col == 6) {

        if (color == PIECE_WHITE && !board->castling.white_kingside) return false;

        if (color == PIECE_BLACK && !board->castling.black_kingside) return false;

        // Kingside rook must still be in its starting position.
        Piece rook = board->squares[home_row][7];

        if (rook.type != PIECE_ROOK || rook.color != color)  return false;

        // Squares between king and rook must be empty.
        if (board->squares[home_row][5].type != PIECE_NONE ||
                board->squares[home_row][6].type != PIECE_NONE)
            return false;
    }

    // Queenside castling.
    else if (to_row == home_row && to_col == 2) {
        if (color == PIECE_WHITE && !board->castling.white_queenside) return false;

        if (color == PIECE_BLACK && !board->castling.black_queenside) return false;

        // Queenside rook must still be in its starting position.
        Piece rook = board->squares[home_row][0];

        if (rook.type != PIECE_ROOK || rook.color != color) return false;

        // Squares between king and rook must be empty.
        if (board->squares[home_row][1].type != PIECE_NONE ||
                board->squares[home_row][2].type != PIECE_NONE ||
                board->squares[home_row][3].type != PIECE_NONE)
            return false;
    }
    else {
        return false;
    }

    return true;
}

bool IsKingMoveValid(Board *board, int from_row, int from_col, int to_row, int to_col){

    PieceColor color = board->squares[from_row][from_col].color;
    if (board->squares[to_row][to_col].type != PIECE_NONE && board->squares[to_row][to_col].color == color) return false;

    int row_diff = abs(to_row - from_row);
    int col_diff = abs(to_col - from_col);

    if ((row_diff == 0 && col_diff == 0) || row_diff > 1 || col_diff > 1){
        return false;
    }
    return true;
}

/* since QUEEN is the combination of bishop and rook just reusing bishop and rook logic again */
bool IsQueenMoveValid(Board *board, int from_row, int from_col, int to_row, int to_col){
    if(IsRookMoveValid(board,  from_row,  from_col,  to_row,  to_col)) return true;
    if(IsBishopMoveValid(board,  from_row,  from_col,  to_row,  to_col)) return true;

    return false;
}

bool FindKing(Board *board , PieceColor color,int *king_row , int *king_col){   

    for(int i = 0 ; i<BOARD_SIZE ; i++){
        for(int j = 0 ; j<BOARD_SIZE ; j++){
            if(board->squares[i][j].type == PIECE_KING && board->squares[i][j].color == color ){
                *king_row = i;
                *king_col = j;
                return true;
            }
        }
    }
    return false;
}

bool IsPawnAttackingSquare(Board *board,
                           int from_row, int from_col,
                           int to_row, int to_col)
{
    PieceColor color = board->squares[from_row][from_col].color;

    int direction = (color == PIECE_WHITE) ? -1 : 1;

    return (to_row == from_row + direction &&
            (to_col == from_col - 1 || to_col == from_col + 1));
}

bool IsKingInCheck(Board *board, PieceColor color){
    int king_row , king_col;

    if (!FindKing(board, color, &king_row, &king_col)) return false;

    PieceColor opponent = (color == PIECE_WHITE)? PIECE_BLACK : PIECE_WHITE;

    for(int row  = 0 ; row<BOARD_SIZE ; row++){
        for(int col = 0 ; col<BOARD_SIZE ; col++){

            if(board->squares[row][col].color == opponent){
                PieceType type = board->squares[row][col].type;

                if(type == PIECE_ROOK){
                    if(IsRookMoveValid(board, row, col, king_row, king_col)) return true;
                }else if(type == PIECE_BISHOP){
                    if(IsBishopMoveValid(board, row, col, king_row, king_col)) return true;
                }else if(type == PIECE_QUEEN){
                    if(IsQueenMoveValid(board, row, col, king_row, king_col)) return true;
                }else if(type == PIECE_KNIGHT){
                    if(IsKnightMoveValid(board, row, col, king_row, king_col)) return true;
                }else if(type == PIECE_PAWN){
                    if(IsPawnAttackingSquare(board, row, col, king_row, king_col)) return true;
                }else if(type ==  PIECE_KING){
                    if(abs(row - king_row) <=1 && abs(col - king_col) <=1) return true;
                }
            }
        }
    }

    return false;
}
bool IsMoveValid(Board *board , int from_row , int from_col , int to_row , int to_col){


    /* Boundary check */
    if(from_row < 0 || from_col < 0 || 
            from_row >= BOARD_SIZE || from_col >=BOARD_SIZE || 
            to_row < 0 || to_col <0 || 
            to_row >= BOARD_SIZE || to_col >= BOARD_SIZE) return false;
    
    /* prevent move piece from empty squares */
    if(board->squares[from_row][from_col].type == PIECE_NONE) return false;

    /* Check turn movement must be done according to turn */
    if(board->squares[from_row][from_col].color != board->current_turn) return false;
    
    /* prevent vanishing piece when source and destination are same */
    if(from_row == to_row && from_col == to_col) return false ;
    

    /* prevent capturing its own friendly piece */
    if(board->squares[from_row][from_col].color  == board->squares[to_row][to_col].color) 
        return false;

    /* prevent capturing king */
    if(board->squares[to_row][to_col].type == PIECE_KING) return false;

    /* if we are trying to move pawn then call this function below whether movement is valid or not */
    if(board->squares[from_row][from_col].type == PIECE_PAWN){
        if(!IsPawnMoveValid(board , from_row , from_col , to_row , to_col)) return false;
    }
    /* if we are trying to move knight then call IsKnightMoveValid func to check whether move is valid or not */
    if (board->squares[from_row][from_col].type == PIECE_KNIGHT){
        if (!IsKnightMoveValid(board, from_row, from_col, to_row, to_col))
            return false;
    }

    /* if we are trying to move rook then call IsRookMoveValid func to check whether move is valid or not */
    if (board->squares[from_row][from_col].type == PIECE_ROOK){
        if (!IsRookMoveValid(board, from_row, from_col, to_row, to_col))
            return false;
    }

    /* if we are trying to move bishop then call IsBishopMoveValid func to check whether move is valid or not */
    if (board->squares[from_row][from_col].type == PIECE_BISHOP){
        if (!IsBishopMoveValid(board, from_row, from_col, to_row, to_col))
            return false;
    }   

    /* if we are trying to move KING then call IsKingMoveValid func to check whether move is valid or not */
    if (board->squares[from_row][from_col].type == PIECE_KING) {
    if (abs(to_col - from_col) == 2) {
        if (!IsCastlingMoveValid(board,from_row, from_col, to_row, to_col)) return false;
    }
    else {
        if (!IsKingMoveValid(board,from_row, from_col, to_row, to_col)) return false;
    }
}

    /* if we are trying to move QUEEN then call IsQueenMoveValid func to check whether move is valid or not */
    if (board->squares[from_row][from_col].type == PIECE_QUEEN){
        if(!IsQueenMoveValid(board,  from_row, from_col, to_row, to_col)) return false;
    }

    return true;
}
