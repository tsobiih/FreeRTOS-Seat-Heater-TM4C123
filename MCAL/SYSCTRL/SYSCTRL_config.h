/*
 * SYSCTRL_config.h
 *
 *  Created on: Jun 28, 2026
 *      Author: tarek_sobih
 */

#ifndef SYSCTRL_CONFIG_H_
#define SYSCTRL_CONFIG_H_

//------------------GPIO Buses------------------
#define APB_BUS     0
#define AHB_BUS     1

#define GPIOA_BUS    APB_BUS
#define GPIOB_BUS    APB_BUS
#define GPIOC_BUS    APB_BUS
#define GPIOD_BUS    APB_BUS
#define GPIOE_BUS    APB_BUS
#define GPIOF_BUS    APB_BUS


//-----------------System Clock---------------------
#define CLOCK_SOURCE_MOSC            0
#define CLOCK_SOURCE_PIOSC           1
#define CLOCK_SOURCE_PIOSC_OVER_4    2
#define CLOCK_SOURCE_LFIOSC          3
#define CLOCK_SOURCE_PLL             4

#define SYSTEM_CLOCK_SOURCE   CLOCK_SOURCE_PLL

// --------------------sys div clk------------------

#define CLK_80MHz   4
#define CLK_10MHz   39
#define CLK_16MHz   24

#define CLK_DIV     CLK_16MHz


#endif /* SYSCTRL_CONFIG_H_ */
