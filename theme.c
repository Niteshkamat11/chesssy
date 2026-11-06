#include "theme.h"
#include "raylib.h"

BoardTheme GetTheme(ThemeType type)
{
    switch(type)
    {
        case THEME_CHESSY:
            return (BoardTheme){
                .light_square = (Color){220 , 229 , 237 , 255},
                .dark_square =  (Color){ 125 , 155 , 178 , 255},
                .selection = (Color){120, 197, 176, 150}
            };
        
        case THEME_CLASSIC:
            return (BoardTheme){
                .light_square = (Color){240 , 217 , 181 , 255},
                .dark_square =  (Color){ 181 , 136 , 99 , 255},
                .selection = (Color){120, 197, 176, 150}
            };

        case THEME_GREEN:
            return (BoardTheme){
                .light_square = (Color){238, 238, 210, 255},
                .dark_square = (Color){118, 150, 86, 255},
                .selection = (Color){120, 197, 176, 150}
            };

        case THEME_BLUE:
            return (BoardTheme){
                .light_square = (Color){222, 227, 230, 255},
                .dark_square = (Color){140, 162, 173, 255},
                .selection = (Color){120, 197, 176, 150}
            };

        case THEME_PURPLE:
            return (BoardTheme){
                .light_square = (Color){232, 223, 245, 255},
                .dark_square = (Color){150, 123, 182, 255},
                .selection = (Color){120, 197, 176, 150}
            };

        case THEME_BROWN:
            return (BoardTheme){
                .light_square = (Color){240, 217, 181, 255},
                .dark_square = (Color){148, 111, 81, 255},
                .selection = (Color){120, 197, 176, 150}
            };

        case THEME_ICE:
            return (BoardTheme){
                .light_square = (Color){232, 244, 248, 255},
                .dark_square = (Color){121, 181, 201, 255},
                .selection = (Color){120, 197, 176, 150}
            };

        case THEME_ROSE:
            return (BoardTheme){
                .light_square = (Color){245, 225, 232, 255},
                .dark_square = (Color){196, 127, 155, 255},
                .selection = (Color){120, 197, 176, 150}
            };

        default:
            return GetTheme(THEME_CHESSY);

    }
}
