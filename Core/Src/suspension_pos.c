/*
 * suspension_pos.c
 *
 *  Created on: Jul 21, 2026
 *      Author: kacpe
 */
#include "suspension_pos.h"

#define SUSPENSION_ADC_CHANNEL  4u

#define ADC_MAX_RESOLUTION      4095.0f
#define SUSPENSION_MAX   75.0f

static uint16_t s_adcRaw = 0;
static float s_position_mm = 0.0f;

void SuspensionPos_Init(void)
{
    s_adcRaw = 0;
    s_position_mm = 0.0f;
}

HAL_StatusTypeDef SuspensionPos_Update(ADC_HandleTypeDef *hadc, ADC_ChannelsConfigTypeDefs *cadc)
{
    uint16_t adcValue = 0;

    if ((hadc == NULL) || (cadc == NULL))
    {
        return HAL_ERROR;
    }

    if (ADC_ReadChannel(hadc, cadc, SUSPENSION_ADC_CHANNEL, &adcValue) != HAL_OK)
    {
        return HAL_ERROR;
    }

    s_adcRaw = adcValue;

    /* Przeliczenie wartości ADC na położenie w milimetrach */
    s_position_mm = ((float)adcValue / ADC_MAX_RESOLUTION) * SUSPENSION_MAX;

    return HAL_OK;
}

float SuspensionPos_GetPosition(void)
{
    return s_position_mm;
}

uint16_t SuspensionPos_GetRaw(void)
{
    return s_adcRaw;
}
