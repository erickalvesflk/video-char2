#include <libavutil/frame.h>

/**
 *   Separete the Frame from an image file.
 *   @param imgPath the file path
 *   @param dstFrame the destination pointer, which will recive the AVFrame 
 *
 *   @retval 0 sucess operation
 *   @retval n<0 failed iperation
*/
int imgScooper(char *imgPath, AVFrame *dstFrame);

/**
 *   Reduce a frame to @ref newSize width, proportionaly.
 *   @param originalFrame the file path
 *   @param newSize new width
 *      @note The new heigth is proportionaly to the new width!
 *
 *   @retval A new AVFrame, wichth width is @ref newSize
*/
AVFrame *frameReduce(AVFrame *originalFrame, size_t newSize);

/**
 *   Show a frame using chars in ther terminal.
 *   @param frame Frame which will be showed
 *   @param chars Chars it will be used to draw the frame
 *   @param colorEnabled If the chars will be colored
 *
*/
void *printFrame(AVFrame *frame, char *chars, int colorEnabled);