#include <stdint.h>
/**
 * Create the img in the terminal, using chars
 *   @param imgPath the file path
 *   @param fontChars Chars it will be used to draw the frame
 *   @param size Image width in terminal
 */
void createImgChar(char* projectName, char *imgPath, size_t size, char *fontChars);

/**
 * Create the video in the terminal, using chars
 *   @param videoPath the file path
 *   @param fontChars Chars it will be used to draw the frame
 *   @param size Image width in terminal
 *   @param loops video loops count
 */
void videoCreate(char* projectName, char *videoPath, size_t size, char *fontChars, uint8_t loops);