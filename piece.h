#ifndef PEICES_H
#define PEICES_H

typedef enum {
    NONE,
    PAWN,
    KNIGHT,
    KING,
    QUEEN,
    BISHOP,
    ROOK
}peice_type;

typedef enum{
    NO_ONE, //for empty
    white_peice,
    black_peice
}whos_peice;

typedef struct{
    peice_type type;
    whos_peice who;
}piece;
#endif
