/*
 * it.c
 *
 *  Created on: Apr 7, 2026
 *      Author: zakia
 */
#include "main.h"
extern TIM_HandleTypeDef htim2;

void  SysTick_Handler()
{

	HAL_IncTick();
	HAL_SYSTICK_IRQHandler();

}

void TIM2_IRQHandler()
{
  HAL_TIM_IRQHandler(&htim2);
}
