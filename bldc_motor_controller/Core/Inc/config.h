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

//SENSOR TYPE CONFIG ----------------------------
#define SENSOR_HALL 0 //all bldc have hall but this macro is for motors with just hall
#define SENSOR_MA600 1 //absolute encoder used for wrists, gives angle/positional data

//default to hall
#ifndef SENSOR
#define SENSOR SENSOR_HALL
#endif

//MOTOR CONFIG ----------------------------------
#ifndef GEAR_RATIO
#if SENSOR == SENSOR_MA600
	#define GEAR_RATIO 75.0f //gear ratio for wrist according to Sean
#else
	#define GEAR_RATIO 1.0f
#endif
#endif

#define ENCODER_DIR 1 //need to probe if its 1 or -1

#define MOTOR_POLE_PAIRS 7u // neo 500 has 42 counts per rev, so 42/6 states = 7 pairs
#define MOTOR_MAX_RPM 11000.0f //from neo 550 data sheet
#define MOTOR_KV_RPM_PER_V 917.0f
#define BUS_VOLTAGE 24.0f
#define MOTOR_0_RPM_CEILING 2.0f
#define MOTOR_0_CMD_BRAKE 1 //0 means coast when command is 0, 1 means brake

#define MOTOR_DIR_SIGN 1 //flip if motor doesn't match can vel

//HALL SENSOR -----------------------------------
#define HALL_TIMEOUT_MS 100u //set speed to 0 when hall is quiet for this long
#define HALL_EDGES_PER_ELEC_REV 6u //6 step, 3 phase
#define HALL_SPEED_WINDOW 6u //how many hall it averages speed over (mult of 6 cus 6 step)

#define HALL_TIM_TICK_HZ 10000000u //set TIM5 tick rate

//SPI -------------------------------------------
#define SEQ_OFFSET 0 //offset for phase pair to hall output correlation
#define SEQ_REVERSED 0 //if hall doesn't match up well reverse and try again

//PWM -------------------------------------------
#define PWM_FREQ_HZ 20000u
#define DEADTIME_NS 500u //TODO:check against hardware
#define MOTOR_DUTY_MAX 0.95f //TODO: maybe set this lower for testing
#define MOTOR_COAST_DUTY_THRESH 0.002f

//MOTOR CONTROL LOOP ----------------------------
#define CONTROL_LOOP_HZ 1000u
#define DUTY_SLEW_PER_S 4.0f //max duty cycle change

//PID -------------------------------------------
#define PID_KP 2.0f
#define PID_KI  8.0f
#define PID_KD  0.0f
#define PID_I_LIMIT 0.5f      //integral term clamp
#define PID_D_FILTER_ALPHA  0.2f      // 0 -> 1, 1 is no filter
#define PID_USE_FEEDFORWARD 1         // duty_ff = rpm / (Kv * Vbus)

//MA600 ENCODER ---------------------------------
#define ENCODER_SPEED_LPF_ALPHA 0.1f //speed low pass filter

//FAULT/ERROR/TIMEOUTS --------------------------
#define CAN_COMMAND_TIMEOUT_MS 700 //how long until send vel to 0 (TODO:check with software)
#define DRV_FAULT_RETRY_MS 1000
#define CAN_HEARTBEAT_MS 500

//CAN ------------------------------------------
#define CAN_VELOCITY_SCALE_TO_RPM 1.0f

//STARTUP ---------------------------------------
#define STARTUP_OPEN_LOOP 0
#define STARTUP_DUTY 0.05f

#ifdef __cplusplus
}
#endif


#endif /* INC_CONFIG_H_ */
