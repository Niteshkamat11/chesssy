#ifndef THEME_H
#define THEME_H

#include "raylib.h"

typedef struct{
    Color light_square;
    Color dark_square;
    Color selection;
}BoardTheme;
typedef enum {
    THEME_CHESSY,
    THEME_CLASSIC,
    THEME_GREEN,
    THEME_BLUE,
    THEME_PURPLE,
    THEME_BROWN,
    THEME_ICE,
    THEME_ROSE
} ThemeType;
BoardTheme GetTheme(ThemeType type);
BoardTheme GetClassicTheme(void);
#endif
