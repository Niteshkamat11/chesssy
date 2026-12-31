#include "movement.h"
#include "raylib.h"
#include "stdbool.h"
#include  "board_state.h"
#include "piece.h"
#include "sound.h"
#include "stdio.h"
#include "stdlib.h"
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
/* initally make every square 0 since PIECE_NONE is itself 0 as it is enum */
void InitializeBoard(Board *board)
{
    board->previous_move = (PreviousMove){0};
    board->promotion.Active = false;
    board->castling.white_kingside = true;
    board->castling.white_queenside = true;
    board->castling.black_kingside = true;
    board->castling.black_queenside = true;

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

/* this check whether the move played currently by player leave their king in check or not */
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
/* this check validation of move according to rule as we all as expose of king if the move is played */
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
/* trying to move every move to its every possible destination so that we can verify if there is any legal move available to conclude checkmate */
bool HasAnyLegalMove(Board *board)
{
    for (int from_row = 0; from_row < BOARD_SIZE; from_row++) {
        for (int from_col = 0; from_col < BOARD_SIZE; from_col++) {

            Piece piece = board->squares[from_row][from_col];

            if (piece.type == PIECE_NONE ||
                piece.color != board->current_turn) {
                continue;
            }

            for (int to_row = 0; to_row < BOARD_SIZE; to_row++) {
                for (int to_col = 0; to_col < BOARD_SIZE; to_col++) {

                    if (IsMoveLegal(board,
                                from_row, from_col,
                                to_row, to_col)) {
                        return true;
                    }
                }
            }
        }
    }

    return false;
}

bool MovePiece(Board *board ,
        int from_row , int from_col ,
        int to_row , int to_col, ChessSound *sound , PieceType promotion_type)
{
    if (!IsMoveLegal(board, from_row, from_col, to_row, to_col)) return false;
    Piece moving_piece = board->squares[from_row][from_col];

    bool is_castling = false;

    if (moving_piece.type == PIECE_KING && abs(to_col - from_col) == 2) {
        int rook_from = (to_col == 6) ? 7 : 0;
        int rook_to   = (to_col == 6) ? 5 : 3;
        board->squares[from_row][rook_to] = board->squares[from_row][rook_from];
        board->squares[from_row][rook_from].type = PIECE_NONE;
        board->squares[from_row][rook_from].color = COLOR_NONE;
        is_castling = true;
    }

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
        iscapture = true;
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

    if (moving_piece.type == PIECE_KING) {
        if (moving_piece.color == PIECE_WHITE)
            board->castling.white_kingside = board->castling.white_queenside = false;
        else
            board->castling.black_kingside = board->castling.black_queenside = false;
    }
    // a rook leaving its corner, or being captured there
    if ((from_row == 7 && from_col == 7) || (to_row == 7 && to_col == 7)) board->castling.white_kingside = false;
    if ((from_row == 7 && from_col == 0) || (to_row == 7 && to_col == 0)) board->castling.white_queenside = false;
    if ((from_row == 0 && from_col == 7) || (to_row == 0 && to_col == 7)) board->castling.black_kingside = false;
    if ((from_row == 0 && from_col == 0) || (to_row == 0 && to_col == 0)) board->castling.black_queenside = false;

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
    }else if(is_castling){
        PlayChessSound(sound , SOUND_CASTLING);
    }else{
        PlayChessSound(sound , SOUND_MOVE);
    }
    return true;

}
/* place the piece to its respective position at start */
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

