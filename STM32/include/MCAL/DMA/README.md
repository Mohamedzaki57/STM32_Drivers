# DMA Prephiral

## 1. Overview
 Direct memory access (DMA) is used to provide high-speed data transfer , without CPU action ,this keep CPU resources free for other operation , but it's use the `interrupts but not like` the ~~others~~ perphiral like usart it make **interrupt** after the transfer complete only 

---

 ## 2. Features 
 - 8 Streams 
 - for each stream 8 channel 
 - FIFO
 - dir: memory to prephiral &  prephiral to memory & memory to memory 
 - Interrupts 

 --- 

 ## 3. Files
 | File | Description | progress |
 |---|---|---|
 | DMA.h | Public APIs | good |
 | DMA.c | Implementation | good |
 | DMA_PRIV.h | Private defintions | good |
 | DMA_CFG.h | Configration | good |

---

 ## 4. APIs

 ### DMA_Init()
 Initializas the DMA peripheral 
 
 ### DMA_Transfer()
 make the functionality of the transfering

---

 ## 5. Configuration 
 - DMA
 - Stream
 - Channel 
 - Addresses 
 - NVIC IRQ

---
## 6. Usage Example 
```c
DMA_strCFG_t myDMA={
    .ch=channel2
    .stream=stream3
}
```

# 8. References
[STM32 Documentation](https://www.st.com/)