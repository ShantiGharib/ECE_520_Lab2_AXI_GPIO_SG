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
    XGpio gpio_LEDs, gpio_RGB_LED, gpio_switches;
    int status_LEDs;
    int status_RGB_LED; //bit 0 = RED, bit 1 = Green, bit 2 = BLUE
    int status_switches;
    volatile int delay;

    init_platform();

    xil_printf("Hello World\n\r");

    status_LEDs = XGpio_Initialize(&gpio_LEDs, XPAR_AXI_GPIO_0_BASEADDR);
    status_RGB_LED = XGpio_Initialize(&gpio_RGB_LED, XPAR_AXI_GPIO_1_BASEADDR);
    status_switches = XGpio_Initialize(&gpio_switches, XPAR_AXI_GPIO_2_BASEADDR);
    if (status_LEDs != XST_SUCCESS && status_RGB_LED != XST_SUCCESS && status_switches != XST_SUCCESS)
    {
        xil_printf("GPIO Initialization Failed.\r\n");
        return XST_FAILURE;
    }

    xil_printf("GPIO has successfully initialized.\r\n");
    
    //Refer to xgpio.c for function implementation
    XGpio_SetDataDirection(&gpio_LEDs, 1, 0x00); //outputs
    XGpio_SetDataDirection(&gpio_RGB_LED, 1, 0x00); //output
    XGpio_SetDataDirection(&gpio_switches, 1, ~0x00); //inputs
    uint8_t last_written_LED_state = 0;
    while (TRUE)
    {
        uint8_t switches_state = (uint8_t)(XGpio_DiscreteRead(&gpio_switches, 1) & 0x0F);

        switch (switches_state)
        {
            case 0x01:
            {
                //LED0 = 1, RGB LED = RED(LSB)
                XGpio_DiscreteWrite(&gpio_LEDs   , 1, 0x01);
                last_written_LED_state = 0x01;
                XGpio_DiscreteWrite(&gpio_RGB_LED, 1, 0x01);
                xil_printf("LED0 high, RGB RED high, All-else low\r\n");
                break;
            }

            case 0x02:
            {
                //LED1 = 1, RGB LED = Green(bit1)
                XGpio_DiscreteWrite(&gpio_LEDs   , 1, 0x02);
                last_written_LED_state = 0x02;
                XGpio_DiscreteWrite(&gpio_RGB_LED, 1, 0x02);
                xil_printf("LED1 high, RGB Green high, All-else low\r\n");
                break;
            }

            case 0x04:
            {
                //LED2 = 1, RGB LED = Blue(bit2)
                XGpio_DiscreteWrite(&gpio_LEDs   , 1, 0x04);
                last_written_LED_state = 0x04;
                XGpio_DiscreteWrite(&gpio_RGB_LED, 1, 0x04);
                xil_printf("LED2 high, RGB Blue high, All-else low\r\n");
                break;
            }
            
            case 0x08:
            {
                //LED3 = 1, RGB LED = White(bit0 + bit1 + bit2)
                XGpio_DiscreteWrite(&gpio_LEDs   , 1, 0x08);
                last_written_LED_state = 0x08;
                XGpio_DiscreteWrite(&gpio_RGB_LED, 1, 0x07);
                xil_printf("LED3 high, RGB Red,Green,&Blue high, All-else low\r\n");
                break;
            }
            
            case 0x03:
            {
                //Binary Counter, no RGB
                if (last_written_LED_state == 0x0F)
                {
                    XGpio_DiscreteWrite(&gpio_LEDs, 1, 0x00);
                    last_written_LED_state = 0x00;
                }
                else {
                    XGpio_DiscreteWrite(&gpio_LEDs, 1, last_written_LED_state + 1);
                    ++last_written_LED_state;
                }
                XGpio_DiscreteWrite(&gpio_RGB_LED, 1, 0x00);
                xil_printf("Binary Counter Progression, All-else low\r\n");
                break;
            }

            case 0x0C:
            {
                //Ring Counter, no RGB

                //m(0),1,n(0) m >= 0, n >= 0
                //m(0),1,n(0) - 1 = (m+1)(0)n(1)
                //m(0),1,n(0) & (m+1)(0)n(1) = m(0)(1&0)n(0)
                //=(m+n+1)(0)
                if ((last_written_LED_state & (last_written_LED_state - 1)) != 0 || last_written_LED_state == 0x01)
                {
                    //set to 0b1000 or 0x08
                    XGpio_DiscreteWrite(&gpio_LEDs, 1, 0x08);
                    last_written_LED_state = 0x08;
                }
                else
                {
                    //right shift current value by 1
                    XGpio_DiscreteWrite(&gpio_LEDs, 1, last_written_LED_state >> 1);
                    last_written_LED_state >>= 1;
                }
                XGpio_DiscreteWrite(&gpio_RGB_LED, 1, 0x00);
                xil_printf("Ring Counter Progression, All-else low\r\n");
                break;
            }

            default:
            {
                //LEDs off, RGB off
                XGpio_DiscreteWrite(&gpio_LEDs   , 1, 0x00);
                last_written_LED_state = 0;
                
                XGpio_DiscreteWrite(&gpio_RGB_LED, 1, 0x00);
                break;
            }
        }
        //small delay
        for (delay = 0; delay < LED_DELAY; ++delay);
    }

    return 0;
}
