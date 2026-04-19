/*
 * main.c
 *
 *  Created on: Feb 18, 2026
 *      Author: zakia
 */
#include "main.h"
#include "string.h"
#include "main.h"
#include "ctype.h"
#include <stdio.h>

void USART_INIT(void);
void Error_Handle(void);
void PLL_CLKConfig(uint8_t clkspeed);
void TIM_INIT(void);

uint32_t pulse1 = 12000;
uint32_t pulse2 = 6000;
uint32_t pulse3 = 3000;
uint32_t pulse4 = 500;




TIM_HandleTypeDef htim2;





int main()
{
	HAL_Init();


	PLL_CLKConfig(clkspeed_24);

    TIM_INIT();


    HAL_TIM_OC_Start_IT(&htim2, TIM_CHANNEL_1);
    HAL_TIM_OC_Start_IT(&htim2, TIM_CHANNEL_2);
    HAL_TIM_OC_Start_IT(&htim2, TIM_CHANNEL_3);
    HAL_TIM_OC_Start_IT(&htim2, TIM_CHANNEL_4);


while(1);



}


void PLL_CLKConfig(uint8_t clkspeed)
{
	RCC_OscInitTypeDef osc_init;
	RCC_ClkInitTypeDef clk_init;

	memset(&osc_init, 0, sizeof(osc_init));
	memset(&clk_init, 0, sizeof(clk_init));

	osc_init.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	osc_init.HSEState = RCC_HSE_ON;
	osc_init.PLL.PLLSource =  RCC_PLLSOURCE_HSE;
	osc_init.PLL.PLLState = RCC_PLL_ON;

	uint8_t flash;
	switch (clkspeed)
		{
	case clkspeed_24: {
		osc_init.PLL.PLLMUL = RCC_PLL_MUL3;

		  clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
		  clk_init.ClockType =  RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | \
				                   RCC_CLOCKTYPE_PCLK2 |  RCC_CLOCKTYPE_SYSCLK;

		  clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
		  clk_init.APB1CLKDivider = RCC_HCLK_DIV1;
		  clk_init.APB2CLKDivider = RCC_HCLK_DIV1;
		  flash = FLASH_LATENCY_0;
		break;
	               }
	case clkspeed_48 : {
		osc_init.PLL.PLLMUL = RCC_PLL_MUL4;

		  clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
				  clk_init.ClockType =  RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | \
						                   RCC_CLOCKTYPE_PCLK2 |  RCC_CLOCKTYPE_SYSCLK;

				  clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
				  clk_init.APB1CLKDivider = RCC_HCLK_DIV2;
				  clk_init.APB2CLKDivider = RCC_HCLK_DIV1;
				  flash = FLASH_LATENCY_1;
				break;
	}

	case clkspeed_72 : {
			osc_init.PLL.PLLMUL = RCC_PLL_MUL9;


			  clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
							  clk_init.ClockType =  RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | \
									                   RCC_CLOCKTYPE_PCLK2 |  RCC_CLOCKTYPE_SYSCLK;

							  clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
							  clk_init.APB1CLKDivider = RCC_HCLK_DIV4;
							  clk_init.APB2CLKDivider = RCC_HCLK_DIV2;
							  flash = FLASH_LATENCY_2;
							break;
					break;
		}
		}


	if ( HAL_RCC_OscConfig(&osc_init) != HAL_OK)
	{

		Error_Handle();
	}



	if (HAL_RCC_ClockConfig(&clk_init, flash) != HAL_OK)
	{
		Error_Handle();
	}

	HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq()/1000);
	HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);

}





void Error_Handle(void)
{
  while(1);
}

void SysClkConfig()
{

}

void TIM_INIT(void)
{
   TIM_OC_InitTypeDef tim2oc;
   htim2.Instance = TIM2;
   htim2.Init.Period = 0XFFFFFFFF;
   htim2.Init.Prescaler = 1;

   HAL_TIM_OC_Init(&htim2);

   tim2oc.OCMode = TIM_OCMODE_TOGGLE;
   tim2oc.OCPolarity = TIM_OCPOLARITY_HIGH ;
   tim2oc.Pulse = pulse1;

   HAL_TIM_OC_ConfigChannel(&htim2, &tim2oc, TIM_CHANNEL_1);

   tim2oc.Pulse = pulse2;

   HAL_TIM_OC_ConfigChannel(&htim2, &tim2oc, TIM_CHANNEL_2);
   tim2oc.Pulse = pulse3;

   HAL_TIM_OC_ConfigChannel(&htim2, &tim2oc, TIM_CHANNEL_3);
   tim2oc.Pulse = pulse4;

   HAL_TIM_OC_ConfigChannel(&htim2, &tim2oc, TIM_CHANNEL_4);



}

uint32_t captured;
void HAL_TIM_OC_DelayElapsedCallback(TIM_HandleTypeDef* htim)
{

	if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1)
	{
		captured = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);
		__HAL_TIM_SET_COMPARE(htim, TIM_CHANNEL_1, captured+pulse1);

	}

	if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_2)
		{
			captured = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_2);
			__HAL_TIM_SET_COMPARE(htim, TIM_CHANNEL_2, captured+pulse2);

		}

	if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_3)
		{
			captured = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_3);
			__HAL_TIM_SET_COMPARE(htim, TIM_CHANNEL_3, captured+pulse1);

		}

	if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_4)
		{
			captured = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_4);
			__HAL_TIM_SET_COMPARE(htim, TIM_CHANNEL_4, captured+pulse1);

		}


}





