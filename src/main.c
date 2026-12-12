#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct command
{
    const char *name;
    const char *desc;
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
const char *attributes[] = {
    "-d",
    "-f"
};

int verifyCommand(size_t argc, char *argv[])
{
    if(argc<=1){return 1;}
    
    // Commands identifier validation 
    size_t commands_size = sizeof(commands)/sizeof(commands[0]);
    short int accVerify = 1;
    
    for(int i=0; i<=commands_size; i++)
    {
        if(!strcmp(argv[1], commands[i].name))
        {
            if(i <= 1){return 0;} // --version or --help
            
            accVerify = 0;
            break;
        }
    }
    
    if(accVerify){return 1;}
    if(argc<=2){return 1;}
    
    return 0;
}

int getIdentifierEnum(char ident[])
{
    size_t commands_size = sizeof(commands)/sizeof(commands[0]);
    for(int i=0; i<=commands_size; i++)
    {
        if(!strcmp(commands[i].name, ident)){return i;}
    }
}

int main(size_t argc, char *argv[])
{
    int verfication = verifyCommand(argc, argv);
    if(verfication == 1)
    {
        puts("Command invalid! Try use --help to see valids commands"); 
        exit(1);
    }

    switch (getIdentifierEnum(argv[1]))
    {
    case 0: // version
        puts("videochar 0.0.1 (development)");
        break;

    case 1: // help
        size_t commands_size = sizeof(commands)/sizeof(commands[0]);

        puts("VIDEOCHAR HELP GUIDE: ");
        for(int i=0; i<commands_size; i++)
        {
            printf("%-10s : %s\n",commands[i].name, commands[i].desc);
        }

        break;
    
    default:
        puts("invalid command! Try use --help to see valids commands");
        break;
    }
    
    return 0;
}