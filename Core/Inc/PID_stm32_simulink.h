/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: PID_stm32_simulink.h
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

#ifndef PID_stm32_simulink_h_
#define PID_stm32_simulink_h_
#ifndef PID_stm32_simulink_COMMON_INCLUDES_
#define PID_stm32_simulink_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "math.h"
#endif                                 /* PID_stm32_simulink_COMMON_INCLUDES_ */

#include "PID_stm32_simulink_types.h"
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
  real_T DiscreteTimeIntegrator_DSTATE;/* '<Root>/Discrete-Time Integrator' */
  real_T DiscreteTransferFcn_states;   /* '<Root>/Discrete Transfer Fcn' */
  real_T pid_input;                    /* '<Root>/Data Store Memory' */
  real_T pid_output;  
} DW_PID_stm32_simulink_T;

/* Real-time Model Data Structure */
struct tag_RTM_PID_stm32_simulink_T {
  const char_T * volatile errorStatus;
};

/* Model entry point functions */
extern void PID_stm32_simulink_initialize(void);
extern void PID_stm32_simulink_step(volatile DW_PID_stm32_simulink_T *pid);
extern void PID_stm32_simulink_terminate(void);

/* Real-time Model object */
extern RT_MODEL_PID_stm32_simulink_T *const PID_stm32_simulink_M;
extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<Root>/Gain1' : Eliminated nontunable gain of 1
 */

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
 * '<Root>' : 'PID_stm32_simulink'
 */
#endif                                 /* PID_stm32_simulink_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
