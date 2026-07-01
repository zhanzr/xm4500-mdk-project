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

#include "RTE_Components.h"

#include "lcd_st7735.h"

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

uint8_t tmp_color_idx = 0;
const uint16_t tmp_color_table[] = { WHITE, BLACK, RED, GREEN, BLUE };
#define	COLOR_TABLE_LEN	5
uint8_t test_y_idx = 0;

volatile uint32_t g_ticks;

void SysTick_Handler(void) {
	++ g_ticks;
}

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

int main(void) {
  volatile uint32_t tmp_ticks;
	uint8_t g_line_buf[80] = {};

  LED_Initialize();
		
	XMC_SCU_EnableTemperatureSensor();
	XMC_SCU_StartTemperatureMeasurement();

  /* System timer configuration */
	SysTick_Config(SystemCoreClock / HZ);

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

	st7735_Init();

	Lcd_Clear(RED);

	Gui_DrawFont_GBK16(0, 60, BLUE, GRAY0, "N:1");
	Gui_DrawFont_GBK16(20, 20, RED, GRAY0, "X:2");
	
  while (1) {
    printf("\r\nticks: %u\n", g_ticks);
    // T_DTS = (RESULT - 605) / 2.05 [°C]
    tmpDts = XMC_SCU_GetTemperatureMeasurement();
    tmpCel = (tmpDts - 605) / 2.05;
		if (tmpCel > 140) {
			tmpCel = 140;
		}
		
    tmpV13 = XMC_SCU_POWER_GetEVR13Voltage();
    tmpV33 = XMC_SCU_POWER_GetEVR33Voltage();
//    printf("%.1f %.2f %.2f\n", tmpCel, tmpV13, tmpV33);

    LED_Toggle(1);

    tmp_ticks = g_ticks;
    while ((tmp_ticks + TICKS_WAIT) > g_ticks) {
			__wfi();
    }
    LED_Toggle(0);

		uint32_t tmp_ticks = g_ticks;
		//		Lcd_Clear(tmp_color_table[tmp_color_idx]);
		Gui_DrawLine(0, test_y_idx, ST7735_LCD_PIXEL_WIDTH - 1, test_y_idx, GREEN);
		uint32_t delta_ticks = g_ticks - tmp_ticks;

		sprintf(g_line_buf, "%3.1f %u %u", tmpCel, delta_ticks, test_y_idx);
		Gui_DrawFont_GBK16(20, 20, ~tmp_color_table[tmp_color_idx],
		tmp_color_table[tmp_color_idx], g_line_buf);
		//		tmp_color_idx = (tmp_color_idx + 1) % COLOR_TABLE_LEN;

		printf("%s\n", g_line_buf);
		
		test_y_idx = (test_y_idx + 1) % ST7735_LCD_PIXEL_HEIGHT;
		
    XMC_SCU_StartTemperatureMeasurement();
  }
}
