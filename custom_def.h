#ifndef __CUSTOM_DEF_H__
#define __CUSTOM_DEF_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef HZ
#define HZ 1000
#endif

#define TEST_BAUDRATE (256000)

#define TEST_LOOP_N 10000

#define LED1 P1_1
#define LED2 P1_0

#ifdef __cplusplus
}
#endif

#endif // __CUSTOM_DEF_H__
