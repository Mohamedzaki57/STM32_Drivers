#ifndef DMA_CFG_H
#define DMA_CFG_H
#include"./MCAL/DMA/DMA.h"

static DMA_strCFG_t DMA_strARR[DMA_REQ_NUM]={
    [DMA_REQ_USART1_TX]={
        .DMA=DMA2,
        .DMAprph=DMA2EN,
        .stream=DMA_Stream7,
        .ch=DMA_CH4,
        .streamIRQ=USART1_IRQn,
        .dataDir = DMA_MEM_T_PRPH,
        .priority=2,
        .memBrst=0,
        .prphBrst=0

        
    },
   [DMA_REQ_USART1_RX]={
       .DMA=DMA2,
       .DMAprph=DMA2EN,
        .ch=DMA_CH4,
        .stream=DMA_Stream5 ,
        .streamIRQ=USART1_IRQn,
        .dataDir = DMA_PRPH_T_MEM,
        .priority=3,
        .memBrst=0,
        .prphBrst=0
        
    },
       [DMA_REQ_USART2_TX]={
        .DMA=DMA1,
        .DMAprph=DMA1EN,
        .ch=DMA_CH4,
        .stream=DMA_Stream6 ,
        .streamIRQ=USART2_IRQn,
        .dataDir = DMA_MEM_T_PRPH,
        .priority=0,
        .memBrst=0,
        .prphBrst=0

    },
       [DMA_REQ_USART2_RX]={
        .DMA=DMA1,
        .DMAprph=DMA1EN,
        .ch=DMA_CH4,
        .stream=DMA_Stream5 ,
        .streamIRQ=USART2_IRQn,
        .dataDir = DMA_PRPH_T_MEM,
        .priority =1,
        .memBrst=0,
        .prphBrst=0

    }
    
    
};
#endif 