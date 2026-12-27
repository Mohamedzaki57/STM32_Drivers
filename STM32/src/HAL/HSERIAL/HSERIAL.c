#include"./HAL/HSERIAL/HSERIAL.h"

static HSerial_enuErrcode_t HSerial_SelectOps(HSerial_Device_t * Device);
HSerial_enuErrcode_t  HSerial_Init(HSerial_Device_t* Device){
    
    if(Device == NULL) return HSerial_Invalidparam;

    if(HSerial_SelectOps(Device)!=HSerial_OK)
     return HSerial_Error;

    return Device->ops.Init(Device);
}
HSerial_enuErrcode_t  HSerial_Send(HSerial_Device_t* Device, uint8_t *data , uint16_t length){

        if(Device == NULL) return HSerial_Invalidparam;

    if(HSerial_SelectOps(Device)!=HSerial_OK)
     return HSerial_Error;

    return Device->ops.Send(Device ,data,length);
}
HSerial_enuErrcode_t  HSerial_Recieve(HSerial_Device_t* Device, uint8_t *data , uint16_t length){
    if(Device == NULL) return HSerial_Invalidparam;

    if(HSerial_SelectOps(Device)!=HSerial_OK)
     return HSerial_Error;

    return Device->ops.Recieve(Device,data , length);
}


// ======================= helpers =====================================
static HSerial_enuErrcode_t  HSerial_USARTInit(HSerial_Device_t * USARTx);
static HSerial_enuErrcode_t  HSerial_USARTSend(HSerial_Device_t * USARTx ,uint8_t *data, uint16_t length);
static HSerial_enuErrcode_t  HSerial_USARTReceive(HSerial_Device_t * USARTx , uint8_t * data , uint16_t length);
// ================ operations ============================
// function for operation and static variables to definition
static HSerial_Ops_t USART_Ops={
    .Init = HSerial_USARTInit,
    .Send = HSerial_USARTSend,
    .Recieve = HSerial_USARTReceive

};

static HSerial_enuErrcode_t HSerial_SelectOps(HSerial_Device_t * Device)
{
    if(Device==NULL) return HSerial_Invalidparam;

    switch (Device->type)
    {
    case HSerial_USART:
        Device->ops=USART_Ops;
        break;
    // ======== to be continue for the spi and i2c =========
    
    default:
        break;
    }

    return HSerial_OK;
}
// ========================== wrapper for usart init ====================
static HSerial_enuErrcode_t  HSerial_USARTInit(HSerial_Device_t * USARTx)
{
    USART_enuErrCode_t stat=USART_Init(USARTx->interface.USART,USARTx->strCfg.USART);

    if(stat== USART_OK){
       return HSerial_OK;
    }

    return HSerial_Error;
}
// =================== wrapper for usart send =====================
static HSerial_enuErrcode_t  HSerial_USARTSend(HSerial_Device_t * USARTx ,uint8_t *data, uint16_t length)
{
    // ================= gaurd checks ==================
    if(USARTx == NULL) return HSerial_Invalidparam;
    if(data == NULL) return HSerial_Invalidparam;
    if(length > 65535) return HSerial_Invalidparam;

    // ====================== send =====================
    if(USART_SendBufferDMA(USARTx->interface.USART,data,length) != USART_OK)
        return HSerial_Error;
       
    return HSerial_OK;

}

// ==================== wrapper for usart recive ====================
static HSerial_enuErrcode_t  HSerial_USARTReceive(HSerial_Device_t * USARTx , uint8_t * data , uint16_t length)
{
   // ================= gaurd checks ==============
    if(USARTx == NULL) return HSerial_Invalidparam;
    if(data == NULL) return HSerial_Invalidparam;
    if(length > 65535) return HSerial_Invalidparam;

   // =============== receive =====================
    if(USART_ReceiveBufferDMA(USARTx->interface.USART , data , length) != USART_OK)
       return HSerial_Error;

    return HSerial_OK;

}