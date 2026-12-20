#include <handlers/imgHandler.h>
#include <handlers/videoHandler.h>


void createImgChar(char *imgPath, char *fontChars, size_t size, int colorEnabled)
{
    AVFrame *imgFrame = av_frame_alloc();
    int suceffulScooper = imgScooper(imgPath, imgFrame);
    if(suceffulScooper || imgFrame == NULL)
    {
        perror("failde to read img data");
        exit(1);
        return;
    }
    
    AVFrame *reducedFrame = frameReduce(imgFrame, size);
    if(reducedFrame == NULL)
    {
        perror("failed to reduce the image");
        exit(1);
        return;
    }

    printFrame(reducedFrame, fontChars, colorEnabled);

    av_frame_free(&imgFrame);
    av_frame_free(&reducedFrame);
}