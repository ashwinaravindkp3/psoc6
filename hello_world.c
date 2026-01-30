/******************************************************************************
* File Name:   main.c
*
* Description: "Hello World" using the cy_retarget_io library.
* redirects printf() to the KitProg3 UART.
*
*******************************************************************************/

#include "cy_pdl.h"
#include "cybsp.h"
#include "cy_retarget_io.h"
#include <stdio.h>

/*******************************************************************************
* Function Name: main
*******************************************************************************/
int main(void)
{
    cy_rslt_t result;

    /* 1. Initialize the Board Support Package (BSP) 
     * This configures system clocks and power.
     */
    result = cybsp_init();
    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0); // Halt on error
    }

    /* 2. Enable Global Interrupts 
     * UART requires interrupts for efficient operation 
     */
    __enable_irq();

    /* 3. Initialize Retarget IO
     * This configures the SCB (UART) hardware and routes the standard 
     * I/O streams (stdin/stdout) to the UART pins defined in the BSP.
     *
     * CYBSP_DEBUG_UART_TX and RX are defined in cybsp_types.h
     * CY_RETARGET_IO_BAUDRATE is usually 115200.
     */
    result = cy_retarget_io_init(CYBSP_DEBUG_UART_TX, CYBSP_DEBUG_UART_RX, 
                                 CY_RETARGET_IO_BAUDRATE);

    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0); // Halt on error
    }

    /* 4. Clear Screen (Optional ANSI escape sequence) */
    printf("\x1b[2J\x1b[;H");

    /* 5. Print Hello World */
    printf("***********************************************************\r\n");
    printf("Hello World! (PSoC 6 + Retarget IO)\r\n");
    printf("Standard I/O is now redirected to UART.\r\n");
    printf("***********************************************************\r\n\n");

    for (;;)
    {
        /* Just keep printing a counter every second */
        static int counter = 0;
        printf("Count: %d\r\n", counter++);
        
        /* Blocking delay (SysLib) */
        Cy_SysLib_Delay(1000);
    }
}
