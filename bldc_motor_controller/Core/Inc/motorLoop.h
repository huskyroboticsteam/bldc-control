
#ifndef INC_MOTORLOOP_H_
#define INC_MOTORLOOP_H_

#include <stdint.h>
#include <stdbool.h>
#include "config.h"
#include "main.h"
#include "SPI_Driver.h"

//ENUMS ---------------------------------------

typedef enum {
    MOTOR_STATE_DISABLED = 0,   //floating
    MOTOR_STATE_RUNNING,
    MOTOR_STATE_FAULT,
    MOTOR_STATE_ALIGNING      //for encoder
} MotorState;

typedef enum {
    MOTOR_MODE_VELOCITY = 0,
    MOTOR_MODE_DUTY          //set during config
} MotorMode;

typedef enum {
    MOTOR_ERR_NONE = 0,
    MOTOR_ERR_DRV_FAULT,
    MOTOR_ERR_HALL_INVALID,     //hall giving bull
} MotorError;

//------------FUNCTION PROTOTYPES ------------------------------------

//Motor_Init -> DRV8323_Init -> Motor_Start
void Motor_Init(DRV8323_Handle_t *driver);
void Motor_Start(void);                   // start the control-loop interrupt
void Motor_Service(void);                 // call every time main loops

void Motor_SetVelocityRpm(float rpm);
void Motor_SetDuty(float duty);
void Motor_Enable(void);
void Motor_Disable(void);

float Motor_GetVelocityRpm(void);
float Motor_GetDuty(void);

float Motor_GetJointAngleDeg(void);
bool Motor_GetJointSensorOk(void);
float Motor_GetDuty(void);

MotorState Motor_GetState(void);
MotorError Motor_GetError(void);


#endif /* INC_MOTORLOOP_H_ */
