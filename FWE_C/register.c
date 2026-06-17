#include "header.h"

/*
** You are writing register access functions for a Wi-Fi chip
** memory-mapped at base address 0x40010000.
**
** Registers (offset from base):
**   0x00  CTRL     — control register
**   0x04  STATUS   — read-only status register  
**   0x08  TX_ADDR  — DMA TX buffer address
**   0x0C  TX_LEN   — DMA TX length
**   0x10  INT_MASK — interrupt mask register
**
** Implement:
**
** 1. Define the register block as a C struct with correct types
**
** 2. Write reg_read() and reg_write() — single 32-bit register access
**
** 3. Why must these registers be volatile?
**    What happens without volatile — give a specific compiler optimization example
**
** 4. Implement this — set TX_ADDR and TX_LEN, then set bit 0 of CTRL to start DMA:
**    void start_dma(uint32_t buf_addr, uint32_t len);
**
** 5. What is wrong with this:
**    while (!(REG_READ(STATUS) & STATUS_READY_BIT));
**    — and how do you fix it in production firmware?
*/

#define BASE_ADDR   ((volatile reg_block *)0x40010000u)

typedef struct
{
    volatile uint32_t ctrl_reg;
    volatile uint32_t status_reg;
    volatile uint32_t tx_addr;
    volatile uint32_t tx_len;
    volatile uint32_t int_mask;
}   reg_block;

uint32_t reg_read(reg_block *reg)
{
    if(reg == NULL)
        return 1;
    
    uint32_t ctrl,st,tx_add,tx_ln,int_msk;
    ctrl = reg->ctrl_reg;
    st  = reg->status_reg;
    tx_add = reg->tx_addr;
    tx_ln = reg->tx_len;
    int_msk = reg->int_mask;

    return 0;
}

void reg_write(volatile uint32_t *reg, uint32_t value)
{
    if(reg == NULL)
        return ;

    *reg = value;

    return ;
}

// if they wouldn't be declared as volatile, 
// then compiler may assume them normal variable and optimize it
// and cached them in cache memory or reg, 
// it may increase chances of infinite loop (if we are comparing value)

void start_dma(uint32_t buf_addr, uint32_t len)
{
    // given buff address and len
    // i have struct base addr
    // also each of them are reg (32 bit)
    // so they are aligned

    reg_block *reg = BASE_ADDR; // reg is no pointing to base addr , evnetually to ctrl_reg

    // buf addr along with len sitting on ram
    // want my wifi chip to transmit

    reg->tx_addr = buf_addr;
    reg->tx_len = len;
    reg->ctrl_reg = (1u<< 0);

    return ;


}


// with 5th one i think the same problem, what if we dont declare reg_read volatile, 
// cpuu wont ftch fresh value and we may have infinite loop here 