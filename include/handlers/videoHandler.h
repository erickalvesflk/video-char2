typedef struct {
    AVFrame **frames;
    size_t quant;
    size_t FPS;
}   framesList;

framesList *videoScooper(char *videoPath);