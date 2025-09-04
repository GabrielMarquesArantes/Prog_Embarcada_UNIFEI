#include "config.h"
#include "timer.h"
#include "pic18f4520.h"
#include "serial.h"
#include "ssd.h"
#include "keypad.h"
#include "adc.h"
#include "lcd.h"
#include "pwm.h"

void LeTeclado(void){
    int valor;
    kpDebounce();
    valor = kpRead();
        switch (valor){
        case 1:
           lcdCommand(0x80) ;
           lcdData('G'); lcdData('A'); lcdData('B'); lcdData('R'); lcdData('I'); lcdData('E'); lcdData('L');
           break;
        case 2:
            lcdCommand(0xC0);
            lcdData('2');lcdData('0'); lcdData('2'); lcdData('4'); lcdData('0'); lcdData('0'); lcdData('2'); lcdData('6'); lcdData('5');lcdData('9'); 
            break;
        case 4:
            pwmSet1(100);
            break;
        case 64:
            pwmSet1(0);
            break;
        case 16:
            for(int a = 0; a < 32; a++) {lcdData(' '); } 
            break;
    }
}
void Serial(void){
    int tecla = serialRead();
    unsigned char temp;
        switch (tecla){
        case 'A':
           lcdCommand(0x80) ;
           lcdData('G'); lcdData('A'); lcdData('B'); lcdData('R'); lcdData('I'); lcdData('E'); lcdData('L');
           break;
        case 'B':
            lcdCommand(0xC0);
            lcdData('2');lcdData('0'); lcdData('2'); lcdData('4'); lcdData('0'); lcdData('0'); lcdData('2'); lcdData('6'); lcdData('5');lcdData('9'); 
            break;
        case 'C':
            pwmSet1(100);
            break;
        case 'D':
            pwmSet1(0);
            break;
        case '0':
            lcdCommand(0x80);
            for(int a = 0; a < 16; a++) {lcdData(' '); }
            lcdCommand(0xC0);
            for(int a = 0; a < 16; a++) {lcdData(' '); }
            break;
        case 'T':
            temp = (adcRead()/2);
            serialSend('T');
            serialSend(':');
            serialSend(((temp / 10) % 10) + 48);
            serialSend((temp % 10) + 48);
            serialSend(13);
            break;
        }
}


void MostraDisplay(void){
    int temp;
    temp = (adcRead()/2);
    ssdDigit(temp / 10, 1);
    ssdDigit(temp % 10, 0);
}

void main(void) {
    lcdInit();
    ssdInit();
    adcInit();
    serialInit();
    timerInit();
    kpInit();
    pwmInit();
    pwmFrequency(10000);
    
    char slot;
    
    for (;;) {
        timerReset(5000);
        ssdUpdate();
        switch (slot) {
            case 0:
                LeTeclado();
                slot = 1;
                break;
            case 1:
                Serial();
                slot = 2;
                break;
            case 2:
                kpDebounce();
                slot = 3;
                break;
            case 3:
                MostraDisplay();
                slot = 0;
                break;
            default:
                slot = 0;
                break;
        }
        timerWait();
    }
}