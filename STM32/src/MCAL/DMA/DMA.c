#include "./MCAL/DMA/DMA.h"
#include "./MCAL/DMA/DMA_CFG.h"
#include "./MCAL/DMA/DMA_PRIV.h"
#include "./BIT_MATH.h"

static const uint8_t DMA_flagShift[4] = {0, 6, 16, 22};
static DMA_strState_t DMA_state[2][8];
DMA_enuErrCode_t DMA_enuInit(DMA_strCFG_t *cpy_CFG)
{

  ///////////////gaurd /checks /////////////////
  if (!cpy_CFG)
    return DMA_nullptr;

  if((uint8_t)cpy_CFG->DMA >DMA2) return DMA_invalidparam;
  if((uint8_t)cpy_CFG->stream > DMA_Stream7) return DMA_invalidparam;
  if((uint8_t)cpy_CFG->ch >DMA_CH7) return DMA_ERROR;
  //////////////////rcc config/////////////////
  if (RCC_enuPeripheralCLK(cpy_CFG->DMAprph, CLK_ON, AHB1) != RCC_OK)
    return DMA_ERROR;

  //////////////////HELPERS////////////////////
  // volatile  DMA_strREGs *const DMA =&DMAx[cpy_CFG->DMA];
  volatile DMA_strStreams *Sx = DMAx[cpy_CFG->DMA]->S[cpy_CFG->stream];

  ////////////////DMA_SxCR CFG/////////////////

  ///////check if the dma enabled return ////
  // if (GETBIT(Sx->DMA_SxCR, EN))
  //   return DMA_busy;
  ///////
  CLRREG(Sx->DMA_SxCR); //////clear the reg
  SETMSK(Sx->DMA_SxCR, CHSEL, cpy_CFG->ch);

  // SETMSK(loc_SxCR, CT, cpy_CFG->mem);
  SETMSK(Sx->DMA_SxCR, PL, cpy_CFG->priority);
  SETMSK(Sx->DMA_SxCR, MSIZE, cpy_CFG->memDSize);
  SETMSK(Sx->DMA_SxCR, PSIZE, cpy_CFG->prphDSize);
  SETMSK(Sx->DMA_SxCR, DIR, cpy_CFG->dataDir);

  if (cpy_CFG->minc)
    SETBIT(Sx->DMA_SxCR, MINC);
  if (cpy_CFG->pinc)
    SETBIT(Sx->DMA_SxCR, PINC);
  if(cpy_CFG->mbrst)
  SETMSK(Sx->DMA_SxCR, MBURST, cpy_CFG->memBrst);
  if(cpy_CFG->pbrst)
  SETMSK(Sx->DMA_SxCR, PBURST, cpy_CFG->prphBrst);
  
  // ================= here i wanna to clear all inturrupt flags ============

  if (cpy_CFG->stream >= HIFCR_s)
    SETMSK(DMAx[cpy_CFG->DMA]->DMA_HIFCR, DMA_flagShift[(cpy_CFG->stream % HIFCR_s)], IFCR_MSK);
  else
    SETMSK(DMAx[cpy_CFG->DMA]->DMA_LIFCR, DMA_flagShift[(cpy_CFG->stream)], IFCR_MSK);

  SETBIT(Sx->DMA_SxCR, TCIE);
  // SETBIT(Sx->DMA_SxCR, TEIE);
  // =============== enable the nvic prephiral ====================

  NVIC_EnableIRQ(cpy_CFG->streamIRQ);
  // ======================= final step to enable it but i didn't need it befor the transfer =============
  // SETBIT(Sx->DMA_SxCR, EN);

  return DMA_OK;
}


DMA_enuErrCode_t DMA_enuStartTransfer(DMA_strCFG_t *cpy_CFG)
{

  //======== gaurd checks ==============
  if (cpy_CFG == NULL)
    return DMA_nullptr;
  if(cpy_CFG->DMA > DMA2) return DMA_invalidparam;
  if(cpy_CFG->stream > DMA_Stream7) return DMA_invalidparam;
  if(cpy_CFG->count> 65535U) return DMA_invalidparam;

  // ============= mem ,preph addresses , lenght ================
  volatile DMA_strStreams *Sx = DMAx[cpy_CFG->DMA]->S[cpy_CFG->stream];
    if (GETBIT(Sx->DMA_SxCR, EN))
    return DMA_busy;
  if (cpy_CFG->mem)
    SETREGV(Sx->DMA_SxM1AR, cpy_CFG->mem1Add);
    
  SETREGV(Sx->DMA_SxM0AR, cpy_CFG->mem0Add);

    SETREGV(Sx->DMA_SxPAR, cpy_CFG->prphAdd);

  SETREGV(Sx->DMA_SxNDTR, cpy_CFG->count);

  SETBIT(Sx->DMA_SxCR, EN);

  return DMA_OK;
}


static void DMA_IRQHandler(DMA_enuDMAs d,DMA_enuStreams_t u){

  // ============= gaurd checks ==========================
  if((uint8_t)u>DMA_Stream7 || (uint8_t ) d>DMA2) return ;

  // ============== state (callback & event) ==============
  DMA_strState_t *st=&DMA_state[d][u];

   if((uint8_t)u >=HIFCR_s)
    SETMSK(DMAx[d]->DMA_HIFCR,DMA_flagShift[(uint8_t)u %HIFCR_s],IFCR_MSK);
  else
         SETMSK(DMAx[d]->DMA_LIFCR,DMA_flagShift[(uint8_t)u],IFCR_MSK);

  st->event=DMA_EVENT_IDLE;
  if(st->callbck!=NULL)
     {st->callbck(st->event);}

     

 

}



void DMA1_Stream0_IRQHandler (void) {DMA_IRQHandler(DMA1,DMA_Stream0 );}                             
void DMA1_Stream1_IRQHandler (void) {DMA_IRQHandler(DMA1,DMA_Stream1 );}                              
void DMA1_Stream2_IRQHandler (void) {DMA_IRQHandler(DMA1,DMA_Stream2 );}                              
void DMA1_Stream3_IRQHandler (void) {DMA_IRQHandler(DMA1,DMA_Stream3);}                              
void DMA1_Stream4_IRQHandler (void) {DMA_IRQHandler(DMA1,DMA_Stream4);}                              
void DMA1_Stream5_IRQHandler (void) {DMA_IRQHandler(DMA1,DMA_Stream5 );}                              
void DMA1_Stream6_IRQHandler (void) {DMA_IRQHandler(DMA1,DMA_Stream6 );}
void DMA1_Stream7_IRQHandler (void) {DMA_IRQHandler(DMA1,DMA_Stream7 );}
void DMA2_Stream0_IRQHandler (void) {DMA_IRQHandler(DMA2,DMA_Stream0);}                             
void DMA2_Stream1_IRQHandler (void) {DMA_IRQHandler(DMA2,DMA_Stream1);}                              
void DMA2_Stream2_IRQHandler (void) {DMA_IRQHandler(DMA2,DMA_Stream2);}                              
void DMA2_Stream3_IRQHandler (void) {DMA_IRQHandler(DMA2,DMA_Stream3 );}                              
void DMA2_Stream4_IRQHandler (void) {DMA_IRQHandler(DMA2,DMA_Stream4);}                              
void DMA2_Stream5_IRQHandler (void) {DMA_IRQHandler(DMA2,DMA_Stream5 );}                              
void DMA2_Stream6_IRQHandler (void) {DMA_IRQHandler(DMA2,DMA_Stream6);}
void DMA2_Stream7_IRQHandler (void) {DMA_IRQHandler(DMA2,DMA_Stream7 );}