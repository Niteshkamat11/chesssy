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
                //.selection = (Color){120, 197, 176, 150}
                .selection = (Color){246, 214, 110, 150}
            };
        
        case THEME_CLASSIC:
            return (BoardTheme){
                .light_square = (Color){240 , 217 , 181 , 255},
                .dark_square =  (Color){ 181 , 136 , 99 , 255},
                .selection = (Color){246, 246, 105, 150}
            };

        case THEME_GREEN:
            return (BoardTheme){
                .light_square = (Color){238, 238, 210, 255},
                .dark_square = (Color){118, 150, 86, 255},
                .selection = (Color){246, 246, 105, 150}
            };


        case THEME_PURPLE:
            return (BoardTheme){
                .light_square = (Color){232, 223, 245, 255},
                .dark_square = (Color){150, 123, 182, 255},
                .selection = (Color){246, 214, 110, 150}
            };


        case THEME_ROSE:
            return (BoardTheme){
                .light_square = (Color){245, 225, 232, 255},
                .dark_square = (Color){196, 127, 155, 255},
                .selection = (Color){90, 160, 200, 150}
            };
        case THEME_MIDNIGHT:
            return (BoardTheme){
                .light_square = (Color){200, 208, 222, 255},
                .dark_square  = (Color){72, 86, 122, 255},
                .selection    = (Color){246, 214, 110, 150}
            };
 
        case THEME_CORAL:
            return (BoardTheme){
                .light_square = (Color){253, 236, 214, 255},
                .dark_square  = (Color){222, 141, 107, 255},
                .selection    = (Color){90, 160, 200, 150}
            };
 
        case THEME_MINT:
            return (BoardTheme){
                .light_square = (Color){225, 240, 230, 255},
                .dark_square  = (Color){95, 150, 130, 255},
                .selection    = (Color){246, 214, 110, 150}
            };
 
        case THEME_DUSK:
            return (BoardTheme){
                .light_square = (Color){204, 183, 174, 255},
                .dark_square  = (Color){112, 102, 119, 255},
                .selection    = (Color){246, 214, 110, 150}
            };
 
 
        case THEME_EMERALD:
            return (BoardTheme){
                .light_square = (Color){173, 189, 143, 255},
                .dark_square  = (Color){111, 143, 114, 255},
                .selection    = (Color){255, 170, 60, 150}
            };
 
 
        case THEME_SANDCASTLE:
            return (BoardTheme){
                .light_square = (Color){238, 214, 172, 255},
                .dark_square  = (Color){184, 139, 74, 255},
                .selection    = (Color){90, 160, 200, 150}
            };
 
        case THEME_WALNUT:
            return (BoardTheme){
                .light_square = (Color){222, 184, 135, 255},
                .dark_square  = (Color){110, 70, 45, 255},
                .selection    = (Color){246, 246, 105, 150}
            };
 
        case THEME_CHARCOAL:
            return (BoardTheme){
                .light_square = (Color){176, 176, 180, 255},
                .dark_square  = (Color){68, 68, 72, 255},
                .selection    = (Color){255, 170, 60, 150}
            };

        case THEME_SAGE:      // calm grey-green
            return (BoardTheme){
                .light_square = (Color){232, 234, 218, 255},
                .dark_square  = (Color){134, 157, 126, 255},
                .selection    = (Color){246, 214, 110, 150}
            };

        case THEME_STONE:     // warm neutral grey
            return (BoardTheme){
                .light_square = (Color){230, 226, 218, 255},
                .dark_square  = (Color){148, 138, 128, 255},
                .selection    = (Color){246, 214, 110, 150}
            };

        case THEME_COCOA:     // softer than your walnut
            return (BoardTheme){
                .light_square = (Color){236, 216, 188, 255},
                .dark_square  = (Color){158, 116, 90, 255},
                .selection    = (Color){246, 224, 110, 150}
            };

        default:
            return GetTheme(THEME_CHESSY);

    }
}
