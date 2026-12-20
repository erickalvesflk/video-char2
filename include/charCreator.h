/**
 * Create the img in the terminal, using chars
 *   @param imgPath the file path
 *   @param fontChars Chars it will be used to draw the frame
 *   @param size Image width in terminal
 *   @param colorEnabled If the chars will be colored
 */
void createImgChar(char *imgPath, size_t size, char *fontChars, int colorEnabled);

void videoCreate(char *videoPath, size_t size, char *fontChars, int colorEnabled, size_t loops);