#include "funkcije.h"
#include "tajmer.h"

/* ================= DEFINICIJE PINOVA ================= */

/* BUZZER */
#define BUZZER_LAT   LATAbits.LATA11
#define BUZZER_TRIS  TRISAbits.TRISA11

/* SERVO (PWM signal) */
#define SERVO_LAT    LATBbits.LATB12
#define SERVO_TRIS   TRISBbits.TRISB12


/* PIR */
#define PIR_PORT     PORTBbits.RB7
#define PIR_TRIS     TRISBbits.TRISB7

/* Koliko puta saljemo servo impuls da pouzdano dodje u polozaj */
#define SERVO_PULSE_CYCLES  30

/* ================= BUZZER ================= */

void initPiezo(void)
{
    BUZZER_TRIS = 0;   /* output */
    BUZZER_LAT = 0;    /* off */
}

void ukljuciBuzzer(void)
{
    BUZZER_LAT = 1;
}

void iskljuciBuzzer(void)
{
    BUZZER_LAT = 0;
}

/* ================= SERVO BRAVA ================= */

void initBrava(void)
{
    SERVO_TRIS = 0;    /* output */
    SERVO_LAT = 0;
}

/*
 * stanje = 0 -> vrata zatvorena (impuls ~1ms)
 * stanje = 1 -> vrata otvorena  (impuls ~2ms)
 */
void brava(unsigned char stanje)
{
    unsigned int i;

    for (i = 0; i < SERVO_PULSE_CYCLES; i++)
    {
        SERVO_LAT = 1;

        if (stanje == 0)
            Delay_ms(4);//~1ms
        else
            Delay_ms(8);//~2ms

        SERVO_LAT = 0;

        /* dopuna do ~20ms perioda */
        if (stanje == 0)
            Delay_ms(76); //~19ms
        else
            Delay_ms(72); //~18ms
    }
}

/* ================= PIR SENZOR ================= */

void initPIR(void)
{
    ADPCFGbits.PCFG7 = 1;
    PIR_TRIS = 1;   /* input */
}

unsigned char PIR_Read(void)
{
    return (PIR_PORT ? 1 : 0);
}

