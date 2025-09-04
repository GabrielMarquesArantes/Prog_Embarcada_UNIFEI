#include "config.h"
#include "lcd.h"
#include "adc.h"
#include "pic18f4520.h"
#include "pwm.h"
#include "keypad.h"
#include "controle.h"
#include "serial.h"

void PrintInt(int valor, int limsup, int liminf) {
    //lcdInit();
    lcdCommand(0x80);
    
    lcdData('T');
    lcdData((valor / 1000) % 10 + 48);
    lcdData((valor / 100) % 10 + 48);
    lcdData((valor / 10) % 10 + 48);
    lcdData(valor % 10 + 48);
    
    /*
    lcdData('T');
    lcdData(serialRead());
    lcdData(serialRead());
    lcdData(serialRead());
    lcdData(serialRead());
    */
    lcdData('H');
    lcdData((limsup / 1000) % 10 + 48);
    lcdData((limsup / 100) % 10 + 48);
    lcdData((limsup / 10) % 10 + 48);
    lcdData(limsup % 10 + 48);
    lcdData('L');
    lcdData((liminf / 1000) % 10 + 48);
    lcdData((liminf / 100) % 10 + 48);
    lcdData((liminf / 10) % 10 + 48);
    lcdData(liminf % 10 + 48);
}

void PrintInt2(int valor) {
    //lcdInit();
    int liminf = li();
    int limsup = ls();
    lcdCommand(0xC0);

    lcdData('C');
    lcdData(':');
    if (valor > limsup) {
        lcdData('0');
        lcdData('1');
        lcdData('0');
        lcdData('0');
    } else {
        lcdData('0');
        lcdData('0');
        lcdData('0');
        lcdData('0');
    }

    lcdData(' ');
    lcdData('A');
    lcdData(':');
    if (valor < liminf) {
        lcdData('0');
        lcdData('1');
        lcdData('0');
        lcdData('0');
    } else {
        lcdData('0');
        lcdData('0');
        lcdData('0');
        lcdData('0');
    }
}

int LeTemperatura(void) {
    int temperatura;
    //adcInit();
    temperatura = adcRead();
    temperatura = temperatura / 2;
    return temperatura;
}

void main(void) {
    int val;
    unsigned int tecla = 16;
    lcdInit();
    adcInit();
    pwmInit();
    kpInit();
    pwmFrequency(1000);
    ConfiguraLimiteSuperior(25);
    ConfiguraLimiteInferior(20);

    for (;;) {
        val = LeTemperatura();
        PrintInt(val, 25, 20);
        PrintInt2(val);
        AtualizarSistema();
        kpDebounce();
        /*
        unsigned char dadoSerial, c;
        c=serialRead();
        dadoSerial = serialRead();
        if (dadoSerial != 0) { //Se dado e valido
            switch (dadoSerial) {
                case 'h':
                    lcdCommand(0x80);
                    lcdData(serialRead());
                    break;
        */
         /*
                case 'M':
                    rtcPutMinutes(rtcGetMinutes() + 1);
                    break;
                case 'm':
                    rtcPutMinutes(rtcGetMinutes() - 1);
                    break;
                case 'd':
                    rtcPutDate(rtcGetDate() - 1);
                    break;
                case 'D':
                    rtcPutDate(rtcGetDate() + 1);
                    break;
                case 'n':
                    rtcPutMonth(rtcGetMonth() - 1);
                    break;
                case 'N':
                    rtcPutMonth(rtcGetMonth() + 1);
                    break;
                case 'y':
                    rtcPutYear(rtcGetYear() - 1);
                    break;
                case 'Y':
                    rtcPutYear(rtcGetYear() + 1);
                    break;
         */
             
        
        if (kpRead() != tecla) {
            tecla = kpRead();

            if (BitTst(tecla, 0)) //ligar o cooler
            {
                pwmSet1(100);
            }

            if (BitTst(tecla, 1)) // desligar o cooler
            {
                pwmSet1(0);
            }

            if (BitTst(tecla, 2)) // ligar o aquecedor
            {
                pwmSet2(100);
            }

            if (BitTst(tecla, 3)) // desligar o aquecedor
            {
                pwmSet2(0);
            }
        
        }
        
    }
}