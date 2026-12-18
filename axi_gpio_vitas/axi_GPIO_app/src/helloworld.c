/******************************************************************************
* Copyright (C) 2023 Advanced Micro Devices, Inc. All Rights Reserved.
* SPDX-License-Identifier: MIT
******************************************************************************/
/*
 * helloworld.c: simple test application
 *
 * This application configures UART 16550 to baud rate 9600.
 * PS7 UART (Zynq) is not initialized by this application, since
 * bootrom/bsp configures it to baud rate 115200
 *
 * ------------------------------------------------
 * | UART TYPE   BAUD RATE                        |
 * ------------------------------------------------
 *   uartns550   9600
 *   uartlite    Configurable only in HW design
 *   ps7_uart    115200 (configured by bootrom/bsp)
 */

#include <stdio.h>
#include "platform.h"
#include "xil_printf.h"
#include <xil_types.h>
#include <xparameters.h>
#include <xgpio.h>
#include <xstatus.h>

#define LED_DELAY (100000000)
int main()
{
    XGpio gpio;
    int status;
    volatile int delay;

    init_platform();

    xil_printf("Hello World\n\r");

    status = XGpio_Initialize(&gpio, XPAR_AXI_GPIO_0_BASEADDR);
    if (status != XST_SUCCESS)
    {
        xil_printf("GPIO Initialization Failed.\r\n");
        return XST_FAILURE;
    }

    xil_printf("GPIO has successfully initialized.\r\n");
    
    //Refer to xgpio.c for function implementation
    XGpio_SetDataDirection(&gpio, 1, 0x00);

    while (TRUE)
    {
        //Set LED to 1
        XGpio_DiscreteWrite(&gpio, 1, 0x0F);
        xil_printf("LED high\r\n");

        //small delay
        for (delay = 0; delay < LED_DELAY; ++delay);

        //Set LED to 0
        XGpio_DiscreteClear(&gpio, 1, 0x0F);
        xil_printf("LED low\r\n");

        //small delay
        for (delay = 0; delay < LED_DELAY; ++delay);
    }

    return 0;
}
