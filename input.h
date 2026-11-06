#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>

bool mouse_to_board(
        int mouse_x,
        int mouse_y,
        int board_x,
        int board_y, 
        int square_size,
        int *row,
        int *column
);

#endif
