#ifndef DMA_CFG_H
#define DMA_CFG_H
#include"./MCAL/DMA/DMA.h"

static DMA_strCFG_t DMA_strARR[DMA_REQ_NUM]={
    [DMA_REQ_USART1_TX]={
        .ch=DMA_CH4,
        .stream=DMA_Stream7,
        .DMA=DMA2,
        .streamIRQ=USART1_IRQn
        
    },
   [DMA_REQ_USART1_RX]={
        .ch=DMA_CH4,
        .stream=DMA_Stream5 ,
        .DMA=DMA2,
        .streamIRQ=USART1_IRQn
        
    },
       [DMA_REQ_USART2_TX]={
        .ch=DMA_CH4,
        .stream=DMA_Stream6 ,
        .DMA=DMA1,
        .streamIRQ=USART2_IRQn,
        .DMAprph=DMA1EN
        
    },
       [DMA_REQ_USART2_RX]={
        .ch=DMA_CH4,
        .stream=DMA_Stream5 ,
        .DMA=DMA1,
        .streamIRQ=USART2_IRQn,
        .DMAprph=DMA1EN
        
    }
    
    
};
#endif 