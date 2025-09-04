#include "pic18f4520.h"
#include "config.h"
#include "ssd.h"

void main(void) {
    float tempo1;
    //int cont = 0;
    unsigned char cont1=0, cont2=0;
    ssdInit();
    for (;;) {
        //cont++;
        cont1++;
        if (cont1==60)
        {
            cont1=0;
            cont2++;
        }
        if (cont2==100)
        {
            cont1=0;
            cont2=0;
        }
        ssdDigit(((cont1 / 1) % 10), 0); //0.1s
        ssdDigit(((cont1 / 10) % 10), 1); //1s
        ssdDigit(((cont2 / 1) % 10), 2); //10s
        ssdDigit(((cont2 / 10) % 10) , 3); //100s
        for (tempo1 = 0; tempo1 < 3000; tempo1++) // +- 10ms
        {
            ssdUpdate();
        }
    }
}