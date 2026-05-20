#ifndef UART_H
#define	UART_H

#ifdef	__cplusplus
extern "C" {
#endif

void initUART1(void);
void WriteUART1(unsigned int); 
void RS232_putst(register const char*);

#ifdef	__cplusplus
}
#endif

#endif	/* UART_H */

