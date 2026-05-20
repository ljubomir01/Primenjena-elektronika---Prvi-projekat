#include "UART.h"
#include <p30f4013.h>

void initUART1(void) {
  U1BRG = 0x0040;  // baud rate 9600
  U1MODEbits.ALTIO = 0;
  IEC0bits.U1RXIE = 1;
  U1STA &= 0xfffc;
  U1MODEbits.UARTEN = 1;
  U1STAbits.UTXEN = 1;
}

void WriteUART1(unsigned int data) {  // ispis jednog karaktera za UART
  while (U1STAbits.TRMT == 0);
  if (U1MODEbits.PDSEL == 3)
    U1TXREG = data;
  else
    U1TXREG = data & 0xFF;
}

void RS232_putst(register const char* str) {  // ispis stringa za UART
  while ((*str) != 0) {
    WriteUART1(*str);
    if (*str == 13) WriteUART1(10);
    if (*str == 10) WriteUART1(13);
    str++;
  }
}

