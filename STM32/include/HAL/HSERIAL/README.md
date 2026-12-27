# HSerial Driver

## 1.Overview 
HSerial driver is an HAL driver to link the APP layer with the MCAL layer communication protocols  If I wanted to send anything by any communication protocol like USART or SPI or I2C, I will call the function of each serial. Then each serial will detect the communication protocol that I choose then call it and give me the request ,

## 2. Features 
- intialization for USART , SPI , I2C 
- Send data with any length that you choose 

## 3. Files
| File | Description |
|---|---|
| HSerial.h | Puplic APIs|

## 4. APIs
```c
void UART_Init(void)
{
    // Initialize UART
}
```
```c

```

**Bold text**

*Italic text*
*italic font*
***
---
1. djkf
2. fj
3. dj

~~Deleted text~~
~~delete this~~

`inline code`
--- 