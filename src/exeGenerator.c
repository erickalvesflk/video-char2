#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "exeGenerator.h"

const char *defaultNote = 
"#include <stdio.h>\n"
"#include <stdint.h>\n"
"void printFrame(char c, uint8_t r, uint8_t g,uint8_t b, uint8_t colors)\n"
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

void genImgCode(const ImgChar *img,char *nameFile)
{

    FILE *fp = fopen(nameFile, "w");
    if(fp == NULL) return;

    fwrite(defaultNote, 1, strlen(defaultNote), fp);

    for(int y=0; y < img->heigth; ++y)
    {
        for(int x=0; x < img->width; ++x)
        {
            CharCell cell = img->data[x + img->width * y];
            fprintf(fp,"    printFrame('%c',%u,%u,%u,ec);\n",
                cell.c,
                cell.color[0],
                cell.color[1],
                cell.color[2]
            );
        }
        fprintf(fp,"\n    printf(\"\\n\");\n");
    }
    fprintf(fp,"\n    return 0;\n}");

    fclose(fp);
};
char *genVideoCode();

void genVideoExe(const VideoChar *video);
void genImageExe(const ImgChar *img,char *name)
{
    char nameFile[100] = "./test/";
    strcat(nameFile,name);
    strcat(nameFile,".c");
    
    genImgCode( img, nameFile);
    
    char command[500] = "gcc ";
    strcat(command,nameFile);
    strcat(command," -o ./test/");
    strcat(command,name);

    system(command);
}
