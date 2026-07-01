#ifndef __CUSTOM_DEF_H__
#define __CUSTOM_DEF_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "xmc_gpio.h"

#ifndef HZ
#define HZ 1000
#endif

#define TEST_BAUDRATE (256000)

#define TEST_LOOP_N 10000

/* GPIO Pin identifier */
typedef struct _GPIO_PIN {
  XMC_GPIO_PORT_t *port;
  uint8_t pin;
} GPIO_PIN;



#ifdef __cplusplus
}
#endif

#endif // __CUSTOM_DEF_H__
