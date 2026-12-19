# ECE_520_Lab2_AXI_GPIO_SG

# Overview
    This lab is about building a Zynq-7000 block design in Vivado that uses AXI GPIO IP cores to let the processing system (PS) read switches and drive LEDs over AXI.
    The board chosen in my specific implementation is the Zybo Z7-20. No custom HDL was written; the design is assembled entirely from Xilinx IP in the Vivado IP Integrator.
# Design Summary
    The design is a single block design with the following IP blocks:
    - processing_system7_0 (ZYNQ7 Processing System): the ARM processing system. It exposes the DDR and FIXED_IO external interfaces, the M_AXI_GP0 master port, the FCLK_CLK0 clock, and the FCLK_RESET0_N reset. FCLK_CLK0 is fed back into M_AXI_GP0_ACLK.
    - rst_ps7_0_50M (Processor System Reset): takes FCLK_RESET0_N on ext_reset_in and the PS clock on slowest_sync_clk. It generates interconnect_aresetn for the interconnect and peripheral_aresetn for the AXI GPIO blocks.
    - ps7_0_axi_periph (AXI Interconnect): connects the PS master port M_AXI_GP0 to S00_AXI. It has three master ports (M00_AXI, M01_AXI, M02_AXI), one per AXI GPIO.
    - axi_gpio_0: its GPIO port is exported as the external port leds_4bits (four LEDs).
    - axi_gpio_1: its GPIO port is exported as the external port rgb_led (the RGB LED).
    - axi_gpio_2: its GPIO port is exported as the external port sws_4bits (four slide switches).
    Data path: the PS issues AXI reads and writes on M_AXI_GP0, the AXI Interconnect routes each transaction by address to one of the three AXI GPIO slave interfaces (S_AXI), and each AXI GPIO drives or samples its external GPIO pins.
# Verification and Results
    The design was verified by writing a simple C program in Xilinx Vitis that toggles LED0 to LED3 on the Zybo z7-20 board, printing each performed operation. 
    The functionality of this program was extended to using the onboard switches to control which LEDs illuminate extending to the onboard RGB LEDs, 
    for example when SW0, SW1, SW2, SW3 = [1, 1, 0, 0], the RGB LED is off, and the normal LEDs perform a Binary Counter.
# Known Issues or Limitations
    --empty
# References
    - Zybo Z7 Reference Manual (Digilent)
    - AXI GPIO Product Guide (PG144), Xilinx/AMD
    - Zynq-7000 SoC Technical Reference Manual (UG585)
