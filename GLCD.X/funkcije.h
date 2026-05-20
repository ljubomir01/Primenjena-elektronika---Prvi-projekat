#ifndef FUNKCIJE_H
#define FUNKCIJE_H

#include <p30f4013.h>

/* ================= BUZZER ================= */
void initPiezo(void);
void ukljuciBuzzer(void);
void iskljuciBuzzer(void);

/* ================= SERVO BRAVA ================= */
void initBrava(void);
void brava(unsigned char stanje);   // 0 = zatvorena, 1 = otvorena

/* ================= PIR SENZOR ================= */
void initPIR(void);
unsigned char PIR_Read(void);

#endif
