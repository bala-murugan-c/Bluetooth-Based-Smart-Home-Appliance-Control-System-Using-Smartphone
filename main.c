#include <lpc21xx.h>
#include "header.h"

#define sw1 ((IOPIN0 >> 14) & 1)
#define sw2 ((IOPIN0 >> 15) & 1)
#define sw3 ((IOPIN0 >> 16) & 1)        // mode change switch
#define led1 (1 << 17)
#define led2 (1 << 18)
#define led3 (1 << 19)                  // mode LED

// to receive data from the Bluetooth
int uart_rx_nb(unsigned char *ch)
{
    if (U0LSR & 1)
    {
        *ch = U0RBR;
        return 1;
    }
    return 0;
}

// LED toggle logic
void toggle_led(unsigned int led)
{
    if (IOPIN0 & led)
        IOCLR0 = led;
    else
        IOSET0 = led;
}

int main()
{
    unsigned char flag = 0, ch = 0;

    IODIR0 |= led1 | led2 | led3;
    IOSET0 = led1 | led2 | led3;
    uart_init(9600);

    while (1)
    {
        if (sw3 == 0)                   // mode change logic
        {
            flag = !flag;
            toggle_led(led3);           // status LED
            delay_ms(20);
            while (sw3 == 0);
            delay_ms(20);

            if (flag)
            {
                while (U0LSR & 1)       // discard old data
                    ch = U0RBR;

                uart_string("Bluetooth mode\r\n");
                uart_string("1)LED 1 ON 2)LED 1 OFF\r\n");
                uart_string("3)LED 2 ON 4)LED 2 OFF\r\n");
            }
        }

        if (flag == 0)                  // switch mode
        {
            if (sw1 == 0)
            {
                toggle_led(led1);
                delay_ms(20);
                while (sw1 == 0);
                delay_ms(20);
            }

            if (sw2 == 0)
            {
                toggle_led(led2);
                delay_ms(20);
                while (sw2 == 0);
                delay_ms(20);
            }
        }
        else                            // Bluetooth mode
        {
            if (uart_rx_nb(&ch) && ch != '\r' && ch != '\n')
            {
                uart_tx(ch);
                uart_string("\r\n");

                switch (ch)
                {
                    case '1': IOCLR0 = led1; break;
                    case '2': IOSET0 = led1; break;
                    case '3': IOCLR0 = led2; break;
                    case '4': IOSET0 = led2; break;
                    default: uart_string("Invalid input\r\n"); break;
                }
            }
        }
    }
}
