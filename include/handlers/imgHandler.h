#include <libavutil/frame.h>

/* Return pixels of the reduced image (128xY) */
int imgScooper(char *imgPath, AVFrame *dstFrame);
AVFrame *frameReduce(AVFrame *originalFrame, size_t newSize);
void *printFrame(AVFrame *frame, char *chars, int colorEnabled);