/*
 * File: Phanh_Dien_Tu.h
 *
 * Code generated for Simulink model 'Phanh_Dien_Tu'.
 *
 * Model version                  : 1.6
 * Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
 * C/C++ source code generated on : Mon Jun 22 20:56:42 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef Phanh_Dien_Tu_h_
#define Phanh_Dien_Tu_h_
#ifndef Phanh_Dien_Tu_COMMON_INCLUDES_
#define Phanh_Dien_Tu_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "math.h"
#endif                                 /* Phanh_Dien_Tu_COMMON_INCLUDES_ */

#include "Phanh_Dien_Tu_types.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real_T DiscreteFilter_states;        /* '<Root>/Discrete Filter' */
} DW_Phanh_Dien_Tu_T;

/* Constant parameters (default storage) */
typedef struct {
  /* Expression: [0 8 25 50 75 100]
   * Referenced by: '<Root>/1-D Lookup Table'
   */
  real_T uDLookupTable_tableData[6];

  /* Expression: [0 20 40 60 80 100]
   * Referenced by: '<Root>/1-D Lookup Table'
   */
  real_T uDLookupTable_bp01Data[6];
} ConstP_Phanh_Dien_Tu_T;

/* External inputs (root inport signals with default storage) */
typedef struct {
  real_T Ban_Dap_Phanh;                /* '<Root>/    Ban_Dap_Phanh' */
} ExtU_Phanh_Dien_Tu_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real_T Lenh_Phanh;                   /* '<Root>/Lenh_Phanh' */
} ExtY_Phanh_Dien_Tu_T;

/* Real-time Model Data Structure */
struct tag_RTM_Phanh_Dien_Tu_T {
  const char_T * volatile errorStatus;
};

/* Block states (default storage) */
extern DW_Phanh_Dien_Tu_T Phanh_Dien_Tu_DW;

/* External inputs (root inport signals with default storage) */
extern ExtU_Phanh_Dien_Tu_T Phanh_Dien_Tu_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_Phanh_Dien_Tu_T Phanh_Dien_Tu_Y;

/* Constant parameters (default storage) */
extern const ConstP_Phanh_Dien_Tu_T Phanh_Dien_Tu_ConstP;

/* Model entry point functions */
extern void Phanh_Dien_Tu_initialize(void);
extern void Phanh_Dien_Tu_step(void);
extern void Phanh_Dien_Tu_terminate(void);

/* Real-time Model object */
extern RT_MODEL_Phanh_Dien_Tu_T *const Phanh_Dien_Tu_M;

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
 * '<Root>' : 'Phanh_Dien_Tu'
 */
#endif                                 /* Phanh_Dien_Tu_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
