#include "sound.h"
#include "raylib.h"

void LoadChessSound(ChessSound *sound){
    InitAudioDevice();
    sound->move = LoadSound("assets/sounds/move.wav");
    sound->capture = LoadSound("assets/sounds/capture.wav");
    sound->check = LoadSound("assets/sounds/check.wav");
    sound->checkmate = LoadSound("assets/sounds/checkmate.wav");
    sound->promotion = LoadSound("assets/sounds/promotion.wav");
    sound->castling = LoadSound("assets/sounds/castling.wav");
    sound->illmove = LoadSound("assets/sounds/ill-move.wav");

}
 void UnloadChessSound(ChessSound *sound){
    UnloadSound(sound->move);
    UnloadSound(sound->capture);
    UnloadSound(sound->check);
    UnloadSound(sound->checkmate);
    UnloadSound(sound->promotion);
    UnloadSound(sound->castling);

    CloseAudioDevice();
}

void PlayChessSound(ChessSound *sound , SoundType type){
    switch(type){
        case SOUND_MOVE :
            PlaySound(sound->move);
            break;
        case SOUND_CAPTURE : 
                PlaySound(sound->capture);
                break;
        case SOUND_CHECK:
                PlaySound(sound->check);
                break;
        case SOUND_CHECKMATE:
                PlaySound(sound->checkmate);
                break;
        case SOUND_PROMOTION:
                PlaySound(sound->promotion);
                break;
        case SOUND_CASTLING:
                PlaySound(sound->castling);
                break;
        case SOUND_ILLMOVE:
                PlaySound(sound->illmove);
    }
}

