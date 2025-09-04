#include "config.h"
#include "pic18f4520.h"
#include "ssd.h"
#include "keypad.h"

void main(void) {
    char i = 0;
    unsigned char tecla, cont=0, cont2, cont3;
    ssdInit();
    kpInit();
    for (;;) {
        ssdUpdate();
        kpDebounce();
        tecla = kpRead();
        ssdDigit(tecla, 0);
        if (tecla!=0x00){
            cont++;
            if (cont>=100){
                cont=0;
            }
        }
        cont2=cont%10;
        cont3=cont/10;
        ssdDigit(cont2, 2);
        ssdDigit(cont3, 3);
    }
}
