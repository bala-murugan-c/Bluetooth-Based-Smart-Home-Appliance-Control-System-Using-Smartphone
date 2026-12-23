#ifndef HEADER_H
#define HEADER_H

extern void delay_ms(unsigned int ms);
extern void uart_init(unsigned int baud);
extern void uart_tx(unsigned char data);
extern unsigned int uart_rx(void);
extern void uart_string(unsigned char *data);

#endif
