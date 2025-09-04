#include "led.h"


void ConfigurarLed(void)
{
    TRISD = 0X00;
    PORTD = 0XFF;
}
void LigarLed(unsigned char num)
{
    PORTD |= (1<<num);
}
void DesligarLed(unsigned char num)
{
    PORTD &= ~(1<<num);
}
