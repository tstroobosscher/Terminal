#include <stdbool.h>

#include "stm32l4xx_hal.h"
#include "stm32l4xx_nucleo_32.h"

#include "clock.h"
#include "error.h"


void SysTick_Handler(void)
{
	HAL_IncTick();
}

int main() {
  HAL_Init();

  SystemClock_Config();

  BSP_LED_Init(LED3);
  
  while (true) {
    BSP_LED_Toggle(LED3);
    HAL_Delay(100);
    BSP_LED_Toggle(LED3);
    HAL_Delay(100);
    BSP_LED_Toggle(LED3);
    HAL_Delay(100);
    BSP_LED_Toggle(LED3);
    HAL_Delay(500);
  }

  return 0;
}
