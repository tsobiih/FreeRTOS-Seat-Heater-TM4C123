/*
 * ADC_interface.h
 *
 *  Created on: Aug 26, 2026
 *      Author: tarek_sobih
 */

#ifndef ADC_INTERFACE_H_
#define ADC_INTERFACE_H_

#define ADC_NONE 255

typedef enum
{
    SS0, // 8 readings
    SS1, // 4 readings
    SS2,
    SS3  // 1 reading
}SS_SELECT;


void ADC0_voidInit(SS_SELECT Copy_uddSequencer,u8 *Copy_u8ArrChannels, u8 Copy_u8NumOfChannels );
void ADC1_voidInit(SS_SELECT Copy_uddSequencer,u8 *Copy_u8ArrChannels, u8 Copy_u8NumOfChannels );
void ADC0_voidStartConversionAndRead(SS_SELECT Copy_uddSequencer, u16 *Copy_pu16Buffer, u8 Copy_u8NumOfChannels);
void ADC1_voidStartConversionAndRead(SS_SELECT Copy_uddSequencer, u16 *Copy_pu16Buffer, u8 Copy_u8NumOfChannels);
//void ADC0_voidSetSequencerInputs(SS_SELECT Copy_uddSequencer,u8 *Copy_u8ArrChannels, u8 Copy_u8NumOfChannels );
//void ADC1_voidSetSequencerInputs(SS_SELECT Copy_uddSequencer,u8 *Copy_u8ArrChannels, u8 Copy_u8NumOfChannels );

#endif
