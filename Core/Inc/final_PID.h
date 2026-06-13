/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: final_PID.h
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
 */

#ifndef final_PID_h_
#define final_PID_h_
#ifndef final_PID_COMMON_INCLUDES_
#define final_PID_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "math.h"
#endif                                 /* final_PID_COMMON_INCLUDES_ */

#include "final_PID_types.h"
#include <stddef.h>

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real_T Integrator_DSTATE;            /* '<S36>/Integrator' */
  real_T Filter_DSTATE;                /* '<S31>/Filter' */
  real_T pid_input;                    /* '<Root>/Data Store Memory' */
  real_T pid_output;
} DW_final_PID_T;

/* Real-time Model Data Structure */
struct tag_RTM_final_PID_T {
  const char_T * volatile errorStatus;
};

/* Block states (default storage) */
//extern DW_final_PID_T final_PID_DW;

/* Model entry point functions */
extern void final_PID_initialize(void);
extern void final_PID_step(volatile DW_final_PID_T *pid);
extern void final_PID_terminate(void);

/* Real-time Model object */
extern RT_MODEL_final_PID_T *const final_PID_M;
extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;
extern real_T sum;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S28>/Kb' : Eliminated nontunable gain of 1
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
 * '<Root>' : 'final_PID'
 * '<S1>'   : 'final_PID/PID Controller'
 * '<S2>'   : 'final_PID/PID Controller/Anti-windup'
 * '<S3>'   : 'final_PID/PID Controller/D Gain'
 * '<S4>'   : 'final_PID/PID Controller/External Derivative'
 * '<S5>'   : 'final_PID/PID Controller/Filter'
 * '<S6>'   : 'final_PID/PID Controller/Filter ICs'
 * '<S7>'   : 'final_PID/PID Controller/I Gain'
 * '<S8>'   : 'final_PID/PID Controller/Ideal P Gain'
 * '<S9>'   : 'final_PID/PID Controller/Ideal P Gain Fdbk'
 * '<S10>'  : 'final_PID/PID Controller/Integrator'
 * '<S11>'  : 'final_PID/PID Controller/Integrator ICs'
 * '<S12>'  : 'final_PID/PID Controller/N Copy'
 * '<S13>'  : 'final_PID/PID Controller/N Gain'
 * '<S14>'  : 'final_PID/PID Controller/P Copy'
 * '<S15>'  : 'final_PID/PID Controller/Parallel P Gain'
 * '<S16>'  : 'final_PID/PID Controller/Reset Signal'
 * '<S17>'  : 'final_PID/PID Controller/Saturation'
 * '<S18>'  : 'final_PID/PID Controller/Saturation Fdbk'
 * '<S19>'  : 'final_PID/PID Controller/Sum'
 * '<S20>'  : 'final_PID/PID Controller/Sum Fdbk'
 * '<S21>'  : 'final_PID/PID Controller/Tracking Mode'
 * '<S22>'  : 'final_PID/PID Controller/Tracking Mode Sum'
 * '<S23>'  : 'final_PID/PID Controller/Tsamp - Integral'
 * '<S24>'  : 'final_PID/PID Controller/Tsamp - Ngain'
 * '<S25>'  : 'final_PID/PID Controller/postSat Signal'
 * '<S26>'  : 'final_PID/PID Controller/preInt Signal'
 * '<S27>'  : 'final_PID/PID Controller/preSat Signal'
 * '<S28>'  : 'final_PID/PID Controller/Anti-windup/Back Calculation'
 * '<S29>'  : 'final_PID/PID Controller/D Gain/Internal Parameters'
 * '<S30>'  : 'final_PID/PID Controller/External Derivative/Error'
 * '<S31>'  : 'final_PID/PID Controller/Filter/Disc. Forward Euler Filter'
 * '<S32>'  : 'final_PID/PID Controller/Filter ICs/Internal IC - Filter'
 * '<S33>'  : 'final_PID/PID Controller/I Gain/Internal Parameters'
 * '<S34>'  : 'final_PID/PID Controller/Ideal P Gain/Passthrough'
 * '<S35>'  : 'final_PID/PID Controller/Ideal P Gain Fdbk/Disabled'
 * '<S36>'  : 'final_PID/PID Controller/Integrator/Discrete'
 * '<S37>'  : 'final_PID/PID Controller/Integrator ICs/Internal IC'
 * '<S38>'  : 'final_PID/PID Controller/N Copy/Disabled'
 * '<S39>'  : 'final_PID/PID Controller/N Gain/Internal Parameters'
 * '<S40>'  : 'final_PID/PID Controller/P Copy/Disabled'
 * '<S41>'  : 'final_PID/PID Controller/Parallel P Gain/Internal Parameters'
 * '<S42>'  : 'final_PID/PID Controller/Reset Signal/Disabled'
 * '<S43>'  : 'final_PID/PID Controller/Saturation/Enabled'
 * '<S44>'  : 'final_PID/PID Controller/Saturation Fdbk/Disabled'
 * '<S45>'  : 'final_PID/PID Controller/Sum/Sum_PID'
 * '<S46>'  : 'final_PID/PID Controller/Sum Fdbk/Disabled'
 * '<S47>'  : 'final_PID/PID Controller/Tracking Mode/Disabled'
 * '<S48>'  : 'final_PID/PID Controller/Tracking Mode Sum/Passthrough'
 * '<S49>'  : 'final_PID/PID Controller/Tsamp - Integral/TsSignalSpecification'
 * '<S50>'  : 'final_PID/PID Controller/Tsamp - Ngain/Passthrough'
 * '<S51>'  : 'final_PID/PID Controller/postSat Signal/Forward_Path'
 * '<S52>'  : 'final_PID/PID Controller/preInt Signal/Internal PreInt'
 * '<S53>'  : 'final_PID/PID Controller/preSat Signal/Forward_Path'
 */
#endif                                 /* final_PID_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
