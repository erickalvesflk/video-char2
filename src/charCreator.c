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

void constructCharCells(CharCell *cc, AVFrame *frame, char *fontChars)
{
    const int charSize = strlen(fontChars);
    for (size_t y = 0; y < frame->height; y++)
    {
        for (size_t x = 0; x < frame->width; x++)
        {
            uint8_t *pixel = frame->data[0]
               + y * frame->linesize[0]
               + x * 3;

            uint8_t r = pixel[0];
            uint8_t g = pixel[1];
            uint8_t b = pixel[2];

            double lum = (.2126 * r + .7152 * g + .0722 * b)/255;

            int relIndex = (int) charSize * lum;
            if(relIndex < charSize - 1 && charSize * lum - relIndex > .5) relIndex++;

            int imgCharDataRel = x + (frame->width * y);
            cc[imgCharDataRel].c = fontChars[relIndex];
            cc[imgCharDataRel].color[0] = r;
            cc[imgCharDataRel].color[1] = g;
            cc[imgCharDataRel].color[2] = b;
        }
    }
}

void createImgChar(char* projectName, char *imgPath, size_t size, char *fontChars)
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

    ImgChar *imgChar;
    imgChar->heigth = reducedFrame->height;
    imgChar->width = reducedFrame->width;
    imgChar->data = malloc(imgChar->heigth*imgChar->width * sizeof(CharCell));

    if (imgChar->data == NULL) return;

    constructCharCells(imgChar->data,reducedFrame,fontChars);
    genImageExe( imgChar, projectName);

    av_frame_free(&imgFrame);
    av_frame_free(&reducedFrame);
}

void videoCreate(char* projectName, char *videoPath, size_t size, char *fontChars, uint8_t loops)
{
    framesList *videoFrames =  videoScooper(videoPath);
    if(videoFrames == NULL)
    {
        printf("failed to read video data\n");
        exit(1);
        return;       
    }

    framesList *videoFramesReduced =  malloc(sizeof(framesList));
    if(videoFramesReduced == NULL) return;

    videoFramesReduced->FPS = videoFrames->FPS;
    videoFramesReduced->quant = videoFrames->quant;

    videoFramesReduced->frames = malloc(videoFrames->quant * sizeof(AVFrame *));
    if(videoFramesReduced->frames == NULL) return;

    for(int i=0; i < videoFrames->quant - 1; i++)
    {
        if(videoFrames->frames[i] == NULL) {
            videoFramesReduced->frames[i] = NULL;
            continue;
        }

        videoFramesReduced->frames[i] = frameReduce(videoFrames->frames[i], size);
    }

    VideoChar *videoChar = malloc(sizeof(VideoChar));
    if(videoChar == NULL) return;
    
    videoChar->frames_count = videoFramesReduced->quant;
    videoChar->width = videoFramesReduced->frames[0]->width;
    videoChar->heigth = videoFramesReduced->frames[0]->height;
    videoChar->FPS = videoFramesReduced->FPS;
    videoChar->loops = loops;

    videoChar->data = malloc(videoChar->frames_count * sizeof(CharCell *));
    if(videoChar->data == NULL) return;

    for(int i=0; i < videoFramesReduced->quant - 1; i++)
    {
        if(videoFramesReduced->frames[i] == NULL) {
            videoChar->data[i] = NULL;
            continue;
        }

        AVFrame *frame = videoFramesReduced->frames[i];
        videoChar->data[i] = malloc(frame->width*frame->height * sizeof(CharCell));

        constructCharCells(videoChar->data[i], frame, fontChars);
    }

    genVideoExe(videoChar, projectName);

    // Free memory
    for(int i=0; i < videoFrames->quant - 1; i++)
    {
        free(videoChar->data[i]);
        av_frame_free(&(videoFramesReduced->frames[i]));
        av_frame_free(&(videoFrames->frames[i]));
    }

    free(videoChar->data);
    free(videoFramesReduced->frames);
    free(videoFrames->frames);

    free(videoChar);
    free(videoFramesReduced);
    free(videoFrames);
}