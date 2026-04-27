/*
 * File: STM32_LED.h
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

#ifndef STM32_LED_h_
#define STM32_LED_h_
#ifndef STM32_LED_COMMON_INCLUDES_
#define STM32_LED_COMMON_INCLUDES_
#include "rtwtypes.h"
#endif                                 /* STM32_LED_COMMON_INCLUDES_ */

#include "STM32_LED_types.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Block states (default storage) for system '<Root>' */
typedef struct {
  uint8_T is_active_c3_STM32_LED;      /* '<Root>/LED_State' */
  uint8_T is_c3_STM32_LED;             /* '<Root>/LED_State' */
  uint8_T temporalCounter_i1;          /* '<Root>/LED_State' */
} DW_STM32_LED_T;

/* Real-time Model Data Structure */
struct tag_RTM_STM32_LED_T {
  const char_T * volatile errorStatus;
};

/* Block states (default storage) */
extern DW_STM32_LED_T STM32_LED_DW;

/*
 * Exported Global Signals
 *
 * Note: Exported global signals are block signals with an exported global
 * storage class designation.  Code generation will declare the memory for
 * these signals and export their symbols.
 *
 */
extern uint8_T LEDOutput;              /* '<Root>/Output' */

/* Model entry point functions */
extern void STM32_LED_initialize(void);
extern void STM32_LED_step(void);
extern void STM32_LED_terminate(void);

/* Real-time Model object */
extern RT_MODEL_STM32_LED_T *const STM32_LED_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<Root>/Scope' : Unused code path elimination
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
 * '<Root>' : 'STM32_LED'
 * '<S1>'   : 'STM32_LED/LED_State'
 */
#endif                                 /* STM32_LED_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
