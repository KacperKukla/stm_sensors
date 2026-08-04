/*
 * reed_sens.h
 *
 *  Created on: Jul 21, 2026
 *      Author: kacpe
 */

#ifndef INC_REED_SENS_H_
#define INC_REED_SENS_H_


#include "main.h"


typedef enum {
    REED_OPEN = 0,
    REED_CLOSED = 1
} ReedState_t;

void ReedSens_Init(void);
void ReedSens_Update(void);
ReedState_t ReedSens_GetState(void);


#endif /* INC_REED_SENS_H_ */
