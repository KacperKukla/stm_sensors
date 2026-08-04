/*
 * can_app.c
 *
 *  Created on: Apr 16, 2026
 *      Author: kacpe
 */

#include "can_app.h"
#include "can_s.h"
#include "can_driver.h"
#include "can_id_list.h"
#include "can.h"

static struct CAN_scheduledMsgList canScheduler = {0};

void CAN_APP_Init(void)
{
	struct CAN_scheduledMsg msg;

	msg.header.StdId = SENSOR_RR_WHEEL_SPEED_ID;
	msg.header.ExtId = 0;
	msg.header.IDE = CAN_ID_STD;
	msg.header.RTR = CAN_RTR_DATA;
	msg.header.DLC = 2;
	msg.header.TransmitGlobalTime = DISABLE;

	msg.periodMs = 100;
	msg.lastTick = 0;
	msg.getData = CAN_GetWheelSpeedData;
	msg.context = NULL;
    CAN_addScheduledMessage(msg, &canScheduler);

	msg.header.StdId = SENSOR_RR_SUSPENSION_ID;
	msg.header.ExtId = 0;
	msg.header.IDE = CAN_ID_STD;
	msg.header.RTR = CAN_RTR_DATA;
	msg.header.DLC = 2;
	msg.header.TransmitGlobalTime = DISABLE;

	msg.periodMs = 50;
	msg.lastTick = 0;
	msg.getData = CAN_GetSuspensionData;
	msg.context = NULL;
	CAN_addScheduledMessage(msg, &canScheduler);

	msg.header.StdId = SENSOR_RR_DOOR_SENSOR_ID;
	msg.header.ExtId = 0;
    msg.header.IDE = CAN_ID_STD;
    msg.header.RTR = CAN_RTR_DATA;
    msg.header.DLC = 1;
    msg.header.TransmitGlobalTime = DISABLE;
    msg.periodMs = 100;
    msg.lastTick = 0;
    msg.getData = CAN_GetDoorSensorData;
    msg.context = NULL;
    CAN_addScheduledMessage(msg, &canScheduler);
}

void CAN_APP_Task(void)
{
	CAN_handleScheduled(&hcan, &canScheduler);
}
