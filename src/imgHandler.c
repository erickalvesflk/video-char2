#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libavutil/frame.h>
#include <string.h>

void imgScooper(char *imgPath)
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
        printf("File format is not an image. It is a video!\n");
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
    int sucessRecive =avcodec_receive_frame(codecctx, frame);
    if(sucessRecive < 0)
    {
        perror("Failed to recive img data from the decoder!");
        exit(1);
    }

    printf("Test: %dx%d\n",frame->width, frame->height);

    av_frame_free(&frame);
    av_packet_free(&packet);
    avcodec_free_context(&codecctx);
    avformat_close_input(&format_ctx);
}