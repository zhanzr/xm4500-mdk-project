#ifndef __BOARD_LED_H__
#define __BOARD_LED_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "xmc_gpio.h"

int32_t LED_Initialize(void);
int32_t LED_Uninitialize(void);
int32_t LED_On(uint32_t num);
int32_t LED_Off(uint32_t num);
int32_t LED_Toggle(uint32_t num);

#ifdef __cplusplus
}
#endif

#endif // __BOARD_LED_H__
