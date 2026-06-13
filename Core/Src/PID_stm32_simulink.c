/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: PID_stm32_simulink.c
 *
 * Code generated for Simulink model 'PID_stm32_simulink'.
 *
 * Model version                  : 1.2
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Thu Feb 19 12:48:23 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */
#include "PID_stm32_simulink.h"
#include "rtwtypes.h"

// PID Gains 
#define K  1

#define KP  1.5 * 0.0094      
#define KI  1   * 0.0         
#define KD  1   * 0.817
#define K_FILTER  0.636 // filter pole coefficient

/* Real-time model */
static RT_MODEL_PID_stm32_simulink_T PID_stm32_simulink_M_;
RT_MODEL_PID_stm32_simulink_T *const PID_stm32_simulink_M =
  &PID_stm32_simulink_M_;

/* Model step function */
void PID_stm32_simulink_step(volatile DW_PID_stm32_simulink_T *pid)
{
  real_T denAccum;

  /* DiscreteTransferFcn: '<Root>/Discrete Transfer Fcn' incorporates:
   *  DataStoreRead: '<Root>/Data Store Read'
   *  Gain: '<Root>/Gain5'
   */
  pid->pid_input = K * pid->pid_input;
  denAccum = 0.002 * pid->pid_input - -K_FILTER *
    pid->DiscreteTransferFcn_states;

  /* Sum: '<Root>/Sum1' incorporates:
   *  DataStoreRead: '<Root>/Data Store Read'
   *  DiscreteIntegrator: '<Root>/Discrete-Time Integrator'
   *  DiscreteTransferFcn: '<Root>/Discrete Transfer Fcn'
   *  Gain: '<Root>/Gain2'
   */
  pid->pid_output = (KP * pid->pid_input +
    pid->DiscreteTimeIntegrator_DSTATE) + (KD * denAccum +
    -KD * pid->DiscreteTransferFcn_states);

  float pwm_value = 1.0;
  float low_range = 0.1;

  /* Saturate: '<Root>/Saturation' */
  if (pid->pid_output > pwm_value) {
    pid->pid_output = pwm_value;
  } else if (pid->pid_output < -pwm_value) {
    pid->pid_output = -pwm_value;
  } else if (pid->pid_output < low_range && pid->pid_output > 0) {
    pid->pid_output = 0;
  } else if (pid->pid_output > -low_range && pid->pid_output < 0) {
    pid->pid_output = 0;
  }
  /* End of Saturate: '<Root>/Saturation' */

  /* Update for DiscreteIntegrator: '<Root>/Discrete-Time Integrator' incorporates:
   *  DataStoreRead: '<Root>/Data Store Read'
   *  Gain: '<Root>/Gain4'
   */
  if (pid->pid_output < 1.0 && pid->pid_output > -1.0) {
    pid->DiscreteTimeIntegrator_DSTATE += KI * 0.00044000000000000007 *
      pid->pid_input * 0.001;
  }

  /* Update for DiscreteTransferFcn: '<Root>/Discrete Transfer Fcn' */
  pid->DiscreteTransferFcn_states = denAccum;
}

/* Model initialize function */
void PID_stm32_simulink_initialize(void)
{
  /* (no initialization code required) */
}

/* Model terminate function */
void PID_stm32_simulink_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */