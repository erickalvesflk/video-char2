#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "charCreator.h"

struct command
{
    const char *name;
    const char *desc;
};
struct attribute
{
    const char *name;
    const char *desc;
    const char *error;
};

/*DONT CHANGE THE SEQUENCE OF THE ELEMENTS*/
const struct command commands[] = {
    {
        "--version",
        "Check the videochar version"
    },
    {
        "--help",
        "See the valid commands and their function"
    },
    {
        "img",
        "Image generation mode"
    },
    {
        "video",
        "Video generation mode"
    },
};

/*DONT CHANGE THE SEQUENCE OF THE ELEMENTS*/
const struct attribute attributes[] = {
    {
        "-l",
        "Loops count",
        "It need be a short intenger!"
    },
    {
        "-r",
        "Chars resolution",
        "It need be a short intenger!"
    },
    {
        "-c",
        "Chars which will be used",
        "It need be a chars sequence!"
    },
};

const size_t commandsSize = sizeof(commands)/sizeof(commands[0]);
const size_t attributesSize = sizeof(attributes)/sizeof(attributes[0]);

int verifyCommand(size_t argc, char *argv[])
{
    if(argc<=1) return 1;
    
    // Commands identifier validation 
    short int accVerify = 1;
    
    for(int i=0; i<commandsSize; i++)
    {
        if(!strcmp(argv[1], commands[i].name))
        {
            if(i <= 1) return 0; // --version or --help
            
            accVerify = 0;
            break;
        }
    }
    
    if(accVerify || argc <= 3) return 1;

    return 0;
}

int getIdentifierEnum(char ident[])
{
    for(int i=0; i<commandsSize; i++)
    {
        if(!strcmp(commands[i].name, ident)){return i;}
    }
    return -1;
}
int getAtttributeEnum(char at[])
{
    for(int i=0; i<attributesSize; i++)
    {
        if(!strcmp(attributes[i].name, at)){return i;}
    }
    return -1;
}

int main(int argc, char *argv[])
{
    int verfication = verifyCommand(argc, argv);

    if(verfication == 1)
    {
        perror("Command invalid! Try use --help to see valids commands"); 
        exit(1);
    }

    uint8_t loops = 1;
    size_t resolution = 64;
    char family[100] = "..++$$@";
    
    for(int i = 1; i < argc; ++i)
    {
        if(argv[i][0] == '-')
        {
            if(i + 1 >= argc) return 1;

            switch(getAtttributeEnum(argv[i]))
            {
                case 0:
                    loops = (uint8_t)strtol(argv[i+1], NULL, 10);
                    break;

                case 1:
                    resolution = (size_t)strtol(argv[i+1], NULL, 10);
                    break;

                case 2:
                    if(strlen(argv[i+1]) >= sizeof(family))
                        return 1;

                    strcpy(family, argv[i+1]);
                    break;

                default:
                    printf("Invalid attribute!\n");
                    return 1;
            }
            ++i;
        }
    }

    switch (getIdentifierEnum(argv[1]))
    {
    case 0: // version
        puts("videochar 0.0.1 (development)");
        break;

    case 1: // help
        puts("VIDEOCHAR HELP GUIDE ");
        for(int i=0; i<commandsSize; i++)
        {
            printf("%-10s : %s\n",commands[i].name, commands[i].desc);
        }
        break;
    
    case 2: // img
        createImgChar(
            argv[3],
            argv[2], 
            resolution, 
            family
        );
        
        break;

    case 3: // video
        videoCreate(
            argv[3],
            argv[2], 
            resolution, 
            family, 
            loops
        );

        break;

    default:
        perror("invalid command! Try use --help to see valids commands");
        break;
    }

    return 0;
}