#ifndef SUSPENSION_POS_H_
#define SUSPENSION_POS_H_

#include "main.h"
#include "adc_driver.h"

void SuspensionPos_Init(void);

HAL_StatusTypeDef SuspensionPos_Update(ADC_HandleTypeDef *hadc, ADC_ChannelsConfigTypeDefs *cadc);

float SuspensionPos_GetPosition(void); // Zwraca wychylenie w mm (0 - 75.0)
uint16_t SuspensionPos_GetRaw(void);   // Zwraca surową wartość ADC (0 - 4095)

#endif
