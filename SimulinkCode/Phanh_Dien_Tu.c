/*
 * File: Phanh_Dien_Tu.c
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

#include "Phanh_Dien_Tu.h"
#include "Phanh_Dien_Tu_private.h"

/* Block states (default storage) */
DW_Phanh_Dien_Tu_T Phanh_Dien_Tu_DW;

/* External inputs (root inport signals with default storage) */
ExtU_Phanh_Dien_Tu_T Phanh_Dien_Tu_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_Phanh_Dien_Tu_T Phanh_Dien_Tu_Y;

/* Real-time model */
static RT_MODEL_Phanh_Dien_Tu_T Phanh_Dien_Tu_M_;
RT_MODEL_Phanh_Dien_Tu_T *const Phanh_Dien_Tu_M = &Phanh_Dien_Tu_M_;
real_T look1_binlxpw(real_T u0, const real_T bp0[], const real_T table[],
                     uint32_T maxIndex)
{
  real_T frac;
  real_T yL_0d0;
  uint32_T iLeft;

  /* Column-major Lookup 1-D
     Search method: 'binary'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Linear'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Linear'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u0 <= bp0[0U]) {
    iLeft = 0U;
    frac = (u0 - bp0[0U]) / (bp0[1U] - bp0[0U]);
  } else if (u0 < bp0[maxIndex]) {
    uint32_T bpIdx;
    uint32_T iRght;

    /* Binary Search */
    bpIdx = maxIndex >> 1U;
    iLeft = 0U;
    iRght = maxIndex;
    while (iRght - iLeft > 1U) {
      if (u0 < bp0[bpIdx]) {
        iRght = bpIdx;
      } else {
        iLeft = bpIdx;
      }

      bpIdx = (iRght + iLeft) >> 1U;
    }

    frac = (u0 - bp0[iLeft]) / (bp0[iLeft + 1U] - bp0[iLeft]);
  } else {
    iLeft = maxIndex - 1U;
    frac = (u0 - bp0[maxIndex - 1U]) / (bp0[maxIndex] - bp0[maxIndex - 1U]);
  }

  /* Column-major Interpolation 1-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'off'
     Overflow mode: 'portable wrapping'
   */
  yL_0d0 = table[iLeft];
  return (table[iLeft + 1U] - yL_0d0) * frac + yL_0d0;
}

/* Model step function */
void Phanh_Dien_Tu_step(void)
{
  /* DiscreteFilter: '<Root>/Discrete Filter' incorporates:
   *  Inport: '<Root>/    Ban_Dap_Phanh'
   */
  Phanh_Dien_Tu_DW.DiscreteFilter_states = Phanh_Dien_Tu_U.Ban_Dap_Phanh - -0.5 *
    Phanh_Dien_Tu_DW.DiscreteFilter_states;

  /* Outport: '<Root>/Lenh_Phanh' incorporates:
   *  DiscreteFilter: '<Root>/Discrete Filter'
   *  Lookup_n-D: '<Root>/1-D Lookup Table'
   */
  Phanh_Dien_Tu_Y.Lenh_Phanh = look1_binlxpw(0.5 *
    Phanh_Dien_Tu_DW.DiscreteFilter_states,
    Phanh_Dien_Tu_ConstP.uDLookupTable_bp01Data,
    Phanh_Dien_Tu_ConstP.uDLookupTable_tableData, 5U);
}

/* Model initialize function */
void Phanh_Dien_Tu_initialize(void)
{
  /* (no initialization code required) */
}

/* Model terminate function */
void Phanh_Dien_Tu_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
