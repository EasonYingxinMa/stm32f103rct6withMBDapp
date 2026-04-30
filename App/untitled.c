/*
 * File: untitled.c
 *
 * Code generated for Simulink model 'untitled'.
 *
 * Model version                  : 1.7
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Wed Apr 29 10:39:55 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "untitled.h"
#include "rtwtypes.h"

/* Named constants for Chart: '<Root>/LEDState' */
#define untitled_IN_LED_OFF            ((uint8_T)1U)
#define untitled_IN_LED_ON             ((uint8_T)2U)

/* Exported block signals */
uint8_T LedOutput;                     /* '<Root>/LEDState' */

/* Exported data definition */

/* Data with Exported storage */
uint8_T untitled_is_active_c3_untitled;/* '<Root>/LEDState' */
uint8_T untitled_is_c3_untitled;       /* '<Root>/LEDState' */
uint16_T untitled_temporalCounter_i1;  /* '<Root>/LEDState' */

/* Real-time model */
static RT_MODEL_untitled_T untitled_M_;
RT_MODEL_untitled_T *const untitled_M = &untitled_M_;

/* Model step function */
void untitled_step(void)
{
  /* Chart: '<Root>/LEDState' */
  if (untitled_temporalCounter_i1 < 511U) {
    untitled_temporalCounter_i1 = (uint16_T)(int32_T)((int32_T)
      untitled_temporalCounter_i1 + 1);
  }

  if (untitled_is_active_c3_untitled == 0U) {
    untitled_is_active_c3_untitled = 1U;
    untitled_temporalCounter_i1 = 0U;
    untitled_is_c3_untitled = untitled_IN_LED_ON;
    LedOutput = ((uint8_T)LED_ON);
  } else if ((uint32_T)untitled_is_c3_untitled == untitled_IN_LED_OFF) {
    LedOutput = LED_OFF ? (uint8_T)1 : (uint8_T)0;
    if (untitled_temporalCounter_i1 >= 500U) {
      untitled_temporalCounter_i1 = 0U;
      untitled_is_c3_untitled = untitled_IN_LED_ON;
      LedOutput = ((uint8_T)LED_ON);
    }
  } else {
    /* case IN_LED_ON: */
    LedOutput = ((uint8_T)LED_ON);
    if (untitled_temporalCounter_i1 >= 500U) {
      untitled_temporalCounter_i1 = 0U;
      untitled_is_c3_untitled = untitled_IN_LED_OFF;
      LedOutput = LED_OFF ? (uint8_T)1 : (uint8_T)0;
    }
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
