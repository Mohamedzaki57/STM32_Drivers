#include "./MCAL/USART/USART_PRIV.h"
#include "./MCAL/USART/USART.h"
#include"./MCAL/USART/USART_CFG.h"
#include"./MCAL/DMA/DMA.h"
#include"./MCAL/DMA/DMA_CFG.h"
#include"./BIT_MATH.h"

static volatile uint8_t txData[USARTNUM];
static volatile uint8_t rxData[USARTNUM];

static volatile uint8_t txPending[USARTNUM] = {0};
static volatile uint8_t rxReady[USARTNUM]   = {0};


// =============== Init ================

USART_enuErrCode_t USART_Init(USARTS_enums u , USART_strCFG *loc_str)
{

    if((uint8_t)u >=USARTNUM) return USART_INVALIDPARAM;

    // ================ rcc configration =================
    if(RCC_enuPeripheralCLK(loc_str->preph,loc_str->stat,loc_str->bus) !=RCC_OK) return USART_ERROR;
     if(RCC_enuPeripheralCLK(GPIOAEN,loc_str->stat,AHB1) !=RCC_OK) return USART_ERROR;

    //================ gpio cnfg ================ we make tx & rx alternative pins
    if(GPIO_InitPin(&loc_str->TXPIN) !=GPIO_OK) return USART_ERROR;
    if(GPIO_InitPin(&loc_str->RXPIN) !=GPIO_OK) return USART_ERROR;
    //================= control register confg ==================
    CLRREG(USARTS[u]->CR1);
    SETBIT(USARTS[u]->CR1,RE);
    SETBIT(USARTS[u]->CR1,TE);
    SETBIT(USARTS[u]->CR1,RXNEIE);
    // SETBIT(USARTS[u]->CR1,TCIE);
    // SETBIT(USARTS[u]->CR1,IDLEIE);
    CLRBIT(USARTS[u]->CR1,M);
    CLRBIT(USARTS[u]->CR1,OVER8);
    ////////////////////control register 2 confg////////////
    // CLRREG(USARTS[u]->CR2);
    // SETBIT(USARTS[u]->CR2,LINEN); // ========== when we need to send break we should use SBK in CR1
    // // SETBIT(USARTS[u]->CR2,LBDIE);
    // SETBIT(USARTS[u]->CR2,LBDL);
    ////////////////////control register 3 confg////////////
    CLRREG(USARTS[u]->CR3);
    SETBIT(USARTS[u]->CR3,DMAR);
    SETBIT(USARTS[u]->CR3,DMAT);
    // SETBIT(USARTS[u]->CR3,EIE);
    ////////////////////baud rate confg/////////////////////
    uint32_t freq =0;
    volatile uint32_t loc_usartdiv = 0;   
    volatile uint32_t loc_divfrac=0;
    volatile uint32_t loc_divMantissa=0;
    if(RCC_enuGetSysCLKFreq(&freq) !=RCC_OK) return USART_ERROR;

//     uint32_t shift = (loc_str->bus == APB1) ? 10U : 13U;   /* PPRE1 or PPRE2 */
// uint32_t ppre  = (RCC->CFGR >> shift) & 0x7U;          /* use your RCC register name */
// if (ppre >= 4U) freq >>= (ppre - 3U);

    loc_usartdiv=(freq*freq_multi)/(8* 2 * loc_str->baud_rate);
    loc_divfrac = round((loc_usartdiv%(10*freq_multi))/freq_multi);
    loc_divMantissa=(loc_usartdiv/freq_multi);
    SETMSK(USARTS[u]->BRR,DIV_Fraction,loc_divfrac);
    SETMSK(USARTS[u]->BRR,DIV_Mantissa,loc_divMantissa);
    // USARTS[u]->BRR = 1667;   /* correct only if PCLK1 = 16 MHz */

    USARTS[u]->BRR = (freq + loc_str->baud_rate / 2U) / loc_str->baud_rate;
    // ////////////gard time and prescaler register////////////
    // CLRREG(USARTS[u]->GTPR);
    // SETMSK(USARTS[u]->GTPR,PSC,PSC2);
    //////////////////////interrupt priority & enable //////
    NVIC_SetPriority(loc_str->uartxIrq,loc_str->priority);
    NVIC_EnableIRQ(loc_str->uartxIrq);
    /////////////////////FINAL STEP/////////////////////////
    SETBIT(USARTS[u]->CR1,UE);

  
    return USART_OK;
}


USART_enuErrCode_t USART_SendData(USARTS_enums u , uint8_t *Data )
{
    
    if((uint8_t) u > USART6) return USART_INVALIDPARAM;

    if(Data==NULL) return USART_NULLPTR;
    //////////////
    
    if (txPending[u]) return USART_BUSY;

    txData[u] = *Data;

    txPending[u] = 1;

    SETBIT(USARTS[u]->CR1,TXEIE);

    return USART_OK;
}
USART_enuErrCode_t USART_ReceiveData(USARTS_enums u , uint8_t *Data )
{
  if((uint8_t) u > USART6) return USART_INVALIDPARAM;

    if(Data==NULL) return USART_NULLPTR;
    //////////////
//    if(!(GETBIT(USARTS[u]->SR, RXNE)) ) return USART_ERROR;
  if(!rxReady[u]) return USART_BUSY;
   *Data=rxData[u];

   rxReady[u]=0;
  

   
    return USART_OK;
}
// ===================== usart send with dma =================
USART_enuErrCode_t USART_SendBufferDMA(USARTS_enums u , uint8_t *Data  , uint16_t length)
{
// ============== gaurd checks =========================
   if((uint8_t)u > USART2) return USART_INVALIDPARAM;
    if(Data == NULL) return USART_INVALIDPARAM;
    if(length > 65535) return USART_INVALIDPARAM;
  
  DMA_strCFG_t USART;
   if(u==USART1) {
       USART =DMA_strARR[DMA_REQ_USART1_TX];
   }
   else{
    
       USART=DMA_strARR[DMA_REQ_USART2_TX];
   }

   USART.prphAdd=USARTS[u]->USART_DR;
   USART.mem0Add=Data;
   USART.count=length;
   USART.pinc=0;
   USART.minc=1;

   if(DMA_Init(&USART)!=DMA_OK) return USART_FAILED;
    if(DMA_Transfer(&USART)!=DMA_OK) return USART_FAILED;



    return USART_OK;

   
   
}

// ====================== receive buffer with dma =============
USART_enuErrCode_t USART_ReceiveBufferDMA(USARTS_enums u , uint8_t * Data , uint16_t  length)
{
// ============== gaurd checks =========================

   if((uint8_t)u > USART2) return USART_INVALIDPARAM;
    if(Data == NULL) return USART_INVALIDPARAM;
    if(length > 65535) return USART_INVALIDPARAM;
  
  DMA_strCFG_t USART;
   if(u==USART1) {
       USART =DMA_strARR[DMA_REQ_USART1_RX];
   }
   else{
    
       USART=DMA_strARR[DMA_REQ_USART2_RX];
   }

   USART.prphAdd=USARTS[u]->USART_DR;
   USART.mem0Add=Data;
   USART.count=length;
   USART.pinc=0;
   USART.minc=1;

   if(DMA_Init(&USART)!=DMA_OK) return USART_FAILED;
    if(DMA_Transfer(&USART)!=DMA_OK) return USART_FAILED;



    return USART_OK;

   

}
/////////////////////////handlers for nvic//////////////////// 
static void USART_IRQ(USARTS_enums u)
{
    if(GETBIT(USARTS[u]->SR, TXE) && GETBIT(USARTS[u]->CR1, TXEIE))
    {
        SETREGV(USARTS[u]->USART_DR,txData[u]);
        CLRBIT(USARTS[u]->CR1,TXEIE);
        txPending[u]=0;


    }
    if (GETBIT(USARTS[u]->SR, RXNE) && GETBIT(USARTS[u]->SR, RXNE) ) {
        GETMSK(USARTS[u]->USART_DR,DR,rxData[u]);
        rxReady[u]=1;
           // reading DR clears RXNE
        
    }
}

void USART1_IRQHandler(void) { USART_IRQ(USART1); }
void USART2_IRQHandler(void) { USART_IRQ(USART2); }
void USART6_IRQHandler(void) { USART_IRQ(USART6); }