#ifndef USART_H
#define USART_H
#include<stdint.h>
#include<math.h>
#include"./MCAL/GPIO/GPIO.h"
#include"./MCAL/RCC/RCC.h"
#include"./MCAL/NVIC/NVIC.h"


typedef enum{

    USART1 ,
    USART2,
    USART6,
    USARTNUM
}USARTS_enums;

typedef enum{

    USART_OK,
    USART_FAILED,
    USART_INVALIDPARAM,
    USART_ERROR,
    USART_BUSY,
    USART_NULLPTR
    
}USART_enuErrCode_t;

typedef struct 
{
    USARTS_enums uart;
    GPIO_strInit TXPIN;
    GPIO_strInit RXPIN;
    GPIO_port_t port;
    RCC_periph preph;
    RCC_buses bus;
    RCC_enuClkStatus stat;
    NVIC_IQR_enu uartxIrq;
    uint8_t priority;
    uint8_t data;
    uint32_t baud_rate;

    
}USART_strCFG;


USART_enuErrCode_t USART_Init(USARTS_enums USARTx , USART_strCFG *loc_str);
USART_enuErrCode_t USART_SendData(USARTS_enums USARTx , uint8_t *Data );
USART_enuErrCode_t USART_ReceiveData(USARTS_enums USARTx , uint8_t *Data );
USART_enuErrCode_t USART_SendBufferDMA(USARTS_enums u , uint8_t *Data  , uint16_t length);
USART_enuErrCode_t USART_ReceiveBufferDMA(USARTS_enums u , uint8_t * Data , uint16_t  length);


#endif
