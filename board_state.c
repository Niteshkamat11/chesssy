#include "movement.h"
#include "raylib.h"
#include "stdbool.h"
#include  "board_state.h"
#include "piece.h"
#include "sound.h"
#include "stdio.h"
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
    board->promotion.Active = false; 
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


static bool WouldLeaveKingInCheck(Board *board , 
        int from_row , int from_col ,
        int to_row , int to_col)
{
    Board test = *board;
    Piece moving_piece = test.squares[from_row][from_col];

    /* Handle en passant capture */
    if(moving_piece.type == PIECE_PAWN &&
            from_col != to_col &&
            test.squares[to_row][to_col].type == PIECE_NONE)
    {
        int capture_row = test.previous_move.to_row;
        int capture_col = test.previous_move.to_col;

        test.squares[capture_row][capture_col].type = PIECE_NONE;
        test.squares[capture_row][capture_col].color = COLOR_NONE;
    }

    /* Apply move temporarily */

    test.squares[to_row][to_col] = moving_piece;

    test.squares[from_row][from_col].type= PIECE_NONE;
    test.squares[from_row][from_col].color = COLOR_NONE;

    return IsKingInCheck(&test , moving_piece.color);
}
bool IsMoveLegal(Board *board,
        int from_row, int from_col,
        int to_row, int to_col)
{
    if (!IsMoveValid(board,
                from_row, from_col,
                to_row, to_col))
        return false;

    if (WouldLeaveKingInCheck(board,
                from_row, from_col,
                to_row, to_col))
        return false;

    return true;
}
bool MovePiece(Board *board ,
        int from_row , int from_col ,
        int to_row , int to_col, ChessSound *sound , PieceType promotion_type)
{
    if (!IsMoveLegal(board, from_row, from_col, to_row, to_col)) return false;

    Piece moving_piece = board->squares[from_row][from_col];
    if (board->promotion.Active) {
        moving_piece.type = promotion_type;
    }
    bool iscapture = board->squares[to_row][to_col].type != PIECE_NONE;
    bool is_promotion = board->promotion.Active;

    if (moving_piece.type == PIECE_PAWN &&
        from_col != to_col &&
        board->squares[to_row][to_col].type == PIECE_NONE)
    {
        int captured_row = board->previous_move.to_row;
        int captured_col = board->previous_move.to_col;

        board->squares[captured_row][captured_col].type = PIECE_NONE;
        board->squares[captured_row][captured_col].color = COLOR_NONE;
    }

    if(moving_piece.type == PIECE_PAWN 
            && 
            ((to_row == 0 && moving_piece.color == PIECE_WHITE) || 
                (to_row == 7 && moving_piece.color == PIECE_BLACK))
            )
    {
        board->promotion.Active = true;
        board->promotion.from_row = from_row;
        board->promotion.from_col = from_col;
        board->promotion.to_row = to_row;
        board->promotion.to_col = to_col;

        return true;

    }

    board->squares[to_row][to_col] = moving_piece;
    board->promotion.Active = false;


    //remove the source
    board->squares[from_row][from_col].type =PIECE_NONE;
    board->squares[from_row][from_col].color = COLOR_NONE;
   
    //recording the current move into previous move so for future move current move will be previous move
    board->previous_move.piece_type = moving_piece.type;
    board->previous_move.from_row = from_row;
    board->previous_move.from_col = from_col;
    board->previous_move.to_row = to_row;
    board->previous_move.to_col = to_col;

    //switch turn
    board->current_turn = (board->current_turn == PIECE_WHITE)? PIECE_BLACK : PIECE_WHITE;
   // check if king is in check. if it is then playsound
    bool is_check = IsKingInCheck(board, board->current_turn);

    //playsound according to priority
    if(is_check){
        PlayChessSound(sound , SOUND_CHECK);
    }else if(is_promotion){
        PlayChessSound(sound , SOUND_PROMOTION); 
    }else if(iscapture){
         PlayChessSound(sound , SOUND_CAPTURE);
    }else{
        PlayChessSound(sound , SOUND_MOVE);
    }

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

