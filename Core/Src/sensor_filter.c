/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: sensor_filter.c
 *
 * Code generated for Simulink model 'sensor_filter'.
 *
 * Model version                  : 1.1
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Fri Feb 20 09:10:02 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */
#pragma GCC optimize("O3")

#include "sensor_filter.h"
#include "rtwtypes.h"





/* Real-time model */
static RT_MODEL_sensor_filter_T sensor_filter_M_;
RT_MODEL_sensor_filter_T *const sensor_filter_M = &sensor_filter_M_;

/* Model step function */
void sensor_filter_step(volatile DW_sensor_filter_T *sensor_filter)
{
  real_T denAccum;

  /* DiscreteTransferFcn: '<Root>/Discrete Transfer Fcn' incorporates:
   *  DataStoreRead: '<Root>/Data Store Read'
   */
  denAccum = sensor_filter->sensor_filter_input - -0.98006 *
    sensor_filter->DiscreteTransferFcn_states;

  /* Outport: '<Root>/Out1' incorporates:
   *  DiscreteTransferFcn: '<Root>/Discrete Transfer Fcn'
   */
  sensor_filter->sensor_filter_output = 0.00997 * denAccum + 0.00997 *
    sensor_filter->DiscreteTransferFcn_states;

  /* Update for DiscreteTransferFcn: '<Root>/Discrete Transfer Fcn' */
  sensor_filter->DiscreteTransferFcn_states = denAccum;

}

/* Model initialize function */
void sensor_filter_initialize(void)
{
  /* (no initialization code required) */
}

/* Model terminate function */
void sensor_filter_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */

/**
 * Runs the Simulink sensor filter on one encoder reading and returns the
 * filtered position in meters.
 *
 * @param sensor        pointer to the raw AS5048A sensor state
 *
 * @param sensor_filter pointer to the Simulink filter workspace for this finger
 *
 * @return              filtered position in meters
 */
float run_sensor_filter(AS5048A_TypeDef *sensor, volatile DW_sensor_filter_T *sensor_filter)
{
  sensor_filter->sensor_filter_input = sensor->position;
  sensor_filter_step(sensor_filter);
  return (float)sensor_filter->sensor_filter_output;
}
