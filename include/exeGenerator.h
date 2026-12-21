#include <stdint.h>
/**
 * Struct which storage char informations
 */
typedef struct{
    char c;
    uint8_t color[3];
} CharCell;

/**
 * Struct which storage a video char informations
 */
typedef struct
{
    CharCell **data;
    size_t frames_count;
    size_t width;
    size_t heigth;
    size_t FPS;
    uint8_t loops;
} VideoChar;

/**
 * Struct which storage a img char informations
 */
typedef struct
{
    CharCell *data;
    size_t width;
    size_t heigth;
} ImgChar;

/**
 * Gen a executable, which show a image with chars in the terminal
 * @param img videochar struct, which storage chars data
 * @param name name for the news files
 * 
 * @note To create the executable. First, the process create a c code file with the instructions for the compilation
 */
void genImageExe(const ImgChar *img,char *name);

/**
 * Gen a executable, which show a video with chars in the terminal
 * @param video videochar struct, which storage chars data
 * @param name name for the news files
 * 
 * @note To create the executable. First, the process create a c code file with the instructions for the compilation
 */
void genVideoExe(const VideoChar *video, char *name);