#ifndef TIMER_H
#define TIMER_H 

#include <stdbool.h>
#include "piece.h"

typedef struct {
    float white_time;
    float black_time;
    bool running;
} ChessTimer;

void Timer_Init(ChessTimer *t, float seconds);
void Timer_Update(ChessTimer *t, PieceColor current_turn, float dt);
// void Timer_Switch(ChessTimer *t);
void Timer_Format(float seconds, char *out, int size);

#endif
