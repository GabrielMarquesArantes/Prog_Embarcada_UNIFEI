/* 
 * File:   led.h
 * Author: aluno
 *
 * Created on 23 de Abril de 2024, 14:44
 */

#ifndef LED_H
#define	LED_H

#define TRISD (*(volatile __near unsigned char*) 0xF95)
#define PORTD (*(volatile __near unsigned char*) 0xF83)

void ConfigurarLed(void);
void LigarLed(unsigned char num);
void DesligarLed(unsigned char num);

#endif	/* LED_H */

