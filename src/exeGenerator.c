#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "exeGenerator.h"

const char *imgDefaultCode = 
"#include <stdio.h>\n"
"void printFrame(char c, unsigned short int r, unsigned short int g, unsigned short int b, unsigned short int colors)\n"
"{\n"
"    if(colors)"
    "{\n"
"        printf(\"\\x1b[38;2;%u;%u;%um%c\\x1b[0m \", r, g, b, c);\n"
"    }\n"
"    else\n"
"    {\n"
"        printf(\"%c \", c);\n"
"    }\n"
"}\n\n"
"int main(int argc, char *argv[])\n"
"{\n"
"    int ec = 1;\n"
"    if(argc > 1 && argv[1][0] == '0') ec = 0;\n"
;


const char *videoDefaultCode =
"#include <stdlib.h>\n"
"#include <stdio.h>\n"
"#include <time.h>\n"
"void sleep_ms(long milliseconds) {\n"
"    struct timespec ts;\n"
"    ts.tv_sec = milliseconds / 1000;\n"
"    ts.tv_nsec = (milliseconds % 1000) * 1000000L;\n"
"    nanosleep(&ts, NULL);\n"
"}\n"
"void clearScreen(void) {\n"
"    #if defined(_WIN32) || defined(_WIN64)\n"
"        system(\"cls\");\n"
"    #else\n"
"        system(\"clear\");\n"
"#endif\n"
"}\n"
"void printFrame(char c, unsigned short int r, unsigned short int g, unsigned short int b, unsigned short int colors)\n"
"{\n"
"    if(colors)"
    "{\n"
"        printf(\"\\x1b[38;2;%u;%u;%um%c\\x1b[0m \", r, g, b, c);\n"
"    }\n"
"    else\n"
"    {\n"
"        printf(\"%c \", c);\n"
"    }\n"
"}\n\n"
"int main(int argc, char *argv[])\n"
"{\n"
"    int ec = 1;\n"
"    if(argc > 1 && argv[1][0] == '0') ec = 0;\n"
;

void codeFrame(FILE *fp, CharCell * cc, size_t width, size_t heigth)
{
    for(int y=0; y < heigth; ++y)
    {
        for(int x=0; x < width; ++x)
        {
            CharCell cell = cc[x + width * y];
            fprintf(fp,"    printFrame('%c',%u,%u,%u,ec);\n",
                cell.c,
                cell.color[0],
                cell.color[1],
                cell.color[2]
            );
        }
        fprintf(fp,"\n    printf(\"\\n\");\n");
    }
}

void genImgCode(const ImgChar *img,char *nameFile)
{

    FILE *fp = fopen(nameFile, "w");
    if(fp == NULL) return;

    fwrite(imgDefaultCode, 1, strlen(imgDefaultCode), fp);
    codeFrame(fp, img->data, img->width, img->width);
    fprintf(fp,"\n    return 0;\n}");

    fclose(fp);
};

void genVideoCode(const VideoChar *video,char *nameFile)
{
    FILE *fp = fopen(nameFile, "w");
    if(fp == NULL) return;

    fwrite(videoDefaultCode, 1, strlen(videoDefaultCode), fp);
    fprintf(fp, "    for(int l=0;l<%u;++l)\n{\n", video->loops);

    int msPerFrame = 1000/video->FPS;

    for(int f=0; f<video->frames_count; ++f)
    {
        if(video->data[f] == NULL) continue; // Frame perdido

        codeFrame(fp, video->data[f], video->width, video->width);
        fprintf(fp, "    sleep_ms(%d); clearScreen();\n", msPerFrame);
    }
    
    fprintf(fp,"\n    }\n    return 0;\n}");
    fclose(fp);
}

char *createProject(char *nameProject, char *ds)
{
    char mk[500] = "mkdir ";
    strcat(mk, nameProject);
    system(mk);

    char nameFile[100] = "./";
    strcat(nameFile, nameProject);
    strcat(nameFile,"/");
    strcat(nameFile, nameProject);
    strcat(nameFile,".c");

    return strcpy(ds, nameFile);
}
void compileCode(char *name, char *filePath)
{
    char command[100] = "gcc ";
    strcat(command,filePath);
    strcat(command," -o ./");
    strcat(command,name);
    strcat(command,"/");
    strcat(command,name);
    system(command);
}

void genVideoExe(const VideoChar *video, char *name)
{
    char *nameFile = malloc(100 * sizeof(char));
    if(nameFile == NULL) return;
    
    createProject(name, nameFile);
    genVideoCode(video, nameFile);
    compileCode(name, nameFile);
    
    free(nameFile);
}
void genImageExe(const ImgChar *img, char *name)
{
    char *nameFile = malloc(100 * sizeof(char));
    if(nameFile == NULL) return;

    createProject(name, nameFile);
    genImgCode(img, nameFile);
    compileCode(name, nameFile);

    free(nameFile);
}
