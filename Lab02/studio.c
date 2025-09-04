#include "config.h"
#include "pic18f4520.h"
#include "lcd.h"

void print(char mesg[32])
{
    char i, r, aux1=0;
    for (i=0; i<31; i++)
    {
        if (mesg[i]=='\n')     
        {
            lcdCommand(0xC0);
        }
        else if (mesg[i]=='\0')
        {
            break;
        }
        
        else
        {
            lcdData(mesg[i]);
        }

    }
}