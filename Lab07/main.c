#include "config.h"
#include "lcd.h"
#include "rtc.h"
#include "serial.h"

void main(void) {
    float i;
    unsigned char dadoSerial;
    unsigned char comando[7];
    unsigned char c;
    int indice=0;
    //Inicializacoes
    lcdInit();
    serialInit();
    rtcInit();
    rtcSetDateTime();
    for (;;) {
        c=serialRead();
        dadoSerial = serialRead();
        if (dadoSerial != 0) { //Se dado e valido
            /*switch (dadoSerial) {
                case 'H':
                    rtcPutHours(rtcGetHours() + 1);
                    break;
                case 'h':
                    rtcPutHours(rtcGetHours() - 1);
                    break;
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
            }*/
            comando[indice]=c;
             indice++;
            serialSend(c);
            if (indice == 7) {
                indice = 0; // Reset index for next command
                serialSend('=');
                // Verifica se o comando é para alterar data ou hora
                if (comando[0] == 'D') { // Comando para alterar data
                    int dia = (comando[1] - '0') * 10 + (comando[2] - '0');
                    int mes = (comando[3] - '0') * 10 + (comando[4] - '0');
                    int ano = (comando[5] - '0') * 10 + (comando[6] - '0');
                   
                    rtcPutDate(dia);
                    rtcPutMonth(mes);
                    rtcPutYear(ano);
                    serialSend('-');
                } else if (comando[0] == 'H') { // Comando para alterar hora
                    int hora = (comando[1] - '0') * 10 + (comando[2] - '0');
                    int minuto = (comando[3] - '0') * 10 + (comando[4] - '0');
                    int segundo = (comando[5] - '0') * 10 + (comando[6] - '0');
                   
                    rtcPutHours(hora);
                    rtcPutMinutes(minuto);
                    rtcPutSeconds(segundo);
                    serialSend('+');
                }
            }
        }
        //Le horario do RTC
        lcdCommand(0x80);
        lcdData(((rtcGetHours() / 10) % 10) + 48);
        lcdData((rtcGetHours() % 10) + 48);
        lcdData(':');
        lcdData(((rtcGetMinutes() / 10) % 10) + 48);
        lcdData((rtcGetMinutes() % 10) + 48);
        lcdData(':');
        lcdData(((rtcGetSeconds() / 10) % 10) + 48);
        lcdData((rtcGetSeconds() % 10) + 48);
        //segunda linha
        lcdCommand(0xC0);
        lcdData(((rtcGetDate()/ 10) % 10) + 48);
        lcdData((rtcGetDate()% 10) + 48);
        lcdData('/');
        lcdData(((rtcGetMonth() / 10) % 10) + 48);
        lcdData((rtcGetMonth() % 10) + 48);
        lcdData('/');
        lcdData(((rtcGetYear()/ 10) % 10) + 48);
        lcdData((rtcGetYear() % 10) + 48);
        for (i = 0; i < 1000; i++);
    }
}