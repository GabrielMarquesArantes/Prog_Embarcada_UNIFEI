#include "config.h"
#include "pic18f4520.h"
#include "lcd.h"
#include "studio.h"
//inicio do programa

void main(void) {
    /*char i;
    char msg[12] = "Hello World";
    lcdInit();
    lcdCommand(0x80);
    for (i = 0; i < 11; i++) {
        lcdData(msg[i]);
    }
    lcdCommand(0xC0);*/
    lcdInit();
    print("ECOP14\nIESTI UNIFEI");
    for(;;);
}