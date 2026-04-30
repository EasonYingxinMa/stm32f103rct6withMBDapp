/*
 * FreeRTOS Kernel V10.4.6 
 */
/**
  ******************************************************************************
  * @file           : freeRTOS_demo.c
  * @brief          : FreeRTOS demo program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2020 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
#include "freeRTOS_demo.h"

/*创建任务从这里开始*/
//Task1 动态创建闪灯任务
#define TASK1_STACK_SIZE 128
#define TASK1_PRIORITY   4

TaskHandle_t xTask1Handle;

void task1LED4handler(void *pvParameters);

//Task2 静态创建闪灯任务
#define TASK2_STACK_SIZE 128
#define TASK2_PRIORITY   3

TaskHandle_t xTask2Handle;
StackType_t task2Stack[TASK2_STACK_SIZE];
StaticTask_t task2TCBBuffer;

void task2LED5handler(void *pvParameters);

//Task3 动态创建按键删除任务
#define TASK3_STACK_SIZE 128
#define TASK3_PRIORITY   2

TaskHandle_t xTask3Handle;
static uint8_t key1PressedStatus = 0;
static uint8_t key2PressedStatus = 0;

void task3DeleteHandler(void *pvParameters);

//Idle Task 静态创建空闲任务
#define IDLE_TASK_STACK_SIZE 128
StackType_t idleTaskStack[IDLE_TASK_STACK_SIZE];
StaticTask_t idleTaskTCBBuffer;

/*创建任务结束 */

/*软件延时函数*/
void usDelay(uint32_t ulTicksToDelay)
{
    // Implementation for software delay
    uint32_t timer = ulTicksToDelay * 72/9; // Convert microseconds to timer ticks
    for(uint32_t i = 0; i < timer; i++)
    {
        // 占时空
        __NOP();
    }
}

void freeRTOSStart(void)
{
    printf("Hello, FreeRTOS !\r\n");
    
    //创建任务
    xTaskCreate(task1LED4handler, "Task1", TASK1_STACK_SIZE, NULL, TASK1_PRIORITY, &xTask1Handle);
    xTask2Handle = xTaskCreateStatic(task2LED5handler, "Task2", TASK2_STACK_SIZE, NULL, TASK2_PRIORITY, task2Stack, &task2TCBBuffer);
    xTaskCreate(task3DeleteHandler, "Task3", TASK3_STACK_SIZE, NULL, TASK3_PRIORITY, &xTask3Handle);

    vTaskStartScheduler();
}


/*Task1 Handler*/
void task1LED4handler(void *pvParameters)
{
    while(1)
    {
        //printf("This is Task1 !\r\n");
        //HAL_GPIO_TogglePin(LED4_GPIO_Port, LED4_Pin);
        //写入LED4灯的状态等于MBD生成代码  
        untitled_step();
        //设置tim2 chanal 2的占空比
		printf("LedOutput = %d",LedOutput);
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, LedOutput);
        
        //LED4灯的状态等于MBD生成代码 
        // if(LedOutput)
        // {
        //     HAL_GPIO_WritePin(LED4_GPIO_Port, LED4_Pin,GPIO_PIN_SET);
        // }
        // else
        // {
        //     HAL_GPIO_WritePin(LED4_GPIO_Port, LED4_Pin,GPIO_PIN_RESET);
        // }


        vTaskDelay(1);
    }
}
/* Task2 Handler */
void task2LED5handler(void *pvParameters)
{
    while(1)
    {
        printf("This is Task2 !\r\n");
        HAL_GPIO_TogglePin(LED5_GPIO_Port, LED5_Pin);
        vTaskDelay(5000);
    }
}

/* Task3 Handler */ 
void task3DeleteHandler(void *pvParameters)
{
    while(1)
    {
        printf("This is Task3 !\r\n");
        if(key1PressedStatus == GPIO_PIN_SET)
        {
            //vTaskDelete(xTask1Handle);
            //进入临界区
            printf("Key1 is pressed !\r\n");
            taskENTER_CRITICAL();
            printf("进入了临界区!\r\n");
            //软件延时5s
            usDelay(10000000);
            //退出临界区
            taskEXIT_CRITICAL();
            printf("退出了临界区!\r\n");
            key1PressedStatus = GPIO_PIN_RESET;
        }
        else if(key2PressedStatus == GPIO_PIN_SET)
        {
            //vTaskDelete(xTask2Handle);
            printf("Key2 is pressed !\r\n");
            //获取任务优先级
            uint8_t task3Priority = uxTaskPriorityGet(xTask3Handle);
            printf("Task3 priority is %d !\r\n", task3Priority);
            //修改任务优先级
            vTaskPrioritySet(xTask3Handle, task3Priority + 1);
            printf("Task3 priority is now %d!\r\n", uxTaskPriorityGet(xTask3Handle));
            //挂起调度器
            vTaskSuspendAll();
            printf("挂起了调度器!\r\n");
            usDelay(10000000);
            //恢复调度器
            printf("恢复调度器!\r\n");
            xTaskResumeAll();


            key2PressedStatus = GPIO_PIN_RESET;
        }
        else
        {
            printf("No key is pressed !\r\n");
        }
        vTaskDelay(500);
    }
}

/**
 * @brief This function is called by interrupet service routines to get the key1 preessed status
 * @parm1 GPIO，
 * @pram2 key
 */
void getKeyxPressedStatus(uint16_t GPIOx, uint8_t keyxStatus)
{
    uint16_t GPIO_Pin = GPIOx;
    if(GPIO_Pin == KEY1_IT_Pin)
    {
        printf("KEY1 is pressed !\r\n");
        key1PressedStatus = keyxStatus;
    }
    else if(GPIO_Pin == KEY2_IT_Pin)
    {
        printf("KEY2 is pressed !\r\n");
        key2PressedStatus = keyxStatus;
    }
    
}


/**
 * task.h
 * @code{c}
 * void vApplicationGetIdleTaskMemory( StaticTask_t ** ppxIdleTaskTCBBuffer, StackType_t ** ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize )
 * @endcode
 *
 * This function is used to provide a statically allocated block of memory to FreeRTOS to hold the Idle Task TCB.  This function is required when
 * configSUPPORT_STATIC_ALLOCATION is set.  For more information see this URI: https://www.FreeRTOS.org/a00110.html#configSUPPORT_STATIC_ALLOCATION
 *
 * @param ppxIdleTaskTCBBuffer A handle to a statically allocated TCB buffer
 * @param ppxIdleTaskStackBuffer A handle to a statically allocated Stack buffer for the idle task
 * @param pulIdleTaskStackSize A pointer to the number of elements that will fit in the allocated stack buffer
 */
    void vApplicationGetIdleTaskMemory( StaticTask_t ** ppxIdleTaskTCBBuffer,
                                        StackType_t ** ppxIdleTaskStackBuffer,
                                        uint32_t * pulIdleTaskStackSize )
                                        {
                                            *ppxIdleTaskTCBBuffer = &idleTaskTCBBuffer;
                                            *ppxIdleTaskStackBuffer = idleTaskStack;
                                            *pulIdleTaskStackSize = IDLE_TASK_STACK_SIZE;
                                        }


/******************* (C) COPYRIGHT STMicroelectronics *****END OF FILE****/

