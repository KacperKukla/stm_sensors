/*
 * can_s.c
 *
 *  Created on: Apr 15, 2026
 *      Author: kacpe
 */
#include "can_driver.h"
#include "wheel_speed.h"

void CAN_GetWheelSpeedData(uint8_t *data, void *context)
{
	(void)context;

	float speed = WheelSpeedSensor_GetSpeed();

	if (speed < 0.0f)
	{
		speed = 0.0f;
	}
	if (speed > 55.0f)
	{
		speed = 55.0f;
	}

	/* Przeliczenie prędkości na wartość CAN */
	uint16_t raw_speed = (uint16_t)(speed /0.000839f);

	data[0] = GET_BYTE(raw_speed, 0);
	data[1] = GET_BYTE(raw_speed, 1);
}

void CAN_GetSuspensionData(uint8_t *data, void *context)
{
	(void)context;

	float pos_mm = SuspensionPos_GetPosition();
	if (pos_mm < 0.0f)
	{
		pos_mm = 0.0f;
	}
	if (pos_mm > 75.0f)
	{
		pos_mm = 75.0f;
	}

	/* Przeliczenie położenia na wartość CAN */
	uint16_t raw_pos = (uint16_t)(pos_mm / 0.02f);

	data[0] = GET_BYTE(raw_pos, 0);
	data[1] = GET_BYTE(raw_pos, 1);
}

void CAN_GetDoorSensorData(uint8_t *data, void *context)
{
    (void)context;

    data[0] = (uint8_t)ReedSens_GetState();
}
