#ifndef PIECE_SETS_H
#define PIECE_SETS_H

#include "board.h"  
#include "piece.h" 

typedef enum {
    PIECES_CBURNETT,
    PIECES_MERIDA,
    PIECES_STAUNTY,
    PIECES_CARDINAL,
    PIECES_TATIANA,
    PIECES_CALIFORNIA,
    PIECES_COUNT   // for count
} PieceSetType;

PieceTextures LoadPieceSet(PieceSetType type);

#endif
