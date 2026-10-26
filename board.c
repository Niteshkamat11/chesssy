#include "piece.h"
#define light_square (Color){220 , 229 , 237 , 255} //light grey box color
#define dark_square (Color){ 125 , 155 , 178 , 255} //muted steel blue clor 
#define board_selection (Color){120, 197, 176, 150}
#include "board.h"
#include "raylib.h"

#define board_size 8

void DrawBoard(Board *board,int Posx , int Posy , int square_size , int selected_row , int selected_coloumn ,PieceTextures *textures){
    int start_x = Posx;

    //creating array for rank for labeling the square
    const char number[] = {'8' , '7' , '6' ,'5' , '4' , '3' , '2' , '1' , '\0' }; 

    for(int i = 0 ; i < board_size ; i++){
        for(int j = 0 ; j<board_size ; j++){

            char rank[] = {number[i] , '\0'}; //since drawtext accept string literal and need address
                                              //and does traversing implementing this array so that
                                              //only one letter appropriate one is added in box

            if(i % 2 == 0){ // i is row and we want alternate color so this helps to do it 

                if(j%2 == 0){ //this ensure alternate color square which is lightsquare in a row.
                    DrawRectangle(Posx, Posy, square_size, square_size, light_square);
                    if(j == 0){ // we always want rank labeling in begining square of each row
                                // so it is obvious that posx will be 0 at begining 

                        DrawText(rank, Posx + 3, Posy +2, 10, BLACK); //drawtext
                    }
                }else{ //ensure alternate color square which is darksquare  in a row
                    DrawRectangle(Posx , Posy , square_size , square_size , dark_square);
                }
            }else{ //if statement fails then else runs giving alternate square color
                if(j %2 == 0){
                    DrawRectangle(Posx , Posy , square_size , square_size , dark_square);
                    if( j == 0 )
                        DrawText(rank, Posx + 3, Posy + 2, 10, BLACK);
                }else{
                    DrawRectangle(Posx, Posy, square_size, square_size, light_square);

                }
            }

            if( i == selected_row && j == selected_coloumn){
                DrawRectangle(Posx , Posy , square_size , square_size , board_selection);
            }
            if(board->squares[i][j].type != NONE ){
                Texture2D current_texture = {0};
                switch(board->squares[i][j].type){
                    case PAWN:
                        current_texture = board->squares[i][j].who == white_peice
                            ? textures->white_pawn
                            : textures->black_pawn;
                        break;
                    case ROOK:
                        current_texture = board->squares[i][j].who == white_peice
                            ? textures->white_rook
                            : textures->black_rook;
                        break;
                    case KNIGHT:
                        current_texture = board->squares[i][j].who == white_peice
                            ? textures->white_knight
                            : textures->black_knight;
                        break;
                    case BISHOP:
                        current_texture = board->squares[i][j].who == white_peice
                            ? textures->white_bishop
                            : textures->black_bishop;
                        break;
                    case QUEEN:
                        current_texture = board->squares[i][j].who == white_peice
                            ? textures->white_queen
                            : textures->black_queen;
                        break;
                    case KING:
                        current_texture = board->squares[i][j].who == white_peice
                            ? textures->white_king
                            : textures->black_king;
                        break;
                    default:
                        break;

                }
                if(current_texture.id == 0){
                    continue;
                }
                Rectangle source  = {
                    0 , 0,
                    (float)current_texture.width,
                    (float)current_texture.height
                };
                Rectangle destination = {
                    (float)Posx,
                    (float)Posy,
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
            Posx+= square_size; //after one j = 0 finsihes we want to draw next square next to 1st one incrementing
                                //when in one row 8 box is drawn .  we want to come to next line which is postion x = 0 , y = 80 
        }
        Posx = start_x;
        Posy += square_size;
    }
    //array implementation for file 
    const char letter[] = {'a' , 'b' , 'c' , 'd' , 'e', 'f' , 'g' , 'h' , '\0'};
    //explictily setting the posx to 0 because we want to label last row boxes a to h . 
    //so from starting 1st box we want to bring position to posx 1st value that was passed in function for the 
    //first time and keeping y as same . letting us to write whatever we want in last row 1st box
    Posx = start_x;

    for(int i = 0 ; i<board_size ; i++){ // loop for accessing last row all 8 boxes
        char file[] = {letter[i] , '\0'}; //since drawtext requres address of string literal and it does traversing
                                          //we are making array of one letter that even traversing does only 
                                          //add one letter
        DrawText(file , Posx+(square_size -10) , Posy-12  ,  10 , BLACK); //drawtext into all square of last row perfectly
        Posx+=square_size; //we want every sqaure so after each box is done we want to shift to next box of last row so 
                           //adding posx current value by square_size  will shift it to next box
    }
}

