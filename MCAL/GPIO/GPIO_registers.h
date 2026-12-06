/*
 * GPIO_registers.h
 *
 *  Created on: Jun 28, 2026
 *      Author: tarek_sbih
 */

#ifndef GPIO_REGISTERS_H_
#define GPIO_REGISTERS_H_

#include "../SYSCTRL/SYSCTRL_config.h"

#define GPIOA_APB_BASE  0x40004000
#define GPIOA_AHB_BASE  0x40058000
#define GPIOB_APB_BASE  0x40005000
#define GPIOB_AHB_BASE  0x40059000
#define GPIOC_APB_BASE  0x40006000
#define GPIOC_AHB_BASE  0x4005A000
#define GPIOD_APB_BASE  0x40007000
#define GPIOD_AHB_BASE  0x4005B000
#define GPIOE_APB_BASE  0x40024000
#define GPIOE_AHB_BASE  0x4005C000
#define GPIOF_APB_BASE  0x40025000
#define GPIOF_AHB_BASE  0x4005D000

typedef struct
{
    u32 DATA[256];
    u32 DIR;
    u32 IS;
    u32 IBE;
    u32 IEV;
    u32 IM;
    u32 RIS;
    u32 MIS;
    u32 ICR;
    u32 AFSEL;

    u32 RESERVED[55];

    u32 DR2R;
    u32 DR4R;
    u32 DR8R;
    u32 ODR;
    u32 PUR;
    u32 PDR;
    u32 SLR;
    u32 DEN;
    u32 LOCK;
    u32 CR;
    u32 AMSEL;
    u32 PCTL;
    u32 ADCCTL;
    u32 DMACTL;

    u32 RESERVED_2[678];

    u32 PeriphID4;
    u32 PeriphID5;
    u32 PeriphID6;
    u32 PeriphID7;
    u32 PeriphID0;
    u32 PeriphID1;
    u32 PeriphID2;
    u32 PeriphID3;
    u32 PCellID0;
    u32 PCellID1;
    u32 PCellID2;
    u32 PCellID3;

}GPIO_RegDef_t;


/*==================================================================
 *      Resolve actual base address based on config
 *==================================================================*/
#if (GPIOA_BUS == AHB_BUS)
    #define GPIOA_BASE_ADDRESS   GPIOA_AHB_BASE
#else
    #define GPIOA_BASE_ADDRESS   GPIOA_APB_BASE
#endif

#if (GPIOB_BUS == AHB_BUS)
    #define GPIOB_BASE_ADDRESS   GPIOB_AHB_BASE
#else
    #define GPIOB_BASE_ADDRESS   GPIOB_APB_BASE
#endif

#if (GPIOC_BUS == AHB_BUS)
    #define GPIOC_BASE_ADDRESS   GPIOC_AHB_BASE
#else
    #define GPIOC_BASE_ADDRESS   GPIOC_APB_BASE
#endif

#if (GPIOD_BUS == AHB_BUS)
    #define GPIOD_BASE_ADDRESS   GPIOD_AHB_BASE
#else
    #define GPIOD_BASE_ADDRESS   GPIOD_APB_BASE
#endif

#if (GPIOE_BUS == AHB_BUS)
    #define GPIOE_BASE_ADDRESS   GPIOE_AHB_BASE
#else
    #define GPIOE_BASE_ADDRESS   GPIOE_APB_BASE
#endif

#if (GPIOF_BUS == AHB_BUS)
    #define GPIOF_BASE_ADDRESS   GPIOF_AHB_BASE
#else
    #define GPIOF_BASE_ADDRESS   GPIOF_APB_BASE
#endif


/*==================================================================
 *                  GPIO Peripheral Pointers
 *==================================================================*/
#define GPIOA   ((volatile GPIO_RegDef_t*)GPIOA_BASE_ADDRESS)
#define GPIOB   ((volatile GPIO_RegDef_t*)GPIOB_BASE_ADDRESS)
#define GPIOC   ((volatile GPIO_RegDef_t*)GPIOC_BASE_ADDRESS)
#define GPIOD   ((volatile GPIO_RegDef_t*)GPIOD_BASE_ADDRESS)
#define GPIOE   ((volatile GPIO_RegDef_t*)GPIOE_BASE_ADDRESS)
#define GPIOF   ((volatile GPIO_RegDef_t*)GPIOF_BASE_ADDRESS)



#endif /* GPIO_REGISTERS_H_ */
