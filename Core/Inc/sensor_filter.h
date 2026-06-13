/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: sensor_filter.h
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

#ifndef sensor_filter_h_
#define sensor_filter_h_
#ifndef sensor_filter_COMMON_INCLUDES_
#define sensor_filter_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "math.h"
#include "as5048a.h"
#endif                                 /* sensor_filter_COMMON_INCLUDES_ */

#include "sensor_filter_types.h"
#include <stddef.h>
#include "MW_target_hardware_resources.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real_T DiscreteTransferFcn_states;   /* '<Root>/Discrete Transfer Fcn' */
  real_T sensor_filter_input;          /* '<Root>/Data Store Memory' */
  real_T sensor_filter_output;         /* '<Root>/Out1' */
} DW_sensor_filter_T;

/* Real-time Model Data Structure */
struct tag_RTM_sensor_filter_T {
  const char_T * volatile errorStatus;
};

/* Model entry point functions */
extern void sensor_filter_initialize(void);
extern void sensor_filter_step(volatile DW_sensor_filter_T *sensor_filter);
extern void sensor_filter_terminate(void);
float run_sensor_filter(AS5048A_TypeDef *Sensor, volatile DW_sensor_filter_T *sensor_filter);

/* Real-time Model object */
extern RT_MODEL_sensor_filter_T *const sensor_filter_M;
extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'sensor_filter'
 */
#endif                                 /* sensor_filter_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
