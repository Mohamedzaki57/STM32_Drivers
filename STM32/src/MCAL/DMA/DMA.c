#include "./MCAL/DMA/DMA.h"
#include "./MCAL/DMA/DMA_CFG.h"
#include "./MCAL/DMA/DMA_PRIV.h"
#include "./BIT_MATH.h"

DMA_enuErrCode_t DMA_enuInit(DMA_strCFG_t *cpy_CFG)
{

  if (!cpy_CFG)
    return DMA_NULLPTR;
  //////////////////rcc config/////////////////
  if (RCC_enuPeripheralCLK(cpy_CFG->DMAprph, CLK_ON, cpy_CFG->DMAbus) != RCC_OK)
    return DMA_ERROR;

  //////////////////HELPERS////////////////////
  uint32_t loc_streamOffst = cpy_CFG->stream * REGDIFF;
  ////////////////DMA_SxCR CFG/////////////////
  uint32_t loc_SxCR = DMAx[cpy_CFG->DMA]->DMA_SxCR + loc_streamOffst;
  CLRREG(loc_SxCR);
  SETMSK(loc_SxCR, CHSEL, cpy_CFG->ch);
  SETMSK(loc_SxCR, MBURST, cpy_CFG->memBrst);
  SETMSK(loc_SxCR, PBURST, cpy_CFG->prphBrst);
  // SETMSK(loc_SxCR, CT, cpy_CFG->mem);
  SETMSK(loc_SxCR, PL, cpy_CFG->priority);
  SETMSK(loc_SxCR, MSIZE, cpy_CFG->memDSize);
  SETMSK(loc_SxCR, PSIZE, cpy_CFG->prphDSize);
  SETBIT(loc_SxCR, MINC);
  SETMSK(loc_SxCR, DIR, cpy_CFG->dataDir);
  /////interrupt//////
  uint32_t loc_HIFCR = DMAx[cpy_CFG->DMA]->DMA_HIFCR + loc_streamOffst;
  uint32_t loc_LIFCR = DMAx[cpy_CFG->DMA]->DMA_LIFCR + loc_streamOffst;
  if (cpy_CFG->stream >= HIFCR_s)
    SETMSK(loc_HIFCR, (cpy_CFG->stream - HIFCR_s), IFCR_MSK);
  else
    SETMSK(loc_LIFCR, (cpy_CFG->stream), IFCR_MSK);

  // SETBIT(loc_SxCR, TCIE);
  // SETBIT(loc_SxCR, TEIE);
  // SETBIT(loc_SxCR, DMEIE);
  ///////////////////////addresses////////////////////////////////
  uint32_t loc_SxM1AR = DMAx[cpy_CFG->DMA]->DMA_SxM1AR + loc_streamOffst;
  uint32_t loc_SxM0AR = DMAx[cpy_CFG->DMA]->DMA_SxM0AR + loc_streamOffst;
  uint32_t loc_SxPAR  = DMAx[cpy_CFG->DMA]->DMA_SxPAR  + loc_streamOffst;

  if (cpy_CFG->mem)
    SETREGV(loc_SxM1AR, cpy_CFG->mem1Add);
  SETREGV(loc_SxM0AR, cpy_CFG->mem0Add);
  SETREGV(loc_SxPAR, cpy_CFG->prphAdd);
  ///////////////////////////final step///////////////////////////
  SETBIT(loc_SxCR, EN);

  return DMA_OK;
}

DMA_enuErrCode_t DMA_enuStartTransfer(DMA_enuWidth width,uint16_t lenght){


  if(width >= DMA_overWidth) return DMA_INVALIDPARAM;
  if(lenght <0) return DMA_INVALIDPARAM;
 

}

