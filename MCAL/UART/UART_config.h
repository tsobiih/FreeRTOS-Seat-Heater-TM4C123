/*
 * UART_config.h
 *
 *  Created on: Jul 26, 2026
 *      Author: tarek_sobih
 */

#ifndef UART_CONFIG_H_
#define UART_CONFIG_H_

#include "../SYSCTRL/SYSCTRL_config.h"

#if CLK_DIV == CLK_80MHz
#define Sys_CLK 80000000
#elif CLK_DIV == CLK_16MHz
#define Sys_CLK 16000000
#elif CLK_DIV == CLK_10MHz
#define Sys_CLK 10000000
#endif

#define _9600     9600
#define _115200   115200

#define BaudRate  _115200




#endif /* UART_CONFIG_H_ */
