/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: final_PID.c
 *
 * Code generated for Simulink model 'final_PID'.
 *
 * Model version                  : 1.2
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Fri Apr  3 01:24:26 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */#pragma GCC optimize("O3")

#include "final_PID.h"
#include "rtwtypes.h"

/* Block states (default storage) */
//
/* Real-time model */
static RT_MODEL_final_PID_T final_PID_M_;
RT_MODEL_final_PID_T *const final_PID_M = &final_PID_M_;

real_T sum;

/* Model step function */
void final_PID_step(volatile DW_final_PID_T *pid)
{
  real_T rtb_FilterCoefficient;
  real_T rtb_Sum;

  /* Gain: '<S39>/Filter Coefficient' incorporates:
   *  DataStoreRead: '<Root>/Data Store Read'
   *  DiscreteIntegrator: '<S31>/Filter'
   *  Gain: '<S29>/Derivative Gain'
   *  Sum: '<S31>/SumD'
   */
  rtb_FilterCoefficient = (0.60 * 2.97270131792709 * pid->pid_input -
    pid->Filter_DSTATE) * 781.603156644925;

  /* Sum: '<S45>/Sum' incorporates:
   *  DataStoreRead: '<Root>/Data Store Read'
   *  DiscreteIntegrator: '<S36>/Integrator'
   *  Gain: '<S41>/Proportional Gain'
   */
  rtb_Sum = ((3.9*6.67226454177422 * pid->pid_input +
             pid->Integrator_DSTATE) + rtb_FilterCoefficient);

  sum = rtb_Sum;

  /* Saturate: '<S43>/Saturation' */
  if (rtb_Sum > 1.0) {
    /* Saturate: '<S43>/Saturation' */ 
    pid->pid_output = 1.0;
  } else if (rtb_Sum < -1.0) {
    /* Saturate: '<S43>/Saturation' */
    pid->pid_output = -1.0;
  } else {
    /* Saturate: '<S43>/Saturation' */
    if(rtb_Sum < 0.07 && rtb_Sum > -0.07){
      pid->pid_output = 0.0;
    }else{
      pid->pid_output = rtb_Sum;
    }
    
  }

  /* End of Saturate: '<S43>/Saturation' */

  /* Update for DiscreteIntegrator: '<S36>/Integrator' incorporates:
   *  DataStoreRead: '<Root>/Data Store Read'
   *  Gain: '<S33>/Integral Gain'
   *  Sum: '<S28>/SumI2'
   *  Sum: '<S28>/SumI4'
   */

  if(pid->pid_input * 1000.0 > 1 || pid->pid_input * 1000.0 < -1){

    pid->Integrator_DSTATE += 0.01*(1.0 * (pid->pid_output - rtb_Sum) +
   1.3*3.73111374230535 * pid->pid_input) * 0.001;

   

  }else{
    pid->Integrator_DSTATE = 0;
  }
  

  /* Update for DiscreteIntegrator: '<S31>/Filter' */
  pid->Filter_DSTATE += 0.001 * rtb_FilterCoefficient;
}

/* Model initialize function */
void final_PID_initialize(void)
{
  /* (no initialization code required) */
}

/* Model terminate function */
void final_PID_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
