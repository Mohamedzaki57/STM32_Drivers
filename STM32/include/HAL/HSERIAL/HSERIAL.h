#ifndef HSERIAL_CFG_H
#define HSERIAL_CFG_H
#include"./MCAL/USART/USART.h"
#include"./MCAL/SPI/SPI.h"



typedef enum{
    HSERIAL_OK,
    HSERIAL_FAILED,
    HSERIAL_ERROR,
    HSERIAL_INVALIDPARAM
}HSERIAL_enuErrCode_t;


typedef enum{

   HSERIAL_UART,
   HSERIAL_SPI,
   HSERIAL_I2C

}HSERIAL_enuInterfaces_t;


typedef struct{

    HSERIAL_enuInterfaces_t interface;
    union 
    {
        USART_strCFG uart;
        SPI_strCfg_t spi;
    };
    
    // Status (*Init)(void *config);

    // Status (*Send)(const uint8_t *data,
    //                uint16_t length);

    // Status (*Receive)(uint8_t *data,
    //                   uint16_t length);


}HSERIAL_enuConfg_t;


HSERIAL_enuErrCode_t HSERIAL_enuInit();
HSERIAL_enuErrCode_t HSERIAL_enuSend();
HSERIAL_enuErrCode_t HSERIAL_enuRecieve();

#endif