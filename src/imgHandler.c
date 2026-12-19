#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libavutil/frame.h>
#include <libswscale/swscale.h>
#include <string.h>

#define targetWidth 64

AVFrame *frameReduce(AVFrame *originalFrame, size_t newSize)
{
    enum AVPixelFormat pixelFormat = originalFrame->format;
    // Translate deprecated formats
    switch (pixelFormat)
    {
    case AV_PIX_FMT_YUVJ444P:
        pixelFormat = AV_PIX_FMT_YUV444P;
        break;

    case AV_PIX_FMT_YUVJ422P:
        pixelFormat = AV_PIX_FMT_YUV422P;
        break;

    case AV_PIX_FMT_YUVJ420P:
        pixelFormat = AV_PIX_FMT_YUV420P;
        break;

    case AV_PIX_FMT_YUVJ440P:
        pixelFormat = AV_PIX_FMT_YUV440P;
        break;

    case AV_PIX_FMT_YUVJ411P:
        pixelFormat = AV_PIX_FMT_YUV411P;
        break;

    default:
        break;
    }

    int relativeHeight = av_rescale(newSize, originalFrame->height, originalFrame->width);

    struct SwsContext *swsContext = sws_getContext(
        originalFrame->width, originalFrame->height, pixelFormat,
        newSize, relativeHeight, AV_PIX_FMT_RGB24,
        SWS_BILINEAR,  
        NULL, NULL, NULL
    );

    if (!swsContext) {
        fprintf(stderr, "Error creating SwsContext\n");
        exit(1);
    }

    AVFrame *reducedFrame = av_frame_alloc();
    int rSws = sws_scale_frame(swsContext, reducedFrame, originalFrame);
    
    return rSws < 0 ? NULL : reducedFrame;
}

void *printFrame(AVFrame *frame, char *chars, int colorEnabled)
{
    const int charSize = strlen(chars);

    for (size_t y = 0; y < frame->height; y++)
    {
        printf("\n");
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

            if(colorEnabled)
            {
                printf("\x1b[38;2;%d;%d;%dm%c\x1b[0m ", r, g, b, chars[relIndex]);
            }
            else
            {
                printf("%c ", r, g, b, chars[relIndex]);
            }

        }
    }
    printf("\n");
}

void imgHandler(char *imgPath)
{
    // Try reading the file
    AVFormatContext *format_ctx = NULL;
    int ret = avformat_open_input(
        &format_ctx,
        imgPath,
        NULL,
        NULL
    );

    if (ret < 0){
        perror("Failed to open the image");
        exit(1);  
    }

    const char *fileFormat = format_ctx->iformat->name;
    if (format_ctx->nb_streams > 1 || !(strcmp(fileFormat, "image2") == 0 || strcmp(fileFormat, "jpeg_pipe") == 0 || strcmp(fileFormat, "png_pipe") == 0))
    {
        printf("File format is not an image. It is a video/gif!\n");
        exit(1);
    }

    // Initing decoder

    AVCodecParameters *codecpar = format_ctx->streams[0]->codecpar;
    const AVCodec *codec = avcodec_find_decoder(codecpar->codec_id);

    AVCodecContext *codecctx = avcodec_alloc_context3(codec);
    avcodec_open2(codecctx, codec, NULL);

    // Reading frames (for img, only one)
    AVPacket *packet = av_packet_alloc();
    AVFrame *frame = av_frame_alloc();
    
    av_read_frame(format_ctx, packet);

    int sucessSend = avcodec_send_packet(codecctx, packet);
    if(sucessSend < 0)
    {
        perror("Failed to send img data to the decoder!");
        exit(1);
    }

    int sucessRecive = avcodec_receive_frame(codecctx, frame);
    if(sucessRecive < 0)
    {
        perror("Failed to recive img data from the decoder!");
        exit(1);
    }

    AVFrame *reducedFrame = frameReduce(frame, targetWidth);
    if(reducedFrame == NULL)
    {
        perror("Failed to scale image!");        
        exit(1);
    }
    
    printFrame(reducedFrame, "..++$$@", 0);
    av_frame_free(&reducedFrame);
    av_frame_free(&frame);
    av_packet_free(&packet);
    avcodec_free_context(&codecctx);
    avformat_close_input(&format_ctx);
}

