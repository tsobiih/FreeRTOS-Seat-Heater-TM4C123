/*
 * ADC_program.c
 *
 *  Created on: Aug 26, 2026
 *      Author: tarek_sobih
 */

#include "STD_TYPES1.h"
#include "BIT_MATH.h"

#include "ADC_config.h"
#include "ADC_interface.h"
#include "ADC_registers.h"
#include "ADC_private.h"

/**
 * @brief  Initializes ADC0 with a specific sample sequencer and assigns input channels.
 *         The function configures the ADC for Processor Trigger by default, sets the
 *         END and IE (Interrupt Enable) bits for the last channel in the sequence
 *         to support Polling via the ADCRIS register, and finally enables the sequencer.
 *
 * @param[in] Copy_uddSequencer    Selects the Sample Sequencer to configure (e.g., SS0, SS1, SS2, SS3).
 * @param[in] Copy_u8ArrChannels   Pointer to an array containing the analog channel numbers (AINx) to be sampled.
 * @param[in] Copy_u8NumOfChannels The total number of channels to be sampled in this sequence.
 *
 * @note   Ensure that the number of channels does not exceed the maximum capacity of the selected sequencer
 *         (SS0: 8 channels, SS1/SS2: 4 channels, SS3: 1 channel).
 *
 * @return void
 */
void ADC0_voidInit(SS_SELECT Copy_uddSequencer, u8 *Copy_u8ArrChannels, u8 Copy_u8NumOfChannels)
{
    // disable sequencer
    ADC0->ADCACTSS &= ~(1 << Copy_uddSequencer);

    // it is set to processor trigger by default (ADCEMUX)

    u8 i;
    switch(Copy_uddSequencer) {
        case SS0:
            for (i = 0; i < Copy_u8NumOfChannels; ++i) {
                ADC0->ADCSSMUX0 &= ~(15 << i*4);
                ADC0->ADCSSMUX0 |= (Copy_u8ArrChannels[i] << i*4);
            }
            ADC0->ADCSSCTL0 |= (1 << (((Copy_u8NumOfChannels-1)*4)+1)); // Set END bit
            ADC0->ADCSSCTL0 |= (1 << (((Copy_u8NumOfChannels-1)*4)+2)); // Set IE bit
            break;
        case SS1:
            for (i = 0; i < Copy_u8NumOfChannels; ++i) {
                ADC0->ADCSSMUX1 &= ~(15 << i*4);
                ADC0->ADCSSMUX1 |= (Copy_u8ArrChannels[i] << i*4);
            }
            ADC0->ADCSSCTL1 |= (1 << (((Copy_u8NumOfChannels-1)*4)+1));
            ADC0->ADCSSCTL1 |= (1 << (((Copy_u8NumOfChannels-1)*4)+2));
            break;
        case SS2:
            for (i = 0; i < Copy_u8NumOfChannels; ++i) {
                ADC0->ADCSSMUX2 &= ~(15 << i*4);
                ADC0->ADCSSMUX2 |= (Copy_u8ArrChannels[i] << i*4);
            }
            ADC0->ADCSSCTL2 |= (1 << (((Copy_u8NumOfChannels-1)*4)+1));
            ADC0->ADCSSCTL2 |= (1 << (((Copy_u8NumOfChannels-1)*4)+2));
            break;
        case SS3:
            for (i = 0; i < Copy_u8NumOfChannels; ++i) {
                ADC0->ADCSSMUX3 &= ~(15 << i*4);
                ADC0->ADCSSMUX3 |= (Copy_u8ArrChannels[i] << i*4);
            }
            ADC0->ADCSSCTL3 |= (1 << (((Copy_u8NumOfChannels-1)*4)+1));
            ADC0->ADCSSCTL3 |= (1 << (((Copy_u8NumOfChannels-1)*4)+2));
            break;
        default:
            break;
    }
    // Enable sequencer after configuration
    ADC0->ADCACTSS |= (1 << Copy_uddSequencer);
}


/**
 * @brief  Initializes ADC1 with a specific sample sequencer and assigns input channels.
 *         The function configures the ADC for Processor Trigger by default, sets the
 *         END and IE (Interrupt Enable) bits for the last channel in the sequence
 *         to support Polling via the ADCRIS register, and finally enables the sequencer.
 *
 * @param[in] Copy_uddSequencer    Selects the Sample Sequencer to configure (e.g., SS0, SS1, SS2, SS3).
 * @param[in] Copy_u8ArrChannels   Pointer to an array containing the analog channel numbers (AINx) to be sampled.
 * @param[in] Copy_u8NumOfChannels The total number of channels to be sampled in this sequence.
 *
 * @note   Ensure that the number of channels does not exceed the maximum capacity of the selected sequencer
 *         (SS0: 8 channels, SS1/SS2: 4 channels, SS3: 1 channel).
 *
 * @return void
 */
void ADC1_voidInit(SS_SELECT Copy_uddSequencer, u8 *Copy_u8ArrChannels, u8 Copy_u8NumOfChannels)
{
    // disable sequencer
    ADC1->ADCACTSS &= ~(1 << Copy_uddSequencer);

    // it is set to processor trigger by default (ADCEMUX)

    u8 i;
    switch(Copy_uddSequencer) {
        case SS0:
            for (i = 0; i < Copy_u8NumOfChannels; ++i) {
                ADC1->ADCSSMUX0 &= ~(15 << i*4);
                ADC1->ADCSSMUX0 |= (Copy_u8ArrChannels[i] << i*4);
            }
            ADC1->ADCSSCTL0 |= (1 << (((Copy_u8NumOfChannels-1)*4)+1)); // Set END bit
            ADC1->ADCSSCTL0 |= (1 << (((Copy_u8NumOfChannels-1)*4)+2)); // Set IE bit
            break;
        case SS1:
            for (i = 0; i < Copy_u8NumOfChannels; ++i) {
                ADC1->ADCSSMUX1 &= ~(15 << i*4);
                ADC1->ADCSSMUX1 |= (Copy_u8ArrChannels[i] << i*4);
            }
            ADC1->ADCSSCTL1 |= (1 << (((Copy_u8NumOfChannels-1)*4)+1));
            ADC1->ADCSSCTL1 |= (1 << (((Copy_u8NumOfChannels-1)*4)+2));
            break;
        case SS2:
            for (i = 0; i < Copy_u8NumOfChannels; ++i) {
                ADC1->ADCSSMUX2 &= ~(15 << i*4);
                ADC1->ADCSSMUX2 |= (Copy_u8ArrChannels[i] << i*4);
            }
            ADC1->ADCSSCTL2 |= (1 << (((Copy_u8NumOfChannels-1)*4)+1));
            ADC1->ADCSSCTL2 |= (1 << (((Copy_u8NumOfChannels-1)*4)+2));
            break;
        case SS3:
            for (i = 0; i < Copy_u8NumOfChannels; ++i) {
                ADC1->ADCSSMUX3 &= ~(15 << i*4);
                ADC1->ADCSSMUX3 |= (Copy_u8ArrChannels[i] << i*4);
            }
            ADC1->ADCSSCTL3 |= (1 << (((Copy_u8NumOfChannels-1)*4)+1));
            ADC1->ADCSSCTL3 |= (1 << (((Copy_u8NumOfChannels-1)*4)+2));
            break;
        default:
            break;
    }
    // Enable sequencer after configuration
    ADC1->ADCACTSS |= (1 << Copy_uddSequencer);
}

void ADC0_voidStartConversionAndRead(SS_SELECT Copy_uddSequencer, u16 *Copy_pu16Buffer, u8 Copy_u8NumOfChannels)
{
    u8 var =0;

    // Start sampling on ADC Module 0
    ADC0->ADCPSSI |= (1 << Copy_uddSequencer);

    // polling until it finish sampling
    while(!GET_BIT(ADC0->ADCRIS, Copy_uddSequencer));

    switch (Copy_uddSequencer) {
        case SS0:
            for (var = 0; var < Copy_u8NumOfChannels; ++var) {
                Copy_pu16Buffer[var] = ADC0->ADCSSFIFO0;
            }

            break;
        case SS1:
            for (var = 0; var < Copy_u8NumOfChannels; ++var) {
                Copy_pu16Buffer[var] = ADC0->ADCSSFIFO1;
            }

            break;
        case SS2:
            for (var = 0; var < Copy_u8NumOfChannels; ++var) {
                Copy_pu16Buffer[var] = ADC0->ADCSSFIFO2;
            }

            break;
        case SS3:
            for (var = 0; var < Copy_u8NumOfChannels; ++var) {
                Copy_pu16Buffer[var] = ADC0->ADCSSFIFO3;
            }

            break;
        default:
            break;
    }

    // clear interrupt flag
    ADC0->ADCISC |= (1 << Copy_uddSequencer);
}

void ADC1_voidStartConversionAndRead(SS_SELECT Copy_uddSequencer, u16 *Copy_pu16Buffer, u8 Copy_u8NumOfChannels)
{

    u8 var =0;

    // Start sampling on ADC Module 0
    ADC1->ADCPSSI |= (1 << Copy_uddSequencer);

    // polling until it finish sampling
    while(!GET_BIT(ADC1->ADCRIS, Copy_uddSequencer));

    switch (Copy_uddSequencer) {
        case SS0:
            for (var = 0; var < Copy_u8NumOfChannels; ++var) {
                Copy_pu16Buffer[var] = ADC1->ADCSSFIFO0;
            }

            break;
        case SS1:
            for (var = 0; var < Copy_u8NumOfChannels; ++var) {
                Copy_pu16Buffer[var] = ADC1->ADCSSFIFO1;
            }

            break;
        case SS2:
            for (var = 0; var < Copy_u8NumOfChannels; ++var) {
                Copy_pu16Buffer[var] = ADC1->ADCSSFIFO2;
            }

            break;
        case SS3:
            for (var = 0; var < Copy_u8NumOfChannels; ++var) {
                Copy_pu16Buffer[var] = ADC1->ADCSSFIFO3;
            }

            break;
        default:
            break;
    }

    // clear interrupt flag
    ADC1->ADCISC |= (1 << Copy_uddSequencer);

}

//void ADC0_voidSetSequencerInputs(SS_SELECT Copy_uddSequencer,u8 *Copy_u8ArrChannels, u8 Copy_u8NumOfChannels );
//void ADC1_voidSetSequencerInputs(SS_SELECT Copy_uddSequencer,u8 *Copy_u8ArrChannels, u8 Copy_u8NumOfChannels );

