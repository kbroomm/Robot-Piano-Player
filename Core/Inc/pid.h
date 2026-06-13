#ifndef PID_H
#define PID_H

#include <stdint.h>
#include "main.h"


typedef struct {
	float Kp;
    float Ki;
    float Kd;
    float Kaw;
    float T_f;
    float T;
    float max;
    float min;
    float max_rate;
    float integral;
    uint32_t err_prev;
    uint32_t err;
    float deriv_prev;
    float deriv;
    float command_sat_prev;
    float command_sat;
    float command_prev;
    float command;
} PID_TypeDef;


#endif
