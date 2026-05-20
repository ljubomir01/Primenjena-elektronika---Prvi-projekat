#ifndef TAJMER_H
#define TAJMER_H

#include <p30f4013.h>

extern volatile unsigned int stoperica;
/* Inicijalizacija tajmera */
void Init_T1(void);
void Init_T2(void);

/* Softverske odgode */
void Delay_ms(int vreme);
//void Delay_ms(unsigned int ms);
//void Delay_500u(unsigned int t);

#endif
