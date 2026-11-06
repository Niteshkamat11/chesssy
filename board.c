#include "board.h"

// #define LIGHT_SQUARE (Color){220 , 229 , 237 , 255} //light grey box color
// #define DARK_SQUARE (Color){ 125 , 155 , 178 , 255} //muted steel blue clor 
// #define BOARD_SELECTION (Color){120, 197, 176, 150}


static Texture2D GetPieceTexture(Piece piece, PieceTextures *textures)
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


void DrawBoard(Board *board,
        int board_x , int board_y ,
        int square_size , 
        int selected_row , int selected_column ,
        PieceTextures *textures,
        const BoardTheme *theme
        )
{
    int start_x = board_x;

    //creating array for rank for labeling the square
    const char ranks[] = "87654321";

    for(int row = 0 ; row < BOARD_SIZE ; row++)
    {
        for(int col = 0 ; col<BOARD_SIZE ; col++)
        {
            Color square_color = ((row + col) %2 ==0)
                ? theme->light_square
                : theme->dark_square;

            DrawRectangle(board_x, board_y, square_size, square_size, square_color);

            if(col == 0)
            { 
                char rank[] = {ranks[row], '\0'};
                DrawText(rank, board_x + 3, board_y +2, 10, BLACK); //drawtext
            }

            if( row == selected_row && col == selected_column)
            {
                DrawRectangle(board_x , board_y , square_size , square_size , theme->selection);
            }

            Piece piece = board->squares[row][col];

            if(piece.type != PIECE_NONE )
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

