#ifndef DMA_H
#define DMA_H
#include <stdint.h>
#include "./MCAL/RCC/RCC.h"
#include"./MCAL/NVIC/NVIC.h"
typedef enum
{
    DMA_OK,
    DMA_FAILED,
    DMA_invalidparam,
    DMA_ERROR,
    DMA_busy,
    DMA_nullptr,
    DMA_EVENT_DONE,
    DMA_EVENT_IDLE,
    DMA_EVENT_Error
} DMA_enuErrCode_t;

typedef enum
{
    DMA_PRPH_T_MEM,
    DMA_MEM_T_PRPH,
    DMA_MEM_T_MEM
} DMA_enuDataDIR_t;

typedef enum
{
    DMA_S8_BYTE,
    DMA_S16_HWORD,
    DMA_S32_WORD
} DMA_enuSize_t;

typedef enum
{
    DMA_PL_LOW,
    DMA_PL_MED,
    DMA_PL_HIGH,
    DMA_PL_VHIGH

} DMA_enuPL_t;

typedef enum
{
    DMA_INCR0,
    DMA_INCR4,
    DMA_INCR8,
    DMA_INCR16

} DMA_enuBrstCFG_t;

typedef enum
{
    DMA_CH0,
    DMA_CH1,
    DMA_CH2,
    DMA_CH3,
    DMA_CH4,
    DMA_CH5,
    DMA_CH6,
    DMA_CH7

} DMA_enuChannel_t;

typedef enum
{
    DMA_Stream0,
    DMA_Stream1,
    DMA_Stream2,
    DMA_Stream3,
    DMA_Stream4,
    DMA_Stream5,
    DMA_Stream6,
    DMA_Stream7
} DMA_enuStreams_t;

// ============= THIS enum for the cofig files ========
typedef enum{
    DMA_REQ_USART1_TX,
    DMA_REQ_USART1_RX,
    DMA_REQ_USART2_TX,
    DMA_REQ_USART2_RX,
    DMA_REQ_SPI1_TX,
    DMA_REQ_SPI2_RX,
    DMA_REQ_NUM
}DMA_enuRequest_t;
// ============ struct for the cofig array =========

typedef enum
{
    DMA1,
    DMA2
} DMA_enuDMAs;

typedef enum
{
    DMA_mem1,
    DMA_mem2
} DMA_enuMEMs;

typedef struct
{
    DMA_enuDMAs DMA;
    RCC_periph DMAprph;
    DMA_enuChannel_t ch;
    DMA_enuStreams_t stream;
    NVIC_IQR_enu streamIRQ;
    DMA_enuDataDIR_t dataDir;
    DMA_enuPL_t priority;
    DMA_enuBrstCFG_t memBrst;
    DMA_enuBrstCFG_t prphBrst;
    DMA_enuMEMs mem;
    DMA_enuSize_t memDSize;
    DMA_enuSize_t prphDSize;
    uint8_t minc;
    uint8_t pinc;
    uint8_t mbrst;
    uint8_t pbrst;
    uint32_t mem0Add;
    uint32_t mem1Add;
    uint32_t prphAdd;
    uint16_t count;

} DMA_strCFG_t;

typedef void (*callback)(DMA_enuErrCode_t err);

typedef struct{
    callback callbck;
    DMA_enuErrCode_t event;
}DMA_strState_t;


DMA_enuErrCode_t DMA_enuInit(DMA_strCFG_t *);
DMA_enuErrCode_t DMA_enuStartTransfer(DMA_strCFG_t *cpy_CFG);
DMA_enuErrCode_t DMA_enuStopTransfer();
DMA_enuErrCode_t DMA_enuGetStreamState();
DMA_enuErrCode_t DMA_enuRegisterCallBack();

#endif