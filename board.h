
#ifndef BOARD_H
#define BOARD_H
#include "board_state.h"
#include "raylib.h"
typedef struct {
    Texture2D white_pawn;
    Texture2D white_rook;
    Texture2D white_knight;
    Texture2D white_bishop;
    Texture2D white_queen;
    Texture2D white_king;

    Texture2D black_pawn;
    Texture2D black_rook;
    Texture2D black_knight;
    Texture2D black_bishop;
    Texture2D black_queen;
    Texture2D black_king;
} PieceTextures;
void DrawBoard(Board *board,int Posx, int Posy, int square_size , int selected_row , int selected_coloumn, PieceTextures *textures);
#endif

