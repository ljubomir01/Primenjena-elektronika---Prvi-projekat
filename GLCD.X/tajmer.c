#include "tajmer.h"
#define TMR2_period 312
//#define TMR2_period 63
volatile unsigned int stoperica; 
/*
 * Timer1:
 * - koristi se kao vremenska baza za delay funkcije
 * - Fosc = 10MHz (XT + PLL x4) -> Fcy = Fosc/4 = 2.5MHz
 * - 1 tick = 0.4us
 */
void Init_T1(void)
{
    T1CONbits.TON = 0;
    T1CONbits.TCS = 0;     //* interni takt 
    T1CONbits.TCKPS = 0;   //* preskaler 1:1 
    TMR1 = 0;
    PR1 = 0xFFFF;          //* nije kriticno za polling delay 
    T1CONbits.TON = 1;
}
void Init_T2(void)
{
    T2CONbits.TON = 0; //T2 off
	T2CONbits.TCKPS = 1;    // prescaler 1:8
    PR2 = TMR2_period;
	TMR2 = 0;
	//T2CONbits.TCS = 0; // 0 = Internal clock (FOSC/4)
	//IPC1bits.T2IP = 3 // T2 interrupt pririty (0-7)
	//SRbits.IPL = 3; // CPU interrupt priority is 3(11)
	IFS0bits.T2IF = 0; // clear interrupt flag
	IEC0bits.T2IE = 1; // enable interrupt

	T2CONbits.TON = 1; // T2 on 
}
void __attribute__((__interrupt__,auto_psv)) _T2Interrupt(void) {  // svakih 0.1ms


  stoperica++;  // brojac za funkciju Delay_ms/Delay_function

  IFS0bits.T2IF = 0;
}
void Delay_ms(int vreme) {  // funkcija za kasnjenje u milisekundama
    unsigned int start = stoperica;
    while ((stoperica - start) < vreme);
}



/*
 * Timer2:
 * - trenutno nije obavezan (rezerva za prosirenja)
 */
/*void Init_T2(void)
{
    T2CONbits.TON = 0;
    T2CONbits.TCS = 0;
    T2CONbits.TCKPS = 0;   /* preskaler 1:1 
    TMR2 = 0;
    PR2 = 0xFFFF;
    T2CONbits.TON = 1;
}*/

/*
 * Softversko kasnjenje ~500us
 * t = broj intervala od ~500us
 */
/*void Delay_500u(unsigned int t)
{
    unsigned int i;

    for (i = 0; i < t; i++)
    {
        TMR1 = 0;
        while (TMR1 < 1250);   /* 1250 * 0.4us = 500us 
    }
}
*/
/*
 * Softversko kasnjenje u milisekundama
 */
/*void Delay_ms(unsigned int ms)
{
    unsigned int i;

    for (i = 0; i < ms; i++)
    {
        Delay_500u(2);         /* 2 * 500us = 1ms 
    }
}*/
