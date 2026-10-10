/*
 * config.h
 *
 *  Created on: Oct 9, 2026
 *      Author: becca
 *
 *
 */

#ifndef INC_CONFIG_H_
#define INC_CONFIG_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

// hall sensor config -------------------
#define HALL_TIMEOUT_MS		100u
#define HALL_EDGES_PER_REV		6u  //6 step (3phase) sensor

#define PWM_PERIOD 1024u
#define PWM_MAX_DUTY 1000u
#define DEADTIME_TICKS 170u

#define CAN_HEARTBEAT_MS 100u

#define MOTOR_DUTY_MIN 0u
#define MOTOR_DUTY_MAX PWM_PERIOD

#define PID_KP		1.0f
#define PID_KI		0.1f
#define PID_KD		0.0f

#ifdef __cplusplus
}
#endif


#endif /* INC_CONFIG_H_ */
