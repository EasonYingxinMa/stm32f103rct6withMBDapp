/*
 * File: STM32_LED.c
 *
 * Code generated for Simulink model 'STM32_LED'.
 *
 * Model version                  : 1.6
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Mon Apr 27 17:00:45 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "STM32_LED.h"
#include "rtwtypes.h"

/* Named constants for Chart: '<Root>/LED_State' */
#define STM32_LED_IN_LED_OFF           ((uint8_T)1U)
#define STM32_LED_IN_LED_ON            ((uint8_T)2U)

/* Exported block signals */
uint8_T LEDOutput;                     /* '<Root>/Output' */

/* Block states (default storage) */
DW_STM32_LED_T STM32_LED_DW;

/* Real-time model */
static RT_MODEL_STM32_LED_T STM32_LED_M_;
RT_MODEL_STM32_LED_T *const STM32_LED_M = &STM32_LED_M_;

/* Model step function */
void STM32_LED_step(void)
{
  /* Chart: '<Root>/LED_State' */
  if (STM32_LED_DW.temporalCounter_i1 < 63) {
    STM32_LED_DW.temporalCounter_i1++;
  }

  if (STM32_LED_DW.is_active_c3_STM32_LED == 0) {
    STM32_LED_DW.is_active_c3_STM32_LED = 1U;
    STM32_LED_DW.temporalCounter_i1 = 0U;
    STM32_LED_DW.is_c3_STM32_LED = STM32_LED_IN_LED_ON;

    /* Outport: '<Root>/Output' */
    LEDOutput = 0U;
  } else if (STM32_LED_DW.is_c3_STM32_LED == STM32_LED_IN_LED_OFF) {
    /* Outport: '<Root>/Output' */
    LEDOutput = 1U;
    if (STM32_LED_DW.temporalCounter_i1 >= 50) {
      STM32_LED_DW.temporalCounter_i1 = 0U;
      STM32_LED_DW.is_c3_STM32_LED = STM32_LED_IN_LED_ON;

      /* Outport: '<Root>/Output' */
      LEDOutput = 0U;
    }
  } else {
    /* Outport: '<Root>/Output' */
    /* case IN_LED_ON: */
    LEDOutput = 0U;
    if (STM32_LED_DW.temporalCounter_i1 >= 50) {
      STM32_LED_DW.temporalCounter_i1 = 0U;
      STM32_LED_DW.is_c3_STM32_LED = STM32_LED_IN_LED_OFF;

      /* Outport: '<Root>/Output' */
      LEDOutput = 1U;
    }
  }

  /* End of Chart: '<Root>/LED_State' */
}

/* Model initialize function */
void STM32_LED_initialize(void)
{
  /* (no initialization code required) */
}

/* Model terminate function */
void STM32_LED_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
