#include "timer.h"
#include <stdio.h> 

void Timer_Init(ChessTimer *t, float seconds)
{
    t->white_time = seconds;
    t->black_time = seconds;
    t->running = true;
}

void Timer_Update(ChessTimer *t, PieceColor current_turn, float dt)
{
    if (!t->running) // if clock is stopped do nothing and leave 
        return;

    float *current = (current_turn == PIECE_WHITE) ? &t->white_time : &t->black_time;
    *current -= dt;
    if (*current <= 0.0f){
        *current = 0.0f;
        t->running = false;
    }
}

// void Timer_Switch(ChessTimer *t)
// {
//     t->white_turn = !t->white_turn;
// }

void Timer_Format(float seconds, char *out, int size)
{
    int total = (int)seconds;
    snprintf(out, size, "%02d:%02d", total / 60, total % 60);
} 
