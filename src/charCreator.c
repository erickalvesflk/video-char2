#include <handlers/imgHandler.h>
#include <handlers/videoHandler.h>
#include <stdlib.h>
#include <time.h>

void sleep_ms(long milliseconds) {
    struct timespec ts;
    ts.tv_sec = milliseconds / 1000;
    ts.tv_nsec = (milliseconds % 1000) * 1000000L;
    nanosleep(&ts, NULL);
}
void clearScreen(void) {
    system("clear");
}

void createImgChar(char *imgPath, size_t size, char *fontChars, int colorEnabled)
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

void videoCreate(char *videoPath, size_t size, char *fontChars, int colorEnabled, size_t loops)
{
    framesList *videoFrames =  videoScooper(videoPath);
    if(videoFrames == NULL)
    {
        printf("failed to read video data\n");
        exit(1);
        return;       
    }
    
    printf("Frames: %d\n", videoFrames->quant);

    framesList *videoFramesReduced =  malloc(sizeof(framesList));
    videoFramesReduced->FPS = videoFrames->FPS;
    videoFramesReduced->quant = videoFrames->quant;
    videoFramesReduced->frames = malloc(videoFrames->quant * sizeof(AVFrame *));

    for(int i=0; i < videoFrames->quant - 1; i++)
    {
        if(videoFrames->frames[i] == NULL) {
            printf("- original frame is NULL!\n");
            videoFramesReduced->frames[i] = NULL;
            continue;
        }

        videoFramesReduced->frames[i] = frameReduce(videoFrames->frames[i], size);
    }

    int msPerFrame = 1000/videoFramesReduced->FPS;
    while(loops > 0)
    {
        for(int i=0; i < videoFrames->quant - 1; i++)
        {
            if(videoFramesReduced->frames[i] == NULL) continue;
            printFrame(videoFramesReduced->frames[i],fontChars,colorEnabled);
            sleep_ms(msPerFrame);
            clearScreen();
        }
    --loops;
    }

    // Free memory
    for(int i=0; i < videoFrames->quant - 1; i++)
    {
        av_frame_free(&(videoFramesReduced->frames[i]));
        av_frame_free(&(videoFrames->frames[i]));
    }
    
    free(videoFrames);
    free(videoFramesReduced);
}