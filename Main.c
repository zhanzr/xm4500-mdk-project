/*
 * Copyright (C) 2014 Infineon Technologies AG. All rights reserved.
 *
 * Infineon Technologies AG (Infineon) is supplying this software for use with
 * Infineon's microcontrollers.
 * This file can be freely distributed within development tools that are
 * supporting such microcontrollers.
 *
 * THIS SOFTWARE IS PROVIDED "AS IS". NO WARRANTIES, WHETHER EXPRESS, IMPLIED
 * OR STATUTORY, INCLUDING, BUT NOT LIMITED TO, IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE APPLY TO THIS SOFTWARE.
 * INFINEON SHALL NOT, IN ANY CIRCUMSTANCES, BE LIABLE FOR SPECIAL, INCIDENTAL,
 * OR CONSEQUENTIAL DAMAGES, FOR ANY REASON WHATSOEVER.
 *
 */

/**
 * @file
 * @date 04 Dec, 2014
 * @version 1.0.0
 *
 * @brief XMC4500 Relax kit GPIO toggle example
 *
 * GPIO toggle example flashes the leds of the board with a periodic rate.
 * LED1 is connected to P1.1
 * LED2 is connected to P1.0
 *
 * History <br>
 *
 * Version 1.0.0 Initial <br>
 *
 */

#include "Driver_USART.h"
#include "custom_def.h"

#include "Board_Buttons.h"
#include "Board_LED.h"

#include <xmc_scu.h>

#include <arm_math.h>

#include "EventRecorder.h"
#include "RTE_Components.h"

#include "FreeRTOS.h"
#include "queue.h"
#include "semphr.h"
#include "task.h"
#include "timers.h"

#include "low_pass_filter.h"
#include "sine_generator.h"

#define TICKS_WAIT 500

/* USART Driver */
extern ARM_DRIVER_USART Driver_USART2;
static ARM_DRIVER_USART *UARTdrv = &Driver_USART2;
static uint8_t cmd;

uint8_t g_tmp_uart_rx_buf;

volatile uint32_t tmpDts;
volatile float tmpCel;
volatile float tmpV13;
volatile float tmpV33;

#define SIGNAL_AMPLIT 5.0
static __IO float tmp_ms_cycle;
static __IO float signal_1;
static __IO float signal_2;
static __IO float signal_3;
static __IO float signal_4;

static double special_value;

volatile uint32_t g_ticks;

//void SysTick_Handler(void) {
//	++ g_ticks;
//}

void myUART_callback(uint32_t event) {
  switch (event) {
  case ARM_USART_EVENT_RECEIVE_COMPLETE:
    UARTdrv->Receive(&g_tmp_uart_rx_buf, 1);
    break;

  case ARM_USART_EVENT_TRANSFER_COMPLETE:
  case ARM_USART_EVENT_SEND_COMPLETE:
  case ARM_USART_EVENT_TX_COMPLETE:
    __nop();
    break;

  case ARM_USART_EVENT_RX_TIMEOUT:
    __nop(); /* Error: Call debugger or replace with custom error handling */
    break;

  case ARM_USART_EVENT_RX_OVERFLOW:
  case ARM_USART_EVENT_TX_UNDERFLOW:
    __nop(); /* Error: Call debugger or replace with custom error handling */
    break;
  }
}

TaskHandle_t g_filter_task_handle;
TaskHandle_t g_disturb_gen_task_handle;
TaskHandle_t g_noise_gen_task_handle;
TaskHandle_t g_sine_gen_task_handle;
TaskHandle_t g_sync_task_handle;
TaskHandle_t g_led_task_handle;

//-------- <<< Use Configuration Wizard in Context Menu >>> -----------------
//
// <e>Oscillator Configuration
// <i>This is a demonstration on how to use the Configuration Wizard to create
// an easy configuration menu.

#define ENABLE_CONFIG 1
// =============================
//   <o>Oscillator Sampling Frequency [Hz] <1000-10000>
//   <i> Set the oscillator sampling frequency.
//   <i> Default: 5000  (5 KHz)
#define SAMPLING_FREQ 1000 // generating task (5 KHz)

//   <o>Noise Frequency [Hz] <50-10000>
//   <i> Set the noise signal frequency.
//   <i> Default: 1500 Hz
#define NOISE_FREQ 50 // noise (2 KHz)

//   <o>Signal Frequency [Hz] <10-1000>
//   <i> Set the signal frequency.
//   <i> Default: 330 Hz
#define SIGNAL_FREQ 10 // disturbed signal (250 Hz)

// </e>
//------------- <<< end of configuration section >>> -----------------------

sine_generator_q15_t Signal_set;
sine_generator_q15_t Noise_set;

q15_t sine;
q15_t noise;
q15_t disturbed;
q15_t filtered;

/*
*********************************************************************
*
* Sine Generator task
*
*********************************************************************
*/

void sine_gen(void) {
  while (1) {
    xTaskNotifyWait(0x00, /* Don't clear any notification bits on entry. */
                    UINT32_MAX, /* Reset the notification value to 0 on exit. */
                    NULL, portMAX_DELAY); /* Block indefinitely. */
    sine = sine_calc_sample_q15(&Signal_set) / 2;

    xTaskNotify(g_noise_gen_task_handle, 0, eNoAction);
  }
}

/*
*********************************************************************
*
* Noise Sine Generator task
*
*********************************************************************
*/

void noise_gen(void) {
  while (1) {
    xTaskNotifyWait(0x00, /* Don't clear any notification bits on entry. */
                    UINT32_MAX, /* Reset the notification value to 0 on exit. */
                    NULL, portMAX_DELAY); /* Block indefinitely. */
    noise = sine_calc_sample_q15(&Noise_set) / 6;
    xTaskNotify(g_disturb_gen_task_handle, 0, eNoAction);
  }
}

/*
*********************************************************************
*
* 1st Disturb Generator task
*
* Adds Noise to Signal
*
*********************************************************************
*/

void disturb_gen(void) {
  while (1) {
    xTaskNotifyWait(0x00, /* Don't clear any notification bits on entry. */
                    UINT32_MAX, /* Reset the notification value to 0 on exit. */
                    NULL, portMAX_DELAY); /* Block indefinitely. */
    disturbed = sine + noise;
    xTaskNotify(g_filter_task_handle, 0, eNoAction);
  }
}

/*
*********************************************************************
*
* Filter task
*
* Extract Signal from disturbed signal by filtering out Noise
*
*********************************************************************
*/

void filter_tsk(void) {
  while (1) {
    xTaskNotifyWait(0x00, /* Don't clear any notification bits on entry. */
                    UINT32_MAX, /* Reset the notification value to 0 on exit. */
                    NULL, portMAX_DELAY); /* Block indefinitely. */
    filtered = low_pass_filter(&disturbed);
  }
}

/*
*********************************************************************
*
* Synchronization task
*
* Periodically starts the signal generation process
*
*********************************************************************
*/

void sync_tsk(void) {
  TickType_t xLastWakeTime;
  while (1) {
    xLastWakeTime = xTaskGetTickCount();
    xTaskNotify(g_sine_gen_task_handle, 0, eNoAction);
    vTaskDelayUntil(&xLastWakeTime, 1 / portTICK_PERIOD_MS);
  }
}

/* ========================================
   LED Toggle Task
   ======================================== */
void vLEDTask(void *pvParameters) {
  (void)pvParameters; /* Parameter not used */

  XMC_SCU_EnableTemperatureSensor();
  XMC_SCU_StartTemperatureMeasurement();

  while (1) {
    printf("\r\nticks: %llu\n", xTaskGetTickCount());

    // T_DTS = (RESULT - 605) / 2.05 [°C]
    tmpDts = XMC_SCU_GetTemperatureMeasurement();
    tmpCel = (tmpDts - 605) / 2.05;

    tmpV13 = XMC_SCU_POWER_GetEVR13Voltage();
    tmpV33 = XMC_SCU_POWER_GetEVR33Voltage();
    printf("%.1f\t%.2f %.2f\n", tmpCel, tmpV13, tmpV33);

//    LED_Toggle(0);
    LED_Toggle(1);

    XMC_SCU_StartTemperatureMeasurement();

    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

int main(void) {
  uint32_t tmp_cyccnt = 0;
  uint32_t tmp_cpicnt = 0;
  uint32_t tmp_exccnt = 0;
  uint32_t tmp_sleepcnt = 0;
  uint32_t tmp_lsucnt = 0;
  uint32_t tmp_foldcnt = 0;

  EventRecorderInitialize(EventRecordAll, 1);

  volatile uint32_t tmp_ticks;

  LED_Initialize();

  /* System timer configuration */
  //  SysTick_Config(SystemCoreClock / HZ);

  /*Initialize the UART driver */
  UARTdrv->Initialize(myUART_callback);
  /*Power up the UART peripheral */
  UARTdrv->PowerControl(ARM_POWER_FULL);
  /*Configure the USART to 9600 Bits/sec */
  UARTdrv->Control(ARM_USART_MODE_ASYNCHRONOUS | ARM_USART_DATA_BITS_8 |
                       ARM_USART_PARITY_NONE | ARM_USART_STOP_BITS_1,
                   TEST_BAUDRATE);

  /* Enable the Transmitter line */
  UARTdrv->Control(ARM_USART_CONTROL_TX, 1);

  printf("XMC4500 Test @ %u Hz\n", SystemCoreClock);
  printf("%u Hz, %08X, CM:%d, FPU_USED:%d\n", SystemCoreClock, SCB->CPUID,
         __CORTEX_M, __FPU_USED);
  printf("Boot Mode:%u\n", XMC_SCU_GetBootMode());

  // compute coefficients for IIR sine generators
  sine_generator_init_q15(&Signal_set, SIGNAL_FREQ, SAMPLING_FREQ);
  sine_generator_init_q15(&Noise_set, NOISE_FREQ, SAMPLING_FREQ);
  printf("Sine Generator Initialised\n\r");

  // initialize low pass filter
  low_pass_filter_init();
  printf("Low Pass Filter Initialised\n\r");

  // initialize the timing system to activate the four tasks
  // of the application program
  xTaskCreate((TaskFunction_t)filter_tsk, (const portCHAR *)"filter_tsk", 384,
              NULL, 2, &g_filter_task_handle);
  printf("filter_tsk Task Initialised\n\r");

  xTaskCreate((TaskFunction_t)disturb_gen, (const portCHAR *)"disturb_gen", 384,
              NULL, 2, &g_disturb_gen_task_handle);
  printf("disturb_gen Task Initialised\n\r");
  xTaskCreate((TaskFunction_t)noise_gen, (const portCHAR *)"noise_gen", 384,
              NULL, 2, &g_noise_gen_task_handle);
  printf("noise_gen Task Initialised\n\r");

  xTaskCreate((TaskFunction_t)sine_gen, (const portCHAR *)"sine_gen", 384, NULL,
              2, &g_sine_gen_task_handle);

  printf("sine_gen Task Initialised\n\r");
  xTaskCreate((TaskFunction_t)sync_tsk, (const portCHAR *)"sync_tsk", 384, NULL,
              2, &g_sync_task_handle);
  printf("sync_tsk Task Initialised\n\r");

  /* Create the LED toggle task */
  xTaskCreate(vLEDTask,                     /* Task function */
              (const portCHAR *)"LED Task", /* Task name (for debugging) */
              configMINIMAL_STACK_SIZE,     /* Stack size in words */
              NULL,                         /* Task parameters */
              tskIDLE_PRIORITY + 1,         /* Priority (above idle) */
              &g_led_task_handle
  );

  printf("Application Running\n\r");

  /* Start scheduler */
  vTaskStartScheduler();

  // Should never come here
  while (1) {
    printf("\r\nticks: %u\n", g_ticks);
    // T_DTS = (RESULT - 605) / 2.05 [°C]
    tmpDts = XMC_SCU_GetTemperatureMeasurement();
    tmpCel = (tmpDts - 605) / 2.05;

    tmpV13 = XMC_SCU_POWER_GetEVR13Voltage();
    tmpV33 = XMC_SCU_POWER_GetEVR33Voltage();
    printf("%.1f\t%.2f %.2f\n", tmpCel, tmpV13, tmpV33);

    LED_Toggle(1);

    tmp_ticks = g_ticks;
    while ((tmp_ticks + TICKS_WAIT) > g_ticks) {
      //			__wfi();
    }
    LED_Toggle(0);

    XMC_SCU_StartTemperatureMeasurement();
  }
}
