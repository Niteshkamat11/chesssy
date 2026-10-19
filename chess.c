#define lightsquare (Color){220 , 227 , 232 , 255}
#define darksquare (Color){ 143 , 168 , 181 , 190}
#define backgroundColor (Color){ 69  , 75, 82 , 255}
#define boardSize 8
#include "raylib.h"

void DrawBoard(int Posx , int Posy ){

    const char number[] = {'8' , '7' , '6' ,'5' , '4' , '3' , '2' , '1' , '\0' };
    const char letter[] = {'a' , 'b' , 'c' , 'd' , 'e', 'f' , 'g' , 'h' , '\0'};

    for(int i = 0 ; i < boardSize ; i++){
        for(int j = 0 ; j<boardSize ; j++){

            char rank[] = {number[i] , '\0'};

            if(i % 2 == 0){

                if(j%2 == 0){
                    DrawRectangle(Posx, Posy, 80, 80, lightsquare);
                    if(Posx == 0){

                        DrawText(rank, Posx + 8, Posy +2, 10, BLACK);
                    }
                }else{
                    DrawRectangle(Posx , Posy , 80 , 80 , darksquare);
                }
            }else{
                if(j %2 == 0){
                    DrawRectangle(Posx , Posy , 80 , 80 , darksquare);
                    if(!Posx )
                        DrawText(rank, Posx + 8, Posy + 2, 0, BLACK);
                }else{
                    DrawRectangle(Posx, Posy, 80, 80, lightsquare);

                }
            }


            Posx+= 80;
        }
        Posx = 0;
        Posy += 80;
    }

}
int main(void){

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1200, 800, "Chessy");
    SetTargetFPS(60);

    SetWindowFocused();

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(backgroundColor);
        DrawBoard(0 , 0);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
