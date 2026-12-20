#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libswscale/swscale.h>
#include <string.h>

#include "handlers/videoHandler.h"

framesList *videoScooper(char *videoPath)
{
    // Validating and open file
    AVFormatContext *format_ctx = NULL;
    int ret = avformat_open_input(
        &format_ctx,
        videoPath,
        NULL,
        NULL
    );

    if (ret < 0){
        perror("Failed to open the video");
        return NULL;  
    }

    int streamVideoIndex = -1;
    for(int i = 0; i < format_ctx->nb_streams; ++i)
    {
        AVStream *stream = format_ctx->streams[i];
        if(stream->codecpar->codec_type == AVMEDIA_TYPE_VIDEO)
        {
            streamVideoIndex = i;
            break;
        }
    }
    
    if(streamVideoIndex == -1)
    {
        perror("Video midia don't found in the file!");
        return NULL;
    }

    // Initing decoder
    AVCodecParameters *codecpar = format_ctx->streams[streamVideoIndex]->codecpar;

    const AVCodec *codec = avcodec_find_decoder(codecpar->codec_id);
    AVCodecContext *codecctx = avcodec_alloc_context3(codec);

    int sAPC = avcodec_parameters_to_context(codecctx, codecpar);
    if (sAPC < 0)
    {
        fprintf(stderr, "Failed to copy codec parameters!\n");
        return NULL;
    }

    avcodec_open2(codecctx, codec, NULL);

    // Creating frame list struct
    int64_t nbFrames = format_ctx->streams[streamVideoIndex]->nb_frames;
    if (nbFrames <= 0)
    {
        fprintf(stderr, "Frame count unavailable\n");
        return NULL;
    }

    framesList *videoFrames = calloc(1, sizeof(framesList));
    videoFrames->quant = nbFrames;
    videoFrames->frames = malloc(nbFrames * sizeof(AVFrame *));
    videoFrames->FPS = (int)av_q2d(
        format_ctx->streams[streamVideoIndex]->avg_frame_rate
    );

    size_t actualFrame = 0;

    AVPacket *packet = av_packet_alloc();
    AVFrame *frame = av_frame_alloc();

    while (av_read_frame(format_ctx, packet) >= 0)
    {
        if(packet->stream_index != streamVideoIndex)
        {
            av_packet_unref(packet);
            continue;
        }

        int ret = avcodec_send_packet(codecctx, packet);
        if(ret < 0)
        {
            perror("Failed to send video data to the decoder!");
            break;
        }

        while (1==1)
        {
            ret = avcodec_receive_frame(codecctx, frame);

            if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF)
                break;

            if(ret < 0)
            {
                perror("Failed to recive img data from the decoder!");
                break;
            }

            videoFrames->frames[actualFrame] = av_frame_alloc();
            av_frame_ref(videoFrames->frames[actualFrame], frame);

            av_frame_unref(frame);
            ++actualFrame;
        }
        
    }

    // Free memory from heap 
    av_frame_free(&frame);
    av_packet_free(&packet);
    avcodec_free_context(&codecctx);
    avformat_close_input(&format_ctx);

    return videoFrames;
}