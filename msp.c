/*
 * msp.c
 *
 *  Created on: Feb 17, 2026
 *      Author: zakia
 */
#include "main.h"

 void HAL_MspInit(void)
{
  ////three things have to be done

	///1. set the priority grouping
	    HAL_NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4);

	///2. Enable the required system level exception for the mx processor
	  SCB->SHCSR |= (0x7 << 16);

	///3. Configure the priority for the system exception
	  HAL_NVIC_SetPriority(  MemoryManagement_IRQn, 0, 0);
	  HAL_NVIC_SetPriority(  UsageFault_IRQn, 0, 0);
	  HAL_NVIC_SetPriority(  BusFault_IRQn  , 0, 0);

}

 void HAL_TIM_OC_MspInit(TIM_HandleTypeDef* htim)
 {
	 GPIO_InitTypeDef timgpio;
	 __HAL_RCC_TIM2_CLK_ENABLE();
	 __HAL_RCC_GPIOA_CLK_ENABLE();


	 timgpio.Mode = GPIO_MODE_AF_PP;
	 timgpio.Pin = GPIO_PIN_0;
	 timgpio.Pull = GPIO_NOPULL;
	 timgpio.Speed = GPIO_SPEED_HIGH;

	 HAL_GPIO_Init(GPIOA, &timgpio);

	 timgpio.Pin = GPIO_PIN_1;
	 HAL_GPIO_Init(GPIOA, &timgpio);

	 timgpio.Pin = GPIO_PIN_2;
	 HAL_GPIO_Init(GPIOA, &timgpio);

	 timgpio.Pin = GPIO_PIN_3;
	 HAL_GPIO_Init(GPIOA, &timgpio);

	 HAL_NVIC_SetPriority(TIM2_IRQn,0 , 0);
	 HAL_NVIC_EnableIRQ(TIM2_IRQn);



 }


