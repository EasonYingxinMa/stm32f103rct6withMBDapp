#ifndef __FREE_RTOS_DEMO_H
#define __FREE_RTOS_DEMO_H

#include "freertos.h"
#include "task.h"
#include "usart.h"
#include "main.h"
#include "untitled.h"
#include "tim.h"
#include "stm32f1xx_hal_tim.h"

void freeRTOSStart(void);

void getKeyxPressedStatus(uint16_t GPIOx, uint8_t keyxStatus);

#endif /* __FREE_RTOS_DEMO_H */

