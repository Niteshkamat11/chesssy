#define background_Color (Color){ 18  , 25, 36 , 255} // dark blue-charcoal
#define player_panel (Color){43, 57, 74, 255} // muted slae grey ches
#define board_size 8 //size of board . 8 box , 8 row , 8 column
#define container_color (Color){25 , 35 , 48, 255} //for contaner and sidebar
#define text_color (Color){241 , 245 , 249, 255} //readable against dark panel
#define secondary_text (Color){190, 194, 207, 255}
#define accent (Color){ 91,158,255 ,255}

#include "raylib.h"
#include "board.h"
#include "input.h"
#include "board_state.h"
int main(void){

    SetConfigFlags(FLAG_WINDOW_RESIZABLE); //this tells raylib that window we are about to create is resizeable
    InitWindow(1280, 800, "Chessy"); //this creates a intial window later we will calculate everything dynamically
    PieceTextures textures = {
        .white_pawn   = LoadTexture("assets/pieces/standard/wp.png"),
        .white_rook   = LoadTexture("assets/pieces/standard/wr.png"),
        .white_knight = LoadTexture("assets/pieces/standard/wn.png"),
        .white_bishop = LoadTexture("assets/pieces/standard/wb.png"),
        .white_queen  = LoadTexture("assets/pieces/standard/wq.png"),
        .white_king   = LoadTexture("assets/pieces/standard/wk.png"),

        .black_pawn   = LoadTexture("assets/pieces/standard/bp.png"),
        .black_rook   = LoadTexture("assets/pieces/standard/br.png"),
        .black_knight = LoadTexture("assets/pieces/standard/bn.png"),
        .black_bishop = LoadTexture("assets/pieces/standard/bb.png"),
        .black_queen  = LoadTexture("assets/pieces/standard/bq.png"),
        .black_king   = LoadTexture("assets/pieces/standard/bk.png"),
    };
    Font name_font = LoadFontEx(

            "/usr/share/fonts/inter/InterVariable.ttf",
            18,
            0,
            0
    );

Font rating_font = LoadFontEx(
            "/usr/share/fonts/inter/InterVariable.ttf",
            13,
            0,
            0
);
    SetTextureFilter(name_font.texture, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(rating_font.texture, TEXTURE_FILTER_BILINEAR);
    int margin = 24;


    SetTargetFPS(60); //setting fps = 60
    int selected_row = -1;
    int selected_column = -1;

    SetWindowFocused(); //this ensure window can be focused 
    Board board;
    StartingPosition(&board);
    while (!WindowShouldClose()) {

        int window_width = GetScreenWidth(); //get the actual window width
        int window_height = GetScreenHeight(); //actual window height
        int available_width =  window_width - (2 *margin); //after margin actual width for us 
        int available_height  = window_height - (2 * margin); //actual height after margin is left
        int sidebar_width = 280;
        int layout_gap = 20;
        int chess_area_width = available_width - sidebar_width - layout_gap;
        int padding = 5; // inner space between container and board 
        int player_bar_height = 56; //height of panel
        int panel_board_gap = 12;
        int max_board_width = chess_area_width - (2 * padding);
        int max_board_height = available_height - (2 * padding) - (2 * player_bar_height) - (2*panel_board_gap); //leaving space for panel and padding
        int board_pixels = max_board_width < max_board_height ? max_board_width : max_board_height;
        int square_size = board_pixels/board_size;
        int container_height = board_pixels +( 2 * player_bar_height) + (2 *padding)+(2*panel_board_gap);
        int container_width = board_pixels  + (2 *padding);
        int container_x = margin;
        int board_x = container_x + padding; 
        int container_y = (window_height - container_height) / 2;
        int board_y = container_y + padding + player_bar_height + panel_board_gap;

        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            int row , column;

            if(mouse_to_board(GetMouseX() , GetMouseY() , board_x , board_y , square_size , &row , &column)){
                if(selected_row == -1){
                    if(board.squares[row][column].type != NONE){

                        selected_row = row;
                        selected_column = column;
                    }
                } 
                else{
                    movePiece(&board, selected_row,  selected_column, row, column);
                    selected_column = -1;
                    selected_row = -1;
                }
            }else{
                selected_row = -1;
                selected_column = -1;
            }
        }

        Rectangle playerBar = {
            .x =container_x + padding ,
            .y = container_y + padding,
            .width = board_pixels,
            .height = player_bar_height,
        }; //intiliazing value to field of  structure rectangle.
        
        Rectangle bottomPlayerBar = {
            .x = container_x + padding,
            .y = board_y + board_pixels + panel_board_gap,
            .width = board_pixels,
            .height = player_bar_height,
        };
        Rectangle chessContainer = {
            .x =  container_x, 
            .y = container_y , 
            .width = container_width,
            .height = container_height,
        };
        BeginDrawing(); //start the drawing 
        ClearBackground(background_Color);//this clears the screen and add backgroundcolor
        DrawRectangleRounded(chessContainer, 0.03, 4, container_color);
        DrawRectangleRounded(bottomPlayerBar, 0.2, 8, player_panel);
        DrawRectangleRounded(playerBar, 0.2, 8, player_panel);

        DrawCircle(playerBar.x + 30,playerBar.y + player_bar_height / 2,18,(Color){83, 106, 130, 255});
        DrawCircle(bottomPlayerBar.x + 30,bottomPlayerBar.y + player_bar_height / 2,18,(Color){83, 106, 130, 255});
        DrawTextEx(name_font,"Opponent",(Vector2){playerBar.x + 56, playerBar.y + 5},18,0,  text_color);

        DrawTextEx(rating_font,"1200 ELO",(Vector2){playerBar.x + 56,playerBar.y + 30},13,0,secondary_text);
        DrawTextEx(name_font,"you",(Vector2){ bottomPlayerBar.x + 56 , bottomPlayerBar.y + 5}, 18 ,0, text_color);

        DrawTextEx(rating_font,"1200 ELO",(Vector2){bottomPlayerBar.x + 56, bottomPlayerBar.y + 30},13,0,secondary_text);

        DrawBoard(&board,board_x , board_y , square_size , selected_row , selected_column,&textures); //calling fxn for drawing chess board
        EndDrawing(); //end drawing 
    }
    UnloadFont(name_font);
    UnloadFont(rating_font);
    UnloadTexture(textures.white_pawn);
    UnloadTexture(textures.white_rook);
    UnloadTexture(textures.white_knight);
    UnloadTexture(textures.white_bishop);
    UnloadTexture(textures.white_queen);
    UnloadTexture(textures.white_king);

    UnloadTexture(textures.black_pawn);
    UnloadTexture(textures.black_rook);
    UnloadTexture(textures.black_knight);
    UnloadTexture(textures.black_bishop);
    UnloadTexture(textures.black_queen);
    UnloadTexture(textures.black_king);
    CloseWindow(); //close the window

    return 0;
}


