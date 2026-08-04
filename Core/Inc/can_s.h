/*
 * can_s.h
 *
 *  Created on: Apr 15, 2026
 *      Author: kacpe
 */

#ifndef INC_CAN_S_H_
#define INC_CAN_S_H_
#include <stdint.h>

void CAN_GetWheelSpeedData(uint8_t *data, void *context);
void CAN_GetSuspensionData(uint8_t *data, void *context);
void CAN_GetDoorSensorData(uint8_t *data, void *context);

#endif /* INC_CAN_S_H_ */
