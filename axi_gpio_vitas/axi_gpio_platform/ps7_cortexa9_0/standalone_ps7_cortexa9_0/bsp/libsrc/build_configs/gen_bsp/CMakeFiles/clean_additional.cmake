# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  "G:\\Xilinx\\Vivado\\2023.2\\projects\\ECE_520_Lab2_AXI_GPIO\\axi_gpio_vitas\\axi_gpio_platform\\ps7_cortexa9_0\\standalone_ps7_cortexa9_0\\bsp\\include\\sleep.h"
  "G:\\Xilinx\\Vivado\\2023.2\\projects\\ECE_520_Lab2_AXI_GPIO\\axi_gpio_vitas\\axi_gpio_platform\\ps7_cortexa9_0\\standalone_ps7_cortexa9_0\\bsp\\include\\xiltimer.h"
  "G:\\Xilinx\\Vivado\\2023.2\\projects\\ECE_520_Lab2_AXI_GPIO\\axi_gpio_vitas\\axi_gpio_platform\\ps7_cortexa9_0\\standalone_ps7_cortexa9_0\\bsp\\include\\xtimer_config.h"
  "G:\\Xilinx\\Vivado\\2023.2\\projects\\ECE_520_Lab2_AXI_GPIO\\axi_gpio_vitas\\axi_gpio_platform\\ps7_cortexa9_0\\standalone_ps7_cortexa9_0\\bsp\\lib\\libxiltimer.a"
  )
endif()
