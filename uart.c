#include <lpc21xx.h>

#define U0THRE ((U0LSR >> 5) & 1)
#define U0RDR  (U0LSR & 1)

// initializing UART0
void uart_init(unsigned int baud)
{
    unsigned int result, pclk;

    if (VPBDIV == 0x01)
        pclk = 60000000;
    else if (VPBDIV == 0x02)
        pclk = 30000000;
    else
        pclk = 15000000;

    result = pclk / (16 * baud);

    PINSEL0 |= 0x05;              
    U0LCR = 0x83;               
    U0DLL = result & 0xFF;
    U0DLM = (result >> 8) & 0xFF;
    U0LCR = 0x03;                 
}

// transmitter function
void uart_tx(unsigned char data)
{
    while (U0THRE == 0);         
    U0THR = data;
}

// receiver function
unsigned char uart_rx(void)
{
    while (U0RDR == 0);           
    return U0RBR;
}

// string function
void uart_string(char *data)
{
    while (*data != '\0')
    {
        uart_tx(*data);
        data++;
    }
}

