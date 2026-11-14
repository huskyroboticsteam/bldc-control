
#ifndef INC_PID_H_
#define INC_PID_H_

#include <stdint.h>

typedef struct {
    float kp, ki, kd;
    float out_min, out_max;
    float i_limit;     //cap that trifling I
    float d_alpha;     //filter for D

    float integral;
    float prev_meas;
    float d_filt;
    uint8_t set; //set false on startup
} PID_t;

//-------- FUNCTION PROTOTYPES ----------------

void  PID_Init  (PID_t *p, float kp, float ki, float kd, float out_min, float out_max, float i_limit, float d_alpha);
void  PID_Reset (PID_t *p);
float PID_Update(PID_t *p, float setpoint, float measurement, float dt);

#endif /* INC_PID_H_ */
