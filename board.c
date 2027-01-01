#include "board.h"
#include "board_state.h"
#include "movement.h"
#include <math.h>
Texture2D GetPieceTexture(Piece piece, PieceTextures *textures)
{
    switch(piece.type)
    {
        case PIECE_PAWN:
            return  piece.color == PIECE_WHITE
                ? textures->white_pawn
                : textures->black_pawn;
        case PIECE_ROOK:
            return piece.color == PIECE_WHITE
                ? textures->white_rook
                : textures->black_rook;
        case PIECE_KNIGHT:
            return piece.color == PIECE_WHITE
                ? textures->white_knight
                : textures->black_knight;
        case PIECE_BISHOP:
            return piece.color == PIECE_WHITE
                ? textures->white_bishop
                : textures->black_bishop;
        case PIECE_QUEEN:
            return piece.color == PIECE_WHITE
                ? textures->white_queen
                : textures->black_queen;
        case PIECE_KING:
            return piece.color == PIECE_WHITE
                ? textures->white_king
                : textures->black_king;
        default:
            return (Texture2D){0};

    }
}

#ifdef __ANDROID__
static void DrawCaptureCorners(float cx, float cy, float size, Color color)
{
    float half = size / 2.0f;
    float radius = size * 0.56f;
    float start = acosf(half / radius);
    float end = PI / 2.0f - start;

    for (int c = 0; c < 4; c++) {
        float sx = (c == 0 || c == 3) ? 1.0f : -1.0f;
        float sy = (c < 2) ? 1.0f : -1.0f;
        Vector2 corner = { cx + sx * half, cy + sy * half };

        for (int i = 0; i < 8; i++) {
            float a = start + (end - start) * i / 8;
            float b = start + (end - start) * (i + 1) / 8;
            Vector2 p = { cx + sx * radius * cosf(a), cy + sy * radius * sinf(a) };
            Vector2 q = { cx + sx * radius * cosf(b), cy + sy * radius * sinf(b) };
            if (sx * sy > 0) DrawTriangle(corner, p, q, color);
            else             DrawTriangle(corner, q, p, color);
        }
    }
}
#endif

void DrawBoard(Board *board,
        int board_x , int board_y ,
        int square_size , 
        int selected_row , int selected_column ,
        PieceTextures *textures,
        const BoardTheme *theme,
        bool dragging,
        bool checkmate
        )
{
    static double checkmate_start_time = -1.0;

    if (checkmate) {
        if (checkmate_start_time < 0.0) {
            checkmate_start_time = GetTime();
        }
    } else {
        checkmate_start_time = -1.0;
    }
    int start_x = board_x;

    int king_row = -1;
    int king_col = -1;

    bool king_in_check = IsKingInCheck(board, board->current_turn);

    if(king_in_check) FindKing(board, board->current_turn, &king_row, &king_col);

    //creating array for rank for labeling the square
    const char ranks[] = "87654321";
    
    /* calculate legal move only when the selection changes */
    static bool legal[BOARD_SIZE][BOARD_SIZE];
    static int cached_row = -1, cached_col = -1;
    static PieceColor cached_turn = PIECE_WHITE;

    if (selected_row != cached_row || selected_column != cached_col ||
            board->current_turn != cached_turn) {
        cached_row = selected_row;
        cached_col = selected_column;
        cached_turn = board->current_turn;
        for (int r = 0; r < BOARD_SIZE; r++)
            for (int c = 0; c < BOARD_SIZE; c++)
                legal[r][c] = IsMoveLegal(board, selected_row, selected_column, r, c);
    }




    for(int row = 0 ; row < BOARD_SIZE ; row++)
    {
        for(int col = 0 ; col<BOARD_SIZE ; col++)
        {
            Color square_color = ((row + col) %2 ==0)
                ? theme->light_square
                : theme->dark_square;

            DrawRectangle(board_x, board_y, square_size, square_size, square_color);

            PreviousMove last = board->previous_move;
            if (last.piece_type != PIECE_NONE &&
                    ((row == last.from_row && col == last.from_col) ||
                     (row == last.to_row && col == last.to_col)))
                DrawRectangle(board_x, board_y, square_size, square_size, (Color){246 , 214, 110, 90});

            if(col == 0)
            { 
                char rank[] = {ranks[row], '\0'};
                DrawText(rank, board_x + 3, board_y +2, 10, BLACK); //drawtext
            }
            if(king_in_check && row == king_row && col == king_col){
                Vector2 center = {board_x + square_size / 2.0f, board_y + square_size / 2.0f};
                if (checkmate) {
                    float pulse = 0.5f + 0.5f * sinf((float)GetTime() * 2.5f);
                    unsigned char alpha = (unsigned char)(150 + 105 * pulse);
            #ifdef __ANDROID__
                    DrawCircleGradient(
                            center, 
                            square_size * (0.50f + 0.03f * pulse),
                            (Color){230, 0, 38, alpha},
                            (Color){230, 0, 38, 0}
                            );
            #else
                    float radius = square_size *(0.78f + 0.05f * pulse);
                    BeginScissorMode(board_x, board_y, square_size, square_size);
                    DrawCircleGradient(
                            center, 
                            radius,
                            (Color){230, 0, 38, alpha},
                            (Color){230, 0, 38, 0}
                            );
                    EndScissorMode();
            #endif
                    }else {
            #ifdef __ANDROID__

                    DrawCircleGradient(
                            center,
                            square_size * 0.6f,
                            (Color){220, 25, 25, 250},
                            (Color){220, 25, 25, 0}
                            );
            #else
                    BeginScissorMode(board_x, board_y, square_size, square_size); // draw only inside this square
                    DrawCircleGradient(
                            center,
                            square_size * 0.72f,
                            (Color){220, 25, 25, 250},
                            (Color){220, 25, 25, 0}
                            );
                    EndScissorMode();
            #endif
                }
            }
           
            if( row == selected_row && col == selected_column)
            {
                DrawRectangle(board_x , board_y , square_size , square_size , theme->selection);
            }

            if (selected_row != -1 && selected_column != -1) {
                if (legal[row][col]) {
                    Piece destination = board->squares[row][col];

                    float center_x = board_x + square_size / 2.0f;
                    float center_y = board_y + square_size / 2.0f;

                    if (destination.type == PIECE_NONE) {
                        // Legal empty square: draw a dot
                        DrawCircle(
                                center_x,
                                center_y,
                                square_size * 0.13f,
                                (Color){30, 30, 30, 100}
                                );
                    } else {
                        // Legal capture: draw a ring
                    #ifdef __ANDROID__
                        DrawCaptureCorners(center_x,center_y,square_size,(Color){100,130,65,150});
                    #else
                        BeginScissorMode(board_x, board_y, square_size, square_size);   // draw only inside this square
                        DrawRing(
                                (Vector2){center_x, center_y},
                                square_size * 0.56f,    // hole size
                                square_size * 0.75f,    // outer edge, past the corners
                                0, 360,                 // full circle
                                64,                     // smoothness
                                (Color){100, 130, 65, 150}
                                );
                        EndScissorMode();
                    #endif
                    }
                }
            }



            Piece piece = board->squares[row][col];

            bool held = dragging && row == selected_row && col == selected_column;

            if(piece.type != PIECE_NONE && !held )
            {
                Texture2D current_texture = GetPieceTexture(piece,textures);
                if(current_texture.id != 0){

                    Rectangle source  = {
                        0 , 0,
                        (float)current_texture.width,
                        (float)current_texture.height
                    };
                    Rectangle destination = {
                        (float)board_x,
                        (float)board_y,
                        (float)square_size,
                        (float)square_size
                    };
                    if (checkmate && row == king_row && col == king_col) {
                        float elapsed = GetTime() - checkmate_start_time;
                        if(elapsed < 1.2f){
                            float progress = 1.0f - elapsed / 1.2f;
                            float amplitude = 5.0f * progress * progress;
                            destination.x += sinf(elapsed * 55.0f) * amplitude;
                        }
                    }
                    DrawTexturePro(
                            current_texture,
                            source,
                            destination,
                            (Vector2){0,0},
                            0.0f,
                            WHITE
                    );
                }
            }
            board_x+= square_size; //after one j = 0 finsihes we want to draw next square next to 1st one incrementing
                                //when in one row 8 box is drawn .  we want to come to next line which is postion x = 0 , y = 80 
        }
        board_x = start_x;
        board_y += square_size;
    }
    //array implementation for file 
    const char files[] = "abcdefgh";
    //explictily setting the board_x to 0 because we want to label last row boxes a to h . 
    //so from starting 1st box we want to bring position to board_x 1st value that was passed in function for the 
    //first time and keeping y as same . letting us to write whatever we want in last row 1st box
    board_x = start_x;

    for(int i = 0 ; i<BOARD_SIZE ; i++){ // loop for accessing last row all 8 boxes
        char file[] = {files[i] , '\0'}; //since drawtext requres address of string literal and it does traversing
                                          //we are making array of one letter that even traversing does only 
                                          //add one letter
        DrawText(file , board_x+(square_size -10) , board_y-12  ,  10 , BLACK); //drawtext into all square of last row perfectly
        board_x+=square_size; //we want every sqaure so after each box is done we want to shift to next box of last row so 
                           //adding board_x current value by square_size  will shift it to next box
    }
}

