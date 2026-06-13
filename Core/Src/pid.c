/* 
    File for PID
    Date: January 25th 2026
    Authors: Angeline and Ki :P
*/


#include "pid.h"
#include <stdint.h>

//derivative 
void Get_F_Derivative(PID_TypeDef *pid, uint32_t * rotations, uint32_t location){
	pid->err = location - *rotations;
    pid->deriv = (pid->err - pid->err_prev +pid->T_f * pid->deriv_prev) / (pid->T + pid->T_f);
    pid->deriv_prev = pid->deriv;
    pid->err_prev = pid->err;
}

void Get_Integral(PID_TypeDef *pid){
    pid->integral += pid->Ki*pid->err*pid->T + pid->Kaw*pid->T*(pid->command_sat_prev - pid->command_prev);
}

void Get_Command(PID_TypeDef *pid){
    pid->command = pid->integral + pid->Kp*pid->err + pid->Kd*pid->deriv;
    pid->command_prev = pid->command;

    if (pid->command > pid->max){
        pid->command_sat = pid->max;
    }
    else if (pid->command < pid->min){
        pid->command_sat = pid->min;
    }
    else {
        pid->command_sat = pid->command;
    }

    if (pid->command_sat > pid->command_sat_prev + pid->max_rate){
        pid->command_sat = pid->command_sat_prev + pid->max_rate;
    }
    else if (pid->command_sat < pid->command_sat_prev - pid->max_rate){
        pid->command_sat = pid->command_sat_prev - pid->max_rate;
    }

    pid->command_sat_prev = pid->command_sat;
    
}
