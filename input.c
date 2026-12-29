#include "input.h"

bool mouse_to_board(int mouse_x , int mouse_y , int board_x , int board_y , int square_size , int *row , int *column)
{
    if(square_size <= 0 ) return false;
    if(mouse_x < board_x || 
            mouse_y < board_y || 
            mouse_x >= board_x + square_size * 8 ||
            mouse_y >= board_y + square_size * 8)
    {
        return false;
    }

    
    *column = (mouse_x - board_x) / square_size;
    *row = (mouse_y - board_y) / square_size;

    return true;

}

