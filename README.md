# BARE_METAL_UART_TXRX
This file implements a UART driver for the STM32F411 microcontroller. It provides functions to configure USART2 for both transmission and reception using GPIO pins PA2 (TX) and PA3 (RX). The driver also includes utility functions for sending and receiving data over UART and supports integration with printf() through _io_putchar() redirection.
