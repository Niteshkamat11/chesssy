#ifndef PIECE_H
#define PIECE_H

typedef enum {
  PIECE_NONE,
  PIECE_PAWN,
  PIECE_KNIGHT,
  PIECE_KING,
  PIECE_QUEEN,
  PIECE_BISHOP,
  PIECE_ROOK
}PieceType;

typedef enum{
    COLOR_NONE,
    PIECE_WHITE,
    PIECE_BLACK
}PieceColor;

typedef struct{
    PieceType type;
    PieceColor color;
}Piece;
#endif
