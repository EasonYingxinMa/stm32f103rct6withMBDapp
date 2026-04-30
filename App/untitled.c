/*
 * File: untitled.c
 *
 * Code generated for Simulink model 'untitled'.
 *
 * Model version                  : 1.11
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Thu Apr 30 13:28:22 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "untitled.h"
#include "rtwtypes.h"

/* Named constants for Chart: '<Root>/LEDState' */
#define untitled_IN_LedDark            ((uint8_T)1U)
#define untitled_IN_LedLight           ((uint8_T)2U)

/* Exported block signals */
uint16_T LedOutput;                    /* '<Root>/LEDState' */

/* Exported data definition */

/* Data with Exported storage */
uint8_T untitled_is_active_c3_untitled;/* '<Root>/LEDState' */
uint8_T untitled_is_c3_untitled;       /* '<Root>/LEDState' */

/* Real-time model */
static RT_MODEL_untitled_T untitled_M_;
RT_MODEL_untitled_T *const untitled_M = &untitled_M_;

/* Model step function */
void untitled_step(void)
{
  int32_T qY;

  /* Chart: '<Root>/LEDState' */
  if (untitled_is_active_c3_untitled == 0U) {
    untitled_is_active_c3_untitled = 1U;
    untitled_is_c3_untitled = untitled_IN_LedLight;
    LedOutput = 0U;
  } else if ((uint32_T)untitled_is_c3_untitled == untitled_IN_LedDark) {
    if (LedOutput <= 1U) {
      untitled_is_c3_untitled = untitled_IN_LedLight;
      LedOutput = 0U;
    } else {
      qY = (int32_T)(uint32_T)((uint32_T)LedOutput -
        /*MW:operator MISRA2012:D4.1 CERT-C:INT30-C 'Justifying MISRA C rule violation'*/
        /*MW:OvSatOk*/ 1U);
      if ((int32_T)(uint32_T)((uint32_T)LedOutput - 1U) > (int32_T)LedOutput) {
        qY = 0;
      }

      LedOutput = (uint16_T)qY;
    }

    /* case IN_LedLight: */
  } else if (LedOutput >= 999U) {
    untitled_is_c3_untitled = untitled_IN_LedDark;
  } else {
    LedOutput = (uint16_T)(int32_T)((int32_T)LedOutput + 1);
  }

  /* End of Chart: '<Root>/LEDState' */
}

/* Model initialize function */
void untitled_initialize(void)
{
  /* (no initialization code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
