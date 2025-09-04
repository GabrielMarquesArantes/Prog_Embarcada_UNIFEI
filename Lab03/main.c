#include "config.h"
#include "led.h"
//inicio do programa

void main(void) {
    float i;
    TRISD = 0x00;
    for (;;) {
        LigarLed(0);
        for (i = 0; i < 1000; i++);
        DesligarLed(0);
        LigarLed(1);
        for (i = 0; i < 1000; i++);
        DesligarLed(1);
        LigarLed(2);
        for (i = 0; i < 1000; i++);
        DesligarLed(2);
        LigarLed(3);
        for (i = 0; i < 1000; i++);
        DesligarLed(3);
        LigarLed(4);
        for (i = 0; i < 1000; i++);
        DesligarLed(4);
        LigarLed(5);
        for (i = 0; i < 1000; i++);
        DesligarLed(5);
        LigarLed(6);
        for (i = 0; i < 1000; i++);
        DesligarLed(6);
        LigarLed(7);
        for (i = 0; i < 1000; i++);
        DesligarLed(7);
    }
}