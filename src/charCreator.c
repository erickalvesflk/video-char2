#include <handlers/imgHandler.h>
#include <handlers/videoHandler.h>
#include <stdlib.h>
#include <time.h>

#include "exeGenerator.h"

void sleep_ms(long milliseconds) {
    struct timespec ts;
    ts.tv_sec = milliseconds / 1000;
    ts.tv_nsec = (milliseconds % 1000) * 1000000L;
    nanosleep(&ts, NULL);
}

void clearScreen(void) {
    #if defined(_WIN32) || defined(_WIN64)
        system("cls");
    #else
        system("clear");
#endif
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

    ImgChar imgChar;
    imgChar.heigth = reducedFrame->height;
    imgChar.width = reducedFrame->width;
    imgChar.data = malloc(imgChar.heigth*imgChar.width * sizeof(CharCell));

    if (imgChar.data == NULL) {
        return;
    }

    const int charSize = strlen(fontChars);
    for (size_t y = 0; y < imgChar.heigth; y++)
    {
        for (size_t x = 0; x < imgChar.width; x++)
        {
            uint8_t *pixel = reducedFrame->data[0]
               + y * reducedFrame->linesize[0]
               + x * 3;

            uint8_t r = pixel[0];
            uint8_t g = pixel[1];
            uint8_t b = pixel[2];

            double lum = (.2126 * r + .7152 * g + .0722 * b)/255;

            int relIndex = (int) charSize * lum;
            if(relIndex < charSize - 1 && charSize * lum - relIndex > .5) relIndex++;

            int imgCharDataRel = x + (imgChar.width * y);
            imgChar.data[imgCharDataRel].c = fontChars[relIndex];
            imgChar.data[imgCharDataRel].color[0] = r;
            imgChar.data[imgCharDataRel].color[1] = g;
            imgChar.data[imgCharDataRel].color[2] = b;
        }
    }

    genImageExe(&(imgChar), "fileTest");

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

    free(videoFrames->frames);
    free(videoFramesReduced->frames);

    free(videoFrames);
    free(videoFramesReduced);
}