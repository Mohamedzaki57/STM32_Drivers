

#include "./MCAL/USART/USART.h"


 USART_strCFG USART_arr[USARTNUM]={

    [USART1]={
        .TXPIN={
            .Init_pin=GPIO_PIN9,
            .Init_port=GPIOA,
            .Init_AFR=GPIO_AFR7,
            .Init_mode=MODE_ALTER,
            .Init_outType=PUSHPULL,
            .Init_PUPD=PULLUP,
        },
        .RXPIN={
            .Init_pin=GPIO_PIN10,
            .Init_port=GPIOA,
            .Init_AFR=GPIO_AFR7,
            .Init_mode=MODE_ALTER,
            .Init_outType=PUSHPULL,
            .Init_PUPD=PULLUP,
        },
        .preph=USART1EN,
        .bus=APB2,
        .stat=CLK_ON,
        .baud_rate=9600,
        .uartxIrq=USART1_IRQn,
        .priority=7
    },
    [USART2]={
        .TXPIN={
            .Init_pin=GPIO_PIN2,
            .Init_port=GPIOA,
            .Init_AFR=GPIO_AFR7,
            .Init_mode=MODE_ALTER,
            .Init_outType=PUSHPULL,
            .Init_PUPD=PULLUP,
        },
        .RXPIN={
            .Init_pin=GPIO_PIN3,
            .Init_port=GPIOA,
            .Init_AFR=GPIO_AFR7,
            .Init_mode=MODE_ALTER,
            .Init_outType=PUSHPULL,
            .Init_PUPD=PULLUP,
        },
        .preph=USART2EN,
        .bus=APB1,
        .stat=CLK_ON,
        .baud_rate=9600,
        .uartxIrq=USART2_IRQn,
        .priority=7

    },
    [USART6]={
        .TXPIN={
            .Init_pin=GPIO_PIN2,
            .Init_port=GPIOA,
            .Init_AFR=GPIO_AFR5,
            .Init_mode=MODE_ALTER,
            .Init_outType=PUSHPULL,
            .Init_PUPD=PULLUP,
        },
        .RXPIN={
            .Init_pin=GPIO_PIN2,
            .Init_port=GPIOA,
            .Init_AFR=GPIO_AFR5,
            .Init_mode=MODE_ALTER,
            .Init_outType=PUSHPULL,
            .Init_PUPD=PULLUP,
        },
        .preph=USART1EN,
        .bus=APB2,
        .stat=CLK_ON,
        .uartxIrq=USART6_IRQn,
        .priority=7

    }
};



