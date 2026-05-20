#include <p30f4013.h>
#include <stdlib.h>

#include "adc.h"
#include "tajmer.h"      
#include "UART.h"
#include "driverGLCD.h"
#include "funkcije.h"
#include "config.h"
//#include "touchpanel.h"

#define DRIVE_A LATCbits.LATC13
#define DRIVE_B LATCbits.LATC14

_FOSC(CSW_FSCM_OFF & XT_PLL4);
_FWDT(WDT_OFF);
_FGS(CODE_PROT_OFF);
//moj kod
unsigned int alarm_active = 0;
unsigned int door = 0;
unsigned int gas_detected = 0;
unsigned int motion_detected = 0;

/* ADC vrednosti */
volatile unsigned int gas_value = 0; 
volatile unsigned int light_value = 0;
volatile unsigned int day_value = 0;

/*const unsigned int AD_Xmin = 220;
const unsigned int AD_Xmax = 3642;
const unsigned int AD_Ymin = 520;
const unsigned int AD_Ymax = 3450;*/

unsigned int sirovi0, sirovi1; // X, Y, foto, MQ3...
volatile unsigned int temp0, temp1;

unsigned int X, Y, x_vrednost, y_vrednost;


unsigned char tempRX;

unsigned int i;
unsigned int stanje = 0;
unsigned int touch_block = 0;

void Touch_Panel(void);
void GLCD_Write(void);
unsigned char Touch_Alarm(void);
//unsigned char Touch_Door(void);

void __attribute__((__interrupt__)) _U1RXInterrupt(void) {  // interrupt za UART
  IFS0bits.U1RXIF = 0;
  tempRX = 0;
  tempRX = U1RXREG;
}


void __attribute__((__interrupt__)) _ADCInterrupt(void) {
  light_value = ADCBUF2; // foto
  gas_value = ADCBUF3; // MQ3
  day_value = (light_value > LIGHT_THRESHOLD) ? 1 : 0;
  gas_detected = (gas_value > GAS_THRESHOLD) ? 1 : 0;
  

  sirovi0 = ADCBUF0;  // 0 X
  sirovi1 = ADCBUF1;  // 1 Y

  temp0 = sirovi0;
  temp1 = sirovi1;

  IFS0bits.ADIF = 0;
}


int main(void){
    ConfigureADCPins();
    ADCinit();
    //Init_T1();
    
    initUART1(); 
    ConfigureLCDPins();
    //Touch_Panel();
    GLCD_LcdInit();
    GLCD_ClrScr();
    ADCON1bits.ADON = 1;
    Init_T2();
    
    initPiezo();
    initBrava();
    initPIR();

    brava(0);              /* vrata zatvorena */
    iskljuciBuzzer();
    
    RS232_putst("Sistem pokrenut\r\n");
    
    while(1){
        motion_detected = PIR_Read();
        
        GLCD_Write();
        Touch_Panel();
        if (!touch_block)
        {
            if (Touch_Alarm() && !alarm_active)
            {
                alarm_active = 1;
                touch_block = 1;
            }
            else if (Touch_Alarm() && alarm_active)
            {
                alarm_active = 0;
                touch_block = 1;
            }
        }
        else
        {
            /* jednostavan debounce */
            if (!Touch_Alarm())
            {
                touch_block = 0;
            }
        }
        
        if (alarm_active){
            if(!door){
                stanje = 1;
                    door = 1;
                    for (i = 0; i < 3; i++){
                        ukljuciBuzzer();
                        Delay_ms(350);
                        iskljuciBuzzer();
                        Delay_ms(350);
                    }
                    brava(1);
                    RS232_putst("Zatvaranje vrata\r\n");
                    Delay_ms(200);}
        }
        else if (!alarm_active && door && stanje){
                door= 0;
                for (i = 0; i < 3; i++){
                        ukljuciBuzzer();
                        Delay_ms(350);
                        iskljuciBuzzer();
                        Delay_ms(350);
                }
                brava(0);
                RS232_putst("Otvaranje vrata\r\n");
                Delay_ms(180);
                stanje = 0;
            }else{
            Delay_ms(100);
            }
        
        
        Delay_ms(200);
    }
}

void GLCD_Write(void){
    GLCD_ClrScr();

        GLCD_PrintString(0, 0, "ALARM:");
        GLCD_PrintString(45, 0, alarm_active ? "ON" : "OFF");
        GLCD_PrintString(0, 1, "GAS:");
        GLCD_PrintString(45, 1, gas_detected ? "DA" : "NE");
        //GLCD_PrintNumber(45, 1, gas_value);
        /*GLCD_PrintString(0, 0, "Y:");
        GLCD_PrintNumber(45, 0, y_vrednost);
        GLCD_PrintString(0, 1, "X:");
        GLCD_PrintNumber(45, 1, x_vrednost);*/
        GLCD_PrintString(0, 2, "MOVE:");
        GLCD_PrintString(45, 2, motion_detected ? "DA" : "NE");
        GLCD_PrintString(0, 3, "DOOR:");
        GLCD_PrintString(45, 3, !door ? "OPEN" : "CLOSED");
        GLCD_PrintString(0, 4, "SVETLO:"); 
        //GLCD_PrintNumber(45, 4, light_value);
        GLCD_PrintString(45, 4, day_value ? "DAN" : "NOC");
        GLCD_Rectangle(2, 42, 126, 62);
        GLCD_PrintString(48, 6, "ON/OFF");
        /*GLCD_Rectangle(66, 42, 126, 62);
        GLCD_PrintString(67, 6, "OPEN/CLOSE");*/
}

void Touch_Panel(void) {
  // vode horizontalni tranzistori
  DRIVE_A = 1;
  DRIVE_B = 0;

  Delay_ms(100);  // cekamo jedno vreme da se odradi AD konverzija

  // ocitavamo x
  x_vrednost =
      temp0;  // temp0 je vrednost koji nam daje AD konvertor na BOTTOM pinu

  // vode vertikalni tranzistori

  DRIVE_A = 0;
  DRIVE_B = 1;

  Delay_ms(100);  // cekamo jedno vreme da se odradi AD konverzija

  // ocitavamo y
  y_vrednost =
      temp1;  // temp1 je vrednost koji nam daje AD konvertor na LEFT pinu

  // Ako ?elimo da nam X i Y koordinate budu kao rezolucija ekrana 128x64 treba
  // skalirati vrednosti x_vrednost i y_vrednost tako da budu u opsegu od 0-128
  // odnosno 0-64 skaliranje x-koordinate

  X = (x_vrednost - 161) * 0.03740;

  // X= ((x_vrednost-AD_Xmin)/(AD_Xmax-AD_Xmin))*128;
  // vrednosti AD_Xmin i AD_Xmax su minimalne i maksimalne vrednosti koje daje
  // AD konvertor za touch panel.

  // Skaliranje Y-koordinate
  Y = ((y_vrednost - 500) * 0.02184);

  //	Y= ((y_vrednost-AD_Ymin)/(AD_Ymax-AD_Ymin))*64;
}
/*
 PROVERITI PRVO RAW VREDNOSTI ZA TOUCH PRI DODIRIVANJU KOCKE, PA DA PROMENIMO ZA TOUCH
 * 
 * 
 
 */
unsigned char Touch_Alarm(void)
{

    if (x_vrednost > TOUCH_ALARM_X_MIN && x_vrednost < TOUCH_ALARM_X_MAX &&
        y_vrednost > TOUCH_ALARM_Y_MIN && y_vrednost < TOUCH_ALARM_Y_MAX)
        return 1;

    return 0;
}

/*unsigned char Touch_Door(void)
{

    if (x_vrednost > TOUCH_DOOR_X_MIN && x_vrednost < TOUCH_DOOR_X_MAX &&
        y_vrednost > TOUCH_DOOR_Y_MIN && y_vrednost < TOUCH_DOOR_Y_MAX)
        return 1;

    return 0;
}
*/