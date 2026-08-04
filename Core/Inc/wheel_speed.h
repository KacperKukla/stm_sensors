///*
// * wheel_speed.h
// *
// *  Created on: Apr 14, 2026
// *      Author: kacpe
// */
//
//#ifndef INC_WHEEL_SPEED_H_
//#define INC_WHEEL_SPEED_H_
//
//#include <stdint.h>
//
//void WheelSpeedSensor_Init(void);
//void WheelSpeedSensor_Update(void);
//
//float WheelSpeedSensor_GetSpeed(void);
//uint16_t WheelSpeedSensor_GetRaw(void);
//uint8_t WheelSpeedSensor_GetLogic(void);
//
//#endif /* INC_WHEEL_SPEED_H_ */
/*
 * wheel_speed.h
 *
 * Created on: Apr 14, 2026
 * Author: kacper
 */

#ifndef INC_WHEEL_SPEED_H_
#define INC_WHEEL_SPEED_H_

#include <stdint.h>
#include "main.h"
#include "adc_driver.h"

typedef enum {
    WHEEL_STATE_LOW = 0u,
    WHEEL_STATE_HIGH = 1u
} WheelSensorState_t;

void WheelSpeedSensor_Init(void);
HAL_StatusTypeDef WheelSpeedSensor_Update(ADC_HandleTypeDef *hadc, ADC_ChannelsConfigTypeDefs *cadc);

float WheelSpeedSensor_GetSpeed(void);
uint16_t WheelSpeedSensor_GetRaw(void);
WheelSensorState_t WheelSpeedSensor_GetLogic(void);

#endif /* INC_WHEEL_SPEED_H_ */
