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
    THEME_PURPLE,
    THEME_ROSE,
    THEME_MIDNIGHT,
    THEME_CORAL,
    THEME_MINT,
    THEME_DUSK,
    THEME_MARINE,
    THEME_WHEAT,
    THEME_EMERALD,
    THEME_TEAL,
    THEME_SANDCASTLE,
    THEME_WALNUT,
    THEME_CHARCOAL,
    THEME_COUNT //for total theme count

} ThemeType;
BoardTheme GetTheme(ThemeType type);
#endif
