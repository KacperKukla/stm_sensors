///*
// * wheel_speed.c
// *
// *  Created on: Apr 14, 2026
// *      Author: kacper
// */
//
//
//#include "wheel_speed.h"
//#include "adc_driver.h"
//
//extern ADC_HandleTypeDef hadc1;
//extern ADC_ChannelsConfigTypeDefs cadc1;
//
//#define WHEEL_ADC_CHANNEL 1u
//#define ADC_HIGH_LEVEL 1911u
//#define ADC_LOW_LEVEL 1067u
//
//
//#define WHEEL_CIR 2.198f
//#define PULSE 48.0f
//
//static uint16_t w_adcRaw = 0;
//static uint8_t w_lstate = 0;
//static uint32_t w_lasttickE = 0;
//static float w_frequency = 0;
//static float w_speed = 0;
//
//void WheelSpeedSensor_Init(void)
//{
//	w_adcRaw = 0;
//	w_lstate = 0;
//	w_lasttickE = 0;
//	w_frequency = 0;
//	w_speed = 0;
//}
//
///*
// * Można dodać komentarz co ta funkcja robi
// * Ewentualnie też można dodać parametry do funkcji, aby przyjmowała hadc i nie bazowała na zmiennych globalnych
// */
//void WheelSpeedSensor_Update(void) // ewentualnie można zmieni c zwracant typ na HAL_StatusTypeDef
//{
//	uint16_t adcValue = 0;
//	uint8_t newState = w_lstate;
//	uint32_t now = HAL_GetTick();
//
//	if (ADC_ReadChannel(&hadc1, &cadc1, WHEEL_ADC_CHANNEL, &adcValue) != HAL_OK)
//	{
//		return; // ewentualnie można dodać zwracanie HAL_ERROR;
//	}
//
//	w_adcRaw = adcValue; // można usnadradyzować aby funkcja działała albo na lokalnym adcValue albo na globalnym adcRaw
//
//	if (w_lstate == 0)
//	{
//		if (adcValue >= ADC_HIGH_LEVEL)
//		{
//			newState = 1; // ewentualnie możn a nie wpisywać 1 lub 0 jako przypisanie state'u tylko jakoś na makrach to zrobić
//		}
//	}
//
//	else
//	{
//		if (adcValue <= ADC_LOW_LEVEL)
//		{
//			newState = 0;
//		}
//	}
//
//	if ((w_lstate == 0) && (newState == 1))
//	{
//		uint32_t dt = now - w_lasttickE;
//		w_lasttickE = now;
//
//		if (dt > 0)
//		{
//			w_frequency = 1000.0f / (float)dt;
//			w_speed = (w_frequency * WHEEL_CIR)/ PULSE;
//		}
//	}
//	w_lstate = newState;
//
//}
//
//float WheelSpeedSensor_GetSpeed(void)
//{
//	return w_speed;
//}
//
//uint16_t WheelSpeedSensor_GetRaw(void)
//{
//	return w_adcRaw;
//}
//
//uint8_t WheelSpeedSensor_GetLogic(void)
//{
//	return w_lstate;
//}
//
//
//
//
//
/*
 * wheel_speed.c
 *
 * Created on: Apr 14, 2026
 * Author: kacper
 */

#include "wheel_speed.h"

#define WHEEL_ADC_CHANNEL   (1)

/* Progi histerezy sygnału czujnika */
#define ADC_HIGH_LEVEL      (3350)
#define ADC_LOW_LEVEL       (1800)

/* Obwód koła [m] i liczba impulsów na obrót */
#define WHEEL_CIR           (2.198f)
#define PULSE               (48.0f)

/* Czas bez impulsu, po którym prędkość ustawiana jest na zero */
#define WHEEL_TIMEOUT_MS    (500)

static uint16_t w_adcRaw = 0;
static WheelSensorState_t w_lstate = WHEEL_STATE_LOW;
static uint32_t w_lasttickE = 0;
static float w_frequency = 0.0f;
static float w_speed = 0.0f;

void WheelSpeedSensor_Init(void)
{
    w_adcRaw = 0;
    w_lstate = WHEEL_STATE_LOW;
    w_lasttickE = HAL_GetTick();
    w_frequency = 0.0f;
    w_speed = 0.0f;
}

HAL_StatusTypeDef WheelSpeedSensor_Update(ADC_HandleTypeDef *hadc, ADC_ChannelsConfigTypeDefs *cadc)
{
    uint16_t adcValue = 0;
    uint32_t now = HAL_GetTick();

    if ((hadc == NULL) || (cadc == NULL))
    {
        return HAL_ERROR;
    }

    if (ADC_ReadChannel(hadc, cadc, WHEEL_ADC_CHANNEL, &adcValue) != HAL_OK)
    {
        return HAL_ERROR;
    }

    w_adcRaw = adcValue;
    WheelSensorState_t newState = w_lstate;

    /* Wyznaczenie stanu logicznego z wykorzystaniem histerezy */
    if (w_lstate == WHEEL_STATE_LOW)
    {
        if (adcValue >= ADC_HIGH_LEVEL)
        {
            newState = WHEEL_STATE_HIGH;
        }
    }
    else
    {
        if (adcValue <= ADC_LOW_LEVEL)
        {
            newState = WHEEL_STATE_LOW;
        }
    }

    if ((w_lstate == WHEEL_STATE_LOW) && (newState == WHEEL_STATE_HIGH))
    {
        uint32_t dt = now - w_lasttickE;
        w_lasttickE = now;

        if (dt > 0u)
        {
            w_frequency = 1000.0f / (float)dt;
            w_speed = (w_frequency * WHEEL_CIR) / PULSE;
        }
    }
    else if ((now - w_lasttickE) > WHEEL_TIMEOUT_MS)
    {
        w_frequency = 0.0f;
        w_speed = 0.0f;
    }

    w_lstate = newState;

    return HAL_OK;
}

float WheelSpeedSensor_GetSpeed(void)
{
    return w_speed;
}

uint16_t WheelSpeedSensor_GetRaw(void)
{
    return w_adcRaw;
}

WheelSensorState_t WheelSpeedSensor_GetLogic(void)
{
    return w_lstate;
}
