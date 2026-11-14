/*

 *      this is the main 6 step closed loop control! motor gets velocity from CAN, finds duty, sends to driver
 *      ma600 part is kinna broken rn
 */


#include "motorLoop.h"
#include "6xDriver.h"
#include "hallSensor.h"
#include "pid.h"
#include "ma600.h"
#include "config.h"
#include <math.h>
#include <string.h>

extern TIM_HandleTypeDef htim1;  //timer for halfbridge
extern TIM_HandleTypeDef htim3; //timer for control loops (internal)

// --------------- VARIABLE/STRUCT DECLARATIONS -------------------

#define ABS_ENC (SENSOR == SENSOR_MA600)

typedef struct {
    DRV8323_Handle_t *driver;
    PID_t             pid; //pid for vel

    volatile MotorState state;
    volatile MotorError error; //reason for fault
    volatile MotorMode  mode; // velocity (PID) or duty (open loop)

    volatile float target_rpm;
    volatile float target_duty;
    volatile float duty; //chosen duty cycle
    volatile float meas_rpm; //hall output
    volatile float joint_rpm; //ma600 output

    volatile uint32_t cmd_tick;  //last command tick
    volatile uint32_t fault_tick;
    uint32_t          drv_retry_tick;
} Motor_t;

static Motor_t motor;


//------------- HELPER FUNCTIONS ---------------

//clamp value into a range
static inline float clamp(float x, float lo, float hi)
{
    return (x < lo) ? lo : ((x > hi) ? hi : x);
}

//same clk get func as every other file
static uint32_t timer_clk_get(void)
{
    uint32_t pclk1 = HAL_RCC_GetPCLK1Freq();
    return ((RCC->CFGR & RCC_CFGR_PPRE1) != 0U) ? (2U * pclk1) : pclk1;
}

//---------------------------------HELPER FUNCTIONS -----------------------------

static void step(void){
    const uint8_t step = Hall_GetStep();
    if (step == 0U) {                       //invalid hall
        Phases_Float();
        return;
    }
    const float duty = motor.duty;
    int8_t dir = (duty >= 0.0f) ? 1 : -1;
    dir = (int8_t)(dir * MOTOR_DIR_SIGN);
    Phases_Commutate(step, dir, duty);

}

static void stop_output(void){
#if MOTOR_ZERO_CMD_BRAKE
	Phases_Brake();
#else
	Phases_Float();
#endif
}

//fault handler
static void fault(MotorError err){
	motor.error = err;
	motor.state = MOTOR_STATE_FAULT;
	motor.duty = 0.0f;
	motor.fault_tick = HAL_GetTick();
	Phases_Float();
}
//-------------- FUNCTIONS -------------------

void Motor_Init(DRV8323_Handle_t *driver)
{
    memset(&motor, 0, sizeof(motor));
    motor.driver = driver;

    PID_Init(&motor.pid, PID_KP, PID_KI, PID_KD, -1.0f, 1.0f, PID_I_LIMIT, PID_D_FILTER_ALPHA);

    Phases_Init(&htim1);     /* PWM period, dead time, outputs floating */
    Hall_Init();

    htim3.Init.Prescaler = (timer_clk_apb1() / 1000000U) - 1U;
    htim3.Init.Period    = (1000000U / CONTROL_LOOP_HZ) - 1U;
    if (HAL_TIM_Base_Init(&htim3) != HAL_OK) {
        Error_Handler();
    }
    HAL_NVIC_SetPriority(TIM3_IRQn, 2, 0);
}

void Motor_Start(void)
{
    __HAL_TIM_CLEAR_FLAG(&htim3, TIM_FLAG_UPDATE);
    HAL_TIM_Base_Start_IT(&htim3);
}

void Motor_Enable(void)
{
    if (motor.driver == 0 || !motor.driver->initialized || motor.state == MOTOR_STATE_FAULT){
    	return;
    }

    //pause interrupts to prevent overwriting interrupt call after interrupt ends
    // use primask to return to correct interrupt state afterwards
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    PID_Reset(&motor.pid);
    motor.duty     = 0.0f;
    motor.cmd_tick = HAL_GetTick();
    motor.state    = MOTOR_STATE_RUNNING;
    __set_PRIMASK(primask);
}

void Motor_Disable(void)
{
	//same as above
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    if (motor.state != MOTOR_STATE_FAULT){
    	motor.state = MOTOR_STATE_DISABLED;
    }
    motor.duty = 0.0f;
    Phases_Float();
    __set_PRIMASK(primask);
}

void Motor_SetVelocityRpm(float rpm)
{
    if (motor.mode != MOTOR_MODE_VELOCITY) {      //reset pid if mode change
        PID_Reset(&motor.pid);
        motor.mode = MOTOR_MODE_VELOCITY;
    }
    motor.target_rpm = clamp(rpm, -MOTOR_MAX_RPM, MOTOR_MAX_RPM);
    motor.cmd_tick   = HAL_GetTick();

    if (motor.state == MOTOR_STATE_DISABLED && fabsf(rpm) >= MOTOR_0_RPM_CEILING) {
        Motor_Enable();
    }
}

void Motor_SetJointVelocityRpm(float joint_rpm){
	Motor_SetVelocityRpm(joint_rpm * GEAR_RATIO);
}

void Motor_SetDuty(float duty)
{
    motor.mode        = MOTOR_MODE_DUTY;
    motor.target_duty = clamp(duty, -1.0f, 1.0f);
    motor.cmd_tick    = HAL_GetTick();

    if (motor.state == MOTOR_STATE_DISABLED && fabsf(duty) >= MOTOR_COAST_DUTY_THRESH) {
        Motor_Enable();
    }
}

//hall motor velocity
float Motor_GetVelocityRpm(void) {
	return motor.meas_rpm;
}

//encoder joint velocity
float Motor_GetJointVelcoityRpm(void){
	return motor.joint_rpm;
}

float Motor_GetJointAngleDeg(void) {
	return (float)Ma600_GetRaw() * (360.0f/65536.0f);
}

bool Motor_JointSensorOk(void){
	return Ma600_GetReadFailures() < 3U;
}

float Motor_GetDuty(void){
	return motor.duty;
}
MotorState Motor_GetState(void) {
	return motor.state;
}

MotorError Motor_GetError(void) {
	return motor.error;
}

//CONTROL LOOP ---------------------------------------------
static void control_tick(void){
    const float    dt  = 1.0f / (float)CONTROL_LOOP_HZ;
    const uint32_t now = HAL_GetTick();

    /* ---- measurements ---------------------------------------------------- */
    motor.meas_rpm = (float)MOTOR_DIR_SIGN * Hall_GetSpeedRpm();
#if ABS_ENC
    (void)Ma600_Update();                                   /* ~3 us SPI3 read */
    motor.joint_rpm = (float)JOINT_ENCODER_SIGN * Ma600_UpdateSpeed(dt);
#endif

    if (motor.state != MOTOR_STATE_RUNNING) {
        motor.duty = 0.0f;
        Phases_Float();
        return;
    }

    //FAULT/ERROR CHECK
    if (DRV8323_IsFaulted(motor.driver)) { enter_fault(MOTOR_ERR_DRV_FAULT);    return; }
    if (Hall_IsFault())           { enter_fault(MOTOR_ERR_HALL_INVALID); return; }

    if (CAN_COMMAND_TIMEOUT_MS != 0U && (now - motor.cmd_tick) > CAN_COMMAND_TIMEOUT_MS) {
        motor.state = MOTOR_STATE_DISABLED;        // lost the Jetson: coast
        motor.duty  = 0.0f;
        Phases_Float();
        return;
    }

   //CHOOSE DUTY
    float u;
    if (motor.mode == MOTOR_MODE_DUTY) {
        u = motor.target_duty;
    } else {
        const float sp = clamp(motor.target_rpm, -MOTOR_MAX_RPM, MOTOR_MAX_RPM);
        if (fabsf(sp) < MOTOR_0_RPM_CEILING) {
            PID_Reset(&motor.pid);
            u = 0.0f;
        } else {
            //PID on normalised MOTOR speed: output is a duty fraction
            u = PID_Update(&motor.pid, sp / MOTOR_MAX_RPM, motor.meas_rpm / MOTOR_MAX_RPM, dt);
#if PID_USE_FEEDFORWARD
            u += sp / (MOTOR_KV_RPM_PER_V * BUS_VOLTAGE);
#endif
        }
    }
    u = clamp(u, -MOTOR_DUTY_MAX, MOTOR_DUTY_MAX);

    //SLEW RATE
    const float max_step = DUTY_SLEW_PER_S * dt;
    float duty = motor.duty;
    duty += clamp(u - duty, -max_step, max_step);
    motor.duty = duty;

    //DRIVE :3
    if (fabsf(duty) < MOTOR_COAST_DUTY_THRESH) {
        release_outputs();
    } else {
        /* also re-applied on each hall edge; doing it here too is what gets a stopped rotor
         * moving (no hall edges until it moves) */
        step();
    }
}


void Motor_Service(void)
{
    const uint32_t now = HAL_GetTick();

    // DRV8323 never configured: keep retrying
    if (motor.driver != 0 && !motor.driver->initialized) {
        if ((now - motor.drv_retry_tick) >= DRV_FAULT_RETRY_MS) {
            motor.drv_retry_tick = now;
            DRV8323_ClearFaults(motor.driver);
            DRV8323_Init(motor.driver);
        }
        return;
    }

    if (motor.state == MOTOR_STATE_FAULT && (now - motor.fault_tick) >= DRV_FAULT_RETRY_MS) {
        DRV8323_ReadStatus(motor.driver);
        DRV8323_ClearFaults(motor.driver);

        if (!DRV8323_IsFaulted(motor.driver) && !Hall_IsFault()) {
            motor.error = MOTOR_ERR_NONE;
            motor.state = MOTOR_STATE_DISABLED;
        } else {
            motor.fault_tick = HAL_GetTick();
        }
    }
}


void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM5) {
        Hall_EdgeCallback(HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1));
        if (motor.state == MOTOR_STATE_RUNNING) {
            step();
        }
    }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM3) {
        control_tick();
    }
}
