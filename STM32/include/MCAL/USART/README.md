# USART peripheral

## 1. Overview

The Universal synchronous asynchronous receiver transmitter (USART) offers **full-duplex** NRZ standard ,we can use it with a clock (synchronous) or not (asynchronous) ,it's supports **LIN** , Smartcard , IrDA ; high speed with DMA 

---
## 2. Main Features
- oversampling 16 & 8
- Fractional baud rate generator 
- Programmable data word length
- Configurable stop bits support 1,2
- LIN Break send and detection
- Single-wire half-duplex 
- Configurable multibuffer communication using DMA

---
## 3. Files
| File | Description | Progress|
|---|---|---|
| USART.h | Publicc APIs | good |
| USART.c | Implementation | good |
| USART_PRIV.h | Private definition | good |

---
## 4. Functions 

### 1. USART_Init()
what will we do 
#### CR1
- over8 bin oversampling 
- **M** word length

### 2. USART_SendData()

### 3. USART_ReceiveData()

### 4. USART_SendBufferDMA()

### 5. USART_ReceiveBufferDMA()

