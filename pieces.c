#include "piece_set.h"
#include "board.h"

// folder names, same order as the enum
static const char *set_names[] = {
    "cburnett", "merida", "staunty", "cardinal", "tatiana", "california", 
    "alpha", "anarcandy", "caliente", "celtic", "chess7",
    "chessnut", "companion", "cooke", "dubrovny", "fantasy",
    "firi", "fresca", "gioco", "governor", "horsey",
    "kiwen-suwi", "kosal", "leipzig", "maestro", "minimal-warmth",
    "mpchess", "papercut", "pirouetti","reillycraig", "rhosgfx", "riohacha",
    "shahi-ivory-brown", "spatial"
};

static Texture2D LoadPiece(const char *set, const char *name)
{
    Texture2D texture = LoadTexture(TextFormat("assets/pieces/%s/%s.png", set, name));
    if (IsTextureValid(texture))
    {
        GenTextureMipmaps(&texture);
        SetTextureFilter(texture, TEXTURE_FILTER_TRILINEAR);
    }
    return texture;
}

PieceTextures LoadPieceSet(PieceSetType type)
{
    const char *set = set_names[type];

    return (PieceTextures){
        .white_pawn   = LoadPiece(set, "wp"),
        .white_rook   = LoadPiece(set, "wr"),
        .white_knight = LoadPiece(set, "wn"),
        .white_bishop = LoadPiece(set, "wb"),
        .white_queen  = LoadPiece(set, "wq"),
        .white_king   = LoadPiece(set, "wk"),

        .black_pawn   = LoadPiece(set, "bp"),
        .black_rook   = LoadPiece(set, "br"),
        .black_knight = LoadPiece(set, "bn"),
        .black_bishop = LoadPiece(set, "bb"),
        .black_queen  = LoadPiece(set, "bq"),
        .black_king   = LoadPiece(set, "bk"),
    };
}
