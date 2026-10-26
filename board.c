#define light_square (Color){220 , 229 , 237 , 255} //light grey box color
#define dark_square (Color){ 125 , 155 , 178 , 255} //muted steel blue clor 
#define board_selection (Color){120, 197, 176, 150}
#include "board.h"
#include "raylib.h"

#define board_size 8

void DrawBoard(Board *board,int Posx , int Posy , int square_size , int selected_row , int selected_coloumn ){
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
                char symbol;
                switch(board->squares[i][j].type){
                    case ROOK : 
                        symbol = 'R';
                        break;
                    case PAWN : 
                        symbol = 'P';
                        break;
                    case KNIGHT :
                        symbol = 'N';
                        break;
                    case KING:
                        symbol = 'K';
                        break;
                    case BISHOP:
                        symbol = 'B';
                        break;
                    case QUEEN :
                        symbol = 'Q';
                        break;
                    default:
                        symbol = '?';
                        break; 

                }
                char text[] = {symbol, '\0'};
                int font_size = square_size / 2;
                int text_width = MeasureText(text, font_size);
                DrawText(
                        text,
                        Posx + (square_size - text_width) / 2,
                        Posy + (square_size - font_size) / 2,
                        font_size,
                        BLACK
                    );
                //posx to 80 helps to move right at 80 postion and draw next square . 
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

