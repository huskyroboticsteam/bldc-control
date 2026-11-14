//meow meow meow meow meow
/*
 * file does PID
 */
#include "pid.h"

// -------------------------HELPER FUNCTIONS -------------------------------------------
//clamp value x between lo and hi
static inline float clamp(float x, float lo, float hi)
{
    return (x < lo) ? lo : ((x > hi) ? hi : x);
}

//------------------------- FUNCTIONS -------------------------------------------------

void PID_Init(PID_t *p, float kp, float ki, float kd,
              float out_min, float out_max, float i_limit, float d_alpha)
{
    p->kp = kp;
    p->ki = ki;
    p->kd = kd;
    p->out_min = out_min;
    p->out_max = out_max;
    p->i_limit = i_limit;
    p->d_alpha = d_alpha;
    PID_Reset(p);
}

void PID_Reset(PID_t *p)
{
    p->integral  = 0.0f;
    p->prev_meas = 0.0f;
    p->d_filt    = 0.0f;
    p->set    = 0;
}

float PID_Update(PID_t *p, float setpoint, float measurement, float dt)
{
    const float err = setpoint - measurement;

    if (!p->set) { //on first run
        p->prev_meas = measurement;
        p->d_filt    = 0.0f;
        p->set    = 1;
    } else if (dt > 0.0f) { //if time has passed
        const float dmeas = (measurement - p->prev_meas) / dt;
        p->d_filt += p->d_alpha * (dmeas - p->d_filt);
        p->prev_meas = measurement;
    }

    const float pterm = p->kp * err;
    const float dterm = -p->kd * p->d_filt;

    float i_next = p->integral + p->ki * err * dt;

    float i_clamp = clamp(i_next, -p->i_limit, p->i_limit);

    float out = pterm + i_clamp + dterm;


    if (out > p->out_max) {
        out = p->out_max;
        if (err > 0.0f){
        	i_clamp = p->integral; //discard if error
        }
    } else if (out < p->out_min) {
        out = p->out_min;
        if (err < 0.0f){
        	i_clamp = p->integral;
        }
    }

    p->integral = i_clamp;
    return out;
}

