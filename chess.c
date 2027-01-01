#include "raylib.h"
#include "piece.h"
#include "board.h"
#include "input.h"
#include "board_state.h"
#include "theme.h"
#include "piece_set.h"
#include "timer.h"
#include "sound.h"
#include <math.h>
#include "movement.h"
#include <stddef.h>

#define BACKGROUND_COLOR (Color){ 18  , 25, 36 , 255} // dark blue-charcoal
#define PLAYER_PANEL (Color){43, 57, 74, 255} // muted slae grey ches
#define CONTAINER_COLOR (Color){25 , 35 , 48, 255} //for contaner and sidebar
#define TEXT_COLOR (Color){241 , 245 , 249, 255} //readable against dark panel
#define SECONDARY_TEXT (Color){190, 194, 207, 255}
#define ACCENT (Color){ 91,158,255 ,255}

static void UnloadPieceTextures(PieceTextures *textures)
{
    UnloadTexture(textures->white_pawn);
    UnloadTexture(textures->white_rook);
    UnloadTexture(textures->white_knight);
    UnloadTexture(textures->white_bishop);
    UnloadTexture(textures->white_queen);
    UnloadTexture(textures->white_king);

    UnloadTexture(textures->black_pawn);
    UnloadTexture(textures->black_rook);
    UnloadTexture(textures->black_knight);
    UnloadTexture(textures->black_bishop);
    UnloadTexture(textures->black_queen);
    UnloadTexture(textures->black_king);
}


static void DrawClock(
    Rectangle bar,
    Font font,
    int font_px,
    float dpi,
    float seconds,
    PieceColor player_color,
    PieceColor current_turn
)
{
    Rectangle box = {
        bar.x + bar.width - roundf(105 * dpi),
        bar.y + roundf(8 * dpi),
        roundf(95 * dpi),
        bar.height - roundf(16 * dpi)
    };

    bool active = (player_color == current_turn);

    Color background;
    Color text_color;

    if (player_color == PIECE_WHITE) {
        background = active ? RAYWHITE : (Color){180, 180, 180, 255};
        text_color = BLACK;
    } else {
        background = active ? BLACK : (Color){75, 75, 75, 255};
        text_color = RAYWHITE;
    }

    DrawRectangleRounded(box, 0.25f, 8, background);

    char buf[16];
    Timer_Format(seconds, buf, sizeof(buf));

    float size = (float)font_px;
    Vector2 text = MeasureTextEx(font, buf, size, 0);

    DrawTextEx(
        font,
        buf,
        (Vector2){
            roundf(box.x + (box.width - text.x) / 2),
            roundf(box.y + (box.height - text.y) / 2)
        },
        size,
        0,
        text_color
    );
}

#ifndef __ANDROID__
// from GLFW, which is already inside raylib
typedef struct GLFWwindow GLFWwindow;
GLFWwindow *glfwGetCurrentContext(void);
void glfwGetWindowSize(GLFWwindow *window, int *width, int *height);
void glfwGetWindowContentScale(GLFWwindow *window, float *x, float *y);
#endif

int main(int argc , char * argv[])
{
    (void)argc;
    (void)argv;

    ChangeDirectory(GetApplicationDirectory());

    unsigned int flags = (FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT); //this tells raylib that window we are about to create is resizeable
#ifdef __APPLE__
    flags |= FLAG_WINDOW_HIGHDPI;
#endif
    SetConfigFlags(flags);
#ifdef __ANDROID__
    InitWindow(0, 0, "Chessy"); //phone full screen
#else
    InitWindow(1280, 800, "Chessy"); //Desktop window
#endif

    if (!IsWindowReady()) 
    {
        TraceLog(LOG_ERROR, "Failed to initialize window");
        return 1;
    }
#ifndef __ANDROID__
    SetWindowMinSize(800 , 600 );
#endif
    ChessSound sound = {0};
    LoadChessSound(&sound);

    PieceSetType selected_pieces = PIECES_STAUNTY;
    PieceTextures textures = LoadPieceSet(selected_pieces);

    if (
            !IsTextureValid(textures.white_pawn) ||
            !IsTextureValid(textures.white_rook) ||
            !IsTextureValid(textures.white_knight) ||
            !IsTextureValid(textures.white_bishop) ||
            !IsTextureValid(textures.white_queen) ||
            !IsTextureValid(textures.white_king) ||

            !IsTextureValid(textures.black_pawn) ||
            !IsTextureValid(textures.black_rook) ||
            !IsTextureValid(textures.black_knight) ||
            !IsTextureValid(textures.black_bishop) ||
            !IsTextureValid(textures.black_queen) ||
            !IsTextureValid(textures.black_king) 
        )
    {
        TraceLog(LOG_ERROR, "Failed to load one or more piece textures");
        UnloadChessSound(&sound);
        UnloadPieceTextures(&textures);
        CloseWindow();
        return 1;
    }

    Font name_font = {0}, rating_font = {0}, clock_font = {0};
    float loaded = 0.0f;
    SetTargetFPS(60); //setting fps = 60
    int selected_row = -1;
    int selected_column = -1;

    SetWindowFocused(); //this ensure window can be focused 
    Board board = {0};
    StartingPosition(&board);
    board.promotion.Active = false;
    ThemeType selected_theme = THEME_CHESSY; 
    BoardTheme current_theme = GetTheme(selected_theme);
    ChessTimer timer;
    Timer_Init(&timer, 10 * 60);

    bool dragging = false;
    int checked_turn = -1;
    bool checkmate = false, stalemate = false;
    while (!WindowShouldClose()) {

        float dpi = 1.0f; //how big to draw things
        float res = 1.0f; //extra pixels behind each unit (Mac)

#if defined(__APPLE__)
        res = (float)GetRenderWidth() / GetScreenWidth();
#elif !defined(__ANDROID__)
        int win_w = 0, win_h = 0;
        float scale_y = 1.0f;
        GLFWwindow *window = glfwGetCurrentContext();
        glfwGetWindowSize(window, &win_w, &win_h);
        glfwGetWindowContentScale(window, &dpi, &scale_y);
        if (win_w > 0 && win_h > 0) {
            SetMouseScale((float)GetRenderWidth() / win_w,
                    (float)GetRenderHeight() / win_h);
        }
#endif

#ifdef __ANDROID__
        dpi = GetScreenWidth() / 400.0f;   // treat the phone as 400 units wide
#endif

        int name_size = (int)roundf(22 * dpi);
        int rating_size = (int)roundf(16 *dpi);
        int clock_size =(int)roundf(24 * dpi);

        if(loaded != dpi * res){
            if(loaded > 0){
                UnloadFont(name_font);
                UnloadFont(rating_font);
                UnloadFont(clock_font);

            }
            loaded = dpi * res;
            const char *path = "assets/fonts/Nunito-Medium.ttf";
            name_font   = LoadFontEx(path, (int)roundf(22 * loaded), 0, 0);
            rating_font = LoadFontEx(path, (int)roundf(16 * loaded), 0, 0);
            clock_font  = LoadFontEx(path, (int)roundf(24 * loaded), 0, 0);
            SetTextureFilter(name_font.texture, TEXTURE_FILTER_BILINEAR);
            SetTextureFilter(rating_font.texture, TEXTURE_FILTER_BILINEAR);
            SetTextureFilter(clock_font.texture, TEXTURE_FILTER_BILINEAR);
        }
#ifdef __ANDROID__
        int margin = (int)roundf(8 * dpi) ;
        int sidebar_width = 0 , layout_gap = 0 ;
#else
        int margin = (int)roundf(24 * dpi) ;
        int sidebar_width = (int)roundf(280 * dpi) ;
        int layout_gap = (int)roundf(20 * dpi) ;
#endif
        int padding = (int)roundf(5 * dpi) ; // inner space between container and board 
        int player_bar_height = (int)roundf(56 * dpi) ; //height of panel
        int panel_board_gap = (int)roundf(12 * dpi) ;


        //timer
        Timer_Update(&timer, board.current_turn, GetFrameTime());


        if (checked_turn != (int)board.current_turn) {   // runs only when the turn changes
            checked_turn = board.current_turn;
            bool no_moves = !HasAnyLegalMove(&board);
            bool in_check = IsKingInCheck(&board, board.current_turn);
            checkmate = no_moves && in_check;
            stalemate = no_moves && !in_check;
        }

        const char *result = NULL;
        if (checkmate) result = board.current_turn == PIECE_WHITE ?
            "Checkmate! Opponent wins - press R" : "Checkmate! You win - press R";
        else if (stalemate) result = "Stalemate - press R";
        else if (timer.white_time <= 0) result = "Opponent wins on time - press R";
        else if (timer.black_time <= 0) result = "You win on time - press R";

        if (result) { timer.running = false; dragging = false; }
        
#ifdef __ANDROID__
        bool restart = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
#else
        bool restart = IsKeyPressed(KEY_R);
#endif
        if (result && restart) {             // new game
            StartingPosition(&board);
            Timer_Init(&timer, 10 * 60);
            selected_row = selected_column = -1;
            checked_turn = -1;
            checkmate = stalemate = false;
            result = NULL;
        }



        int window_width = GetScreenWidth(); //get the actual window width
        int window_height = GetScreenHeight(); //actual window height
        int available_width =  window_width - (2 *margin); //after margin actual width for us 
        int available_height  = window_height - (2 * margin); //actual height after margin is left
        int chess_area_width = available_width - sidebar_width - layout_gap;
        int max_board_width = chess_area_width - (2 * padding);
        int max_board_height = available_height - (2 * padding) - (2 * player_bar_height) - (2*panel_board_gap); //leaving space for panel and padding
        int board_pixels = max_board_width < max_board_height ? max_board_width : max_board_height;
        board_pixels = board_pixels >= 0? board_pixels : 0;
        
        int square_size = board_pixels/BOARD_SIZE;
        if (square_size <= 0) {
            BeginDrawing();
            ClearBackground(BACKGROUND_COLOR);
            EndDrawing();
            continue;
        }

        int container_height = board_pixels +( 2 * player_bar_height) + (2 *padding)+(2*panel_board_gap);
        int container_width = board_pixels  + (2 *padding);
        int container_x = margin;
#ifdef __ANDROID__
        container_x = (window_width - container_width) /2;
#endif
        int board_x = container_x + padding; 
        int container_y = (window_height - container_height) / 2;
        int board_y = container_y + padding + player_bar_height + panel_board_gap;

//for android ui board debugging
#ifdef __ANDROID__
        static bool screen_logged = false;

        if (!screen_logged) {
            TraceLog(LOG_INFO,
                    "CHESSY_SCREEN: Screen=%dx%d Render=%dx%d Board=%d,%d Square=%d",
                    GetScreenWidth(), GetScreenHeight(),
                    GetRenderWidth(), GetRenderHeight(),
                    board_x, board_y, square_size
                    );

            screen_logged = true;
        }
#endif
        
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && timer.running){
            int row , column;
            if(board.promotion.Active){
                Vector2 mouse = GetMousePosition();

                int promotion_col = board.promotion.to_col;
                bool white_promotion = board.promotion.to_row == 0;

                float panel_x = board_x + promotion_col * square_size;
                bool promotion_option_clicked = false;

                for (int i = 0; i < 4; i++) {

                    int row = white_promotion ? i : 7 - i;
                    float y = board_y + row * square_size;

                    Rectangle option_rect = {
                        panel_x,
                        y,
                        square_size,
                        square_size
                    };

                    if (CheckCollisionPointRec(mouse, option_rect)) {
                        promotion_option_clicked = true;
                        PieceType chosen_piece;

                        switch (i) {
                            case 0: chosen_piece = PIECE_QUEEN;  break;
                            case 1: chosen_piece = PIECE_ROOK;   break;
                            case 2: chosen_piece = PIECE_BISHOP; break;
                            case 3: chosen_piece = PIECE_KNIGHT; break;
                            default: continue;
                        }
                        MovePiece(
                                &board,
                                board.promotion.from_row,
                                board.promotion.from_col,
                                board.promotion.to_row,
                                board.promotion.to_col,
                                &sound,
                                chosen_piece
                                );

                        selected_row = -1;
                        selected_column = -1;
                    }
                }
                if (!promotion_option_clicked) {
                    board.promotion.Active = false;
                    selected_row = -1;
                    selected_column = -1;
                }

            }else{
                if(mouse_to_board(GetMouseX() , GetMouseY() , board_x , board_y , square_size , &row , &column)){
                    if(selected_row == -1)
                    {
                        if(board.squares[row][column].type != PIECE_NONE && board.squares[row][column].color == board.current_turn)
                        {

                            selected_row = row;
                            selected_column = column;
                            dragging = true;
                        }
                    } 
                    else
                    {


                        if(MovePiece(&board, selected_row,  selected_column, row, column , &sound , PIECE_NONE)){
                            selected_column = -1;
                            selected_row = -1;
                        }

                        if(board.squares[row][column].type != PIECE_NONE && board.squares[row][column].color == board.current_turn){
                            selected_row = row;
                            selected_column = column;
                            dragging = true;
                        }
                    }
                }   
            }
        }

        if (dragging && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            dragging = false;
            int row, column;
            if (timer.running && selected_row != -1 &&
                    mouse_to_board(GetMouseX(), GetMouseY(), board_x, board_y, square_size, &row, &column) &&
                    (row != selected_row || column != selected_column))

            {
                if(MovePiece(&board, selected_row, selected_column, row, column, &sound, PIECE_NONE))
                    selected_row =  selected_column = -1;

                else 
                    PlayChessSound(&sound, SOUND_ILLMOVE);
            }
        }

        Rectangle PlayerBar = {
            .x =container_x + padding ,
            .y = container_y + padding,
            .width = board_pixels,
            .height = player_bar_height,
        }; //intiliazing value to field of  structure rectangle.
        
        Rectangle BottomPlayerBar = {
            .x = container_x + padding,
            .y = board_y + board_pixels + panel_board_gap,
            .width = board_pixels,
            .height = player_bar_height,
        };
        Rectangle ChessContainer = {
            .x =  container_x, 
            .y = container_y , 
            .width = container_width,
            .height = container_height,
        };
        BeginDrawing(); //start the drawing 
        ClearBackground(BACKGROUND_COLOR);//this clears the screen and add backgroundcolor
        DrawRectangleRounded(ChessContainer, 0.03, 4, CONTAINER_COLOR);
        DrawRectangleRounded(BottomPlayerBar, 0.2, 8, PLAYER_PANEL);
        DrawRectangleRounded(PlayerBar, 0.2, 8, PLAYER_PANEL);

        DrawCircle(PlayerBar.x + (int)roundf(30 *dpi) ,PlayerBar.y + player_bar_height / 2,(int)roundf(18 *dpi) ,(Color){83, 106, 130, 255});
        DrawCircle(BottomPlayerBar.x + (int)roundf(30 * dpi) ,BottomPlayerBar.y + player_bar_height / 2,(int)roundf(18 * dpi) ,(Color){83, 106, 130, 255});

        DrawTextEx(name_font,"Opponent",(Vector2){PlayerBar.x + (int)roundf(56 * dpi) , PlayerBar.y + (int)roundf(5 * dpi) },name_size,0,  TEXT_COLOR);
        DrawTextEx(rating_font,"1200 ELO",(Vector2){PlayerBar.x + (int)roundf(56 * dpi) ,PlayerBar.y + (int)roundf(30 * dpi) },rating_size,0,SECONDARY_TEXT);

        DrawTextEx(name_font,"you",(Vector2){ BottomPlayerBar.x + (int)roundf(56 * dpi)  , BottomPlayerBar.y + (int)roundf(5 * dpi)}, name_size ,0, TEXT_COLOR);
        DrawTextEx(rating_font,"1200 ELO",(Vector2){BottomPlayerBar.x + (int)roundf(56 * dpi) , BottomPlayerBar.y + (int)roundf(30 * dpi) },rating_size,0,SECONDARY_TEXT);
        
        DrawClock(PlayerBar, clock_font, clock_size, dpi,timer.black_time,PIECE_BLACK, board.current_turn );
        DrawClock(BottomPlayerBar, clock_font, clock_size,dpi, timer.white_time,PIECE_WHITE, board.current_turn );

        DrawBoard(&board,board_x , board_y , square_size , selected_row , selected_column,&textures,&current_theme , dragging , checkmate); //calling fxn for drawing chess board
        if (dragging && selected_row != -1) {
            Texture2D t = GetPieceTexture(board.squares[selected_row][selected_column], &textures);
            Vector2 m = GetMousePosition();
            DrawTexturePro(t,
                    (Rectangle){0, 0, t.width, t.height},
                    (Rectangle){m.x - square_size / 2.0f, m.y - square_size / 2.0f, square_size, square_size},
                    (Vector2){0, 0}, 0.0f, WHITE);
        }
        if (board.promotion.Active) {

            int promotion_col = board.promotion.to_col;
            bool white_promotion = board.promotion.to_row == 0;

            float option_size = square_size;

            float panel_x = board_x + promotion_col * square_size;
            float panel_y = board_y;

            Color promotion_color = (Color){250, 250, 250, 255};
            
            /* Drawing shadow so that promotion squares look little bit elevated */
            int shadow_start_row = white_promotion ? 0 : 4;
            float shadow_x = (promotion_col == 7) ? panel_x -(int)roundf(4 * dpi) : panel_x + (int)roundf(4 * dpi);
            DrawRectangle(
                    shadow_x,
                    board_y + shadow_start_row * square_size + (int)roundf(4 * dpi),
                    option_size,
                    square_size * 4 ,
                    (Color){0, 0, 0, 90}
                    );


            for (int i = 0; i < 4; i++) {


                int row = white_promotion ? i : 7 - i;

                float y = panel_y + row * square_size;

                DrawRectangle(
                        panel_x,
                        y,
                        option_size,
                        option_size,
                        promotion_color
                        );
                Piece promotion_piece = {0};

                promotion_piece.color = board.squares[board.promotion.from_row][board.promotion.from_col].color;

                switch (i) {
                    case 0: promotion_piece.type = PIECE_QUEEN;  break;
                    case 1: promotion_piece.type = PIECE_ROOK;    break;
                    case 2: promotion_piece.type = PIECE_BISHOP;  break;
                    case 3: promotion_piece.type = PIECE_KNIGHT; break;
                }
                Texture2D piece_texture = {0};
                switch (promotion_piece.type) {
                    case PIECE_QUEEN:
                        piece_texture = promotion_piece.color == PIECE_WHITE ?
                            textures.white_queen : textures.black_queen;
                        break;

                    case PIECE_ROOK:
                        piece_texture = promotion_piece.color == PIECE_WHITE ?
                            textures.white_rook : textures.black_rook;
                        break;

                    case PIECE_BISHOP:
                        piece_texture = promotion_piece.color == PIECE_WHITE ?
                            textures.white_bishop : textures.black_bishop;
                        break;

                    case PIECE_KNIGHT:
                        piece_texture = promotion_piece.color == PIECE_WHITE ?
                            textures.white_knight : textures.black_knight;
                        break;
                    default:
                        break;
                }

                float piece_padding = square_size * 0.08f;

                DrawTexturePro(
                        piece_texture,
                        (Rectangle){0, 0, piece_texture.width, piece_texture.height},
                        (Rectangle){
                        panel_x + piece_padding,
                        y + piece_padding,
                        option_size - 2 * piece_padding,
                        option_size - 2 * piece_padding
                        },
                        (Vector2){0, 0},
                        0.0f,
                        WHITE
                        );

            }

        }

        if (result) {
        #ifdef __ANDROID__
            float font_size = name_size;
            Vector2 s = MeasureTextEx(name_font, result, font_size, 0);
            if (s.x > board_pixels - 40) {      // too wide: shrink to fit
                font_size *= (board_pixels - 40) / s.x;
                s = MeasureTextEx(name_font, result, font_size, 0);
            }
            Vector2 p = { board_x + (board_pixels - s.x) / 2, board_y + (board_pixels - s.y) / 2 };
            DrawRectangle(p.x - 16, p.y - 12, s.x + 32, s.y + 24, (Color){0, 0, 0, 210});
            DrawTextEx(name_font, result, p, font_size, 0, RAYWHITE);
        #else 
            Vector2 s = MeasureTextEx(name_font, result, name_size, 0);
            Vector2 p = {
                board_x + (board_pixels - s.x) /2 ,
                board_y + (board_pixels - s.y) /2
            };
            DrawRectangle(p.x - 16, p.y - 12, s.x + 32, s.y + 24, (Color){0, 0, 0, 210});
            DrawTextEx(name_font, result, p, name_size, 0, RAYWHITE);
        #endif
        }
        EndDrawing(); //end drawing 
    }
    UnloadFont(name_font);
    UnloadFont(rating_font);
    UnloadFont(clock_font);
    UnloadPieceTextures(&textures);

    UnloadChessSound(&sound);

    CloseWindow(); //close the window

    return 0;
}


