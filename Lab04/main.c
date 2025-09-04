#include "pic18f4520.h"
#include "config.h"

void main(void) {
    //configura��o do sistema
    //
            TRISA = 0x00; //configura porta A como sa�da
            TRISD = 0x00; //configura porta D como sa�da
            TRISE = 0x00; //configura porta E como sa�da
            BitClr(INTCON2, 7); //liga pull up
            ADCON1 = 0x0E; //config AD
            BitSet(PORTA, 5); //ativa o 1o display
            BitSet(PORTA, 2); //ativa o 2o display
            BitSet(PORTE, 0); //ativa o 3o display
            BitSet(PORTE, 2); //ativa o 4o display
            //liga/desliga cada led de todos os display
            for (;;) {
                float i, j = 4000;
                PORTD = 0x00;
                        BitSet(PORTD, 0); //liga o 1o led(Set)
                        for (i = 0; i < j; i++);
                        BitSet(PORTD, 1); //liga o 2o led(Set)
                        for (i = 1; i < j; i++);
                        BitSet(PORTD, 2); //desliga o 3o led(Clr)
                        for (i = 1; i < j; i++);
                        BitSet(PORTD, 3); //desliga o 4o led(Clr)
                        for (i = 1; i < j; i++);
                        BitSet(PORTD, 4);
                        for (i = 1; i < j; i++);
                        BitSet(PORTD, 5);
                        for (i = 1; i < j; i++);
                        BitSet(PORTD, 6);
                        for (i = 1; i < j; i++);
                        BitClr(PORTD, 7);
         }
    //
      //... continua at� PORTD,7
    //configura��o do sistema
    TRISA = 0x00; //configura porta A como sa�da
    TRISD = 0x00; //configura porta D como sa�da
    TRISE = 0x00; //configura porta E como sa�da
    BitClr(INTCON2, 7); //liga pull up
    ADCON1 = 0x0E; //config AD
    BitSet(PORTA, 5); //ativa o 1o display
    BitSet(PORTA, 2); //ativa o 2o display
    BitSet(PORTE, 0); //ativa o 3o display
    BitSet(PORTE, 2); //ativa o 4o display
    //liga/desliga cada led de todos os display
    BitClr(INTCON2, 7); //liga pull up
    ADCON1 = 0x0E; //config AD
    TRISB = 0xFE; //config porta para ler teclas A e B
    PORTB = 0x00; //config porta para ler teclas A e B
    for (;;) {
        if  (!BitTst(PORTB, 4)) {
            //A chave est� pressionada
            PORTD = 0x77; //mostra o n�mero A no display
        } else if (!BitTst(PORTB, 5)) {
            BitSet(PORTD, 0); //liga o 1o led(Set)
            BitSet(PORTD, 1); //liga o 2o led(Set)
            BitSet(PORTD, 2); //desliga o 3o led(Clr)
            BitSet(PORTD, 3); //desliga o 4o led(Clr)
            BitClr(PORTD, 4);
            BitSet(PORTD, 5);
            BitSet(PORTD, 6);
            BitClr(PORTD, 7);
        } else {
            //A chave est� solta
        }
    }
    //Bitset(PORTB, 5);
}
