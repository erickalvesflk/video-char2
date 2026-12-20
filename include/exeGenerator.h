#include <stdint.h>
typedef struct{
    char c;
    uint8_t color[3];
} CharCell;

typedef struct
{
    CharCell **data;
    size_t width;
    size_t heigth;
    size_t FPS;
    size_t loops;
} VideoChar;

typedef struct
{
    CharCell *data;
    size_t width;
    size_t heigth;
} ImgChar;

void genImageExe(const ImgChar *img,char *name);