#ifndef HSERIAL_H
#define HSERIAL_H
#include"./MCAL/USART/USART.h"
#include"./MCAL/SPI/SPI.h"



// ========== error codes for =================
typedef enum{
    HSerial_OK,
    HSerial_FAILED,
    HSerial_Error,
    HSerial_Busy,
    HSerial_Invalidparam
}HSerial_enuErrcode_t ;

// =========== types the hserial will communicate with ======
typedef enum{

   HSerial_USART,
   HSerial_SPI,
   HSerial_I2C

}HSerial_Type_t;


typedef union{

   USARTS_enums USART;
   SPI_enuSPIs_t SPI;
   

}HSerial_interface_t;

typedef struct HSerial_Device HSerial_Device_t;

typedef struct{
    HSerial_enuErrcode_t   (*Init)(HSerial_Device_t*);
    HSerial_enuErrcode_t   (*Send)(HSerial_Device_t* ,uint8_t* data,uint16_t length );
    HSerial_enuErrcode_t   (*Recieve)(HSerial_Device_t* ,uint8_t *data,uint16_t length );
    HSerial_enuErrcode_t   (*DeInit)(HSerial_Device_t* );
    
}HSerial_Ops_t;


typedef union{

    USART_strCFG *USART;
    SPI_strCfg_t *SPI;

    
}HSerial_ConfigUnion_t;

 struct HSerial_Device{

    HSerial_Type_t type;
    HSerial_interface_t interface;
   HSerial_ConfigUnion_t strCfg;
   HSerial_Ops_t ops;

};


HSerial_enuErrcode_t  HSerial_Init(HSerial_Device_t*);
HSerial_enuErrcode_t  HSerial_Send(HSerial_Device_t* Device, uint8_t *data , uint16_t length);
HSerial_enuErrcode_t  HSerial_Recieve(HSerial_Device_t* Device, uint8_t *data , uint16_t length);
#endif


