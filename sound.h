#ifndef SOUND_H
#define SOUND_H
#include "raylib.h"
typedef enum{
    SOUND_MOVE,
    SOUND_CAPTURE,
    SOUND_CHECK,
    SOUND_CHECKMATE,
    SOUND_PROMOTION
    // SOUND_ILLMOVE,
    // SOUND_CASTLING
}SoundType;


typedef struct{
    Sound move;
    Sound capture;
    Sound check;
    Sound checkmate;
    Sound promotion;
    // Sound illmove;
    // Sound castling;
}ChessSound;

void LoadChessSound(ChessSound *sound);
void UnloadChessSound(ChessSound *sound);
void PlayChessSound(ChessSound *sound , SoundType type);
#endif

