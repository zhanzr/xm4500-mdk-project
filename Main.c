/**
 * @file
 * @date 04 Dec, 2014
 * @version 1.0.0
 *
 * @brief XMC4500 Relax kit GPIO toggle example
 *
 * History <br>
 *
 * Version 1.0.0 Initial <br>
 *
 */
#include "custom_def.h"

#include "Board_Buttons.h"
#include "Board_LED.h"

#include <xmc_scu.h>
#include <xmc_scu.h>
#include <xmc_rtc.h>
#include <xmc_uart.h>
#include <xmc_gpio.h>
#include <xmc_flash.h>
#include <xmc_vadc.h>

//#include "EventRecorder.h"
#include "RTE_Components.h"
#include "core_portme.h"

static uint8_t cmd;

uint8_t g_tmp_uart_rx_buf;

volatile uint32_t tmpDts;
volatile float tmpCel;
volatile float tmpV13;
volatile float tmpV33;

extern volatile uint32_t g_ticks;

#define UART_RX P0_4
#define UART_TX P0_5

XMC_GPIO_CONFIG_t uart_tx;
XMC_GPIO_CONFIG_t uart_rx;

/* UART configuration */
const XMC_UART_CH_CONFIG_t uart_config = {	
	.baudrate = SERIAL_BAUDRATE,
	.data_bits = 8U,
	.frame_length = 8U,
	.stop_bits = 1U,
	.parity_mode = XMC_USIC_CH_PARITY_MODE_NONE
};

int stdout_putchar (int ch) {
	XMC_UART_CH_Transmit(XMC_UART1_CH0, (uint8_t)ch);
	return ch;
}

extern uint32_t __Vectors;
extern uint32_t __Vectors_End;
extern uint32_t __Vectors_Size;


extern void portable_init(core_portable *p, int *argc, char *argv[]);
extern void portable_fini(core_portable *p);

void user_loop(void) {
		LED_Toggle(0);
	
	//T_DTS = (RESULT - 605) / 2.05 [?C]
	tmpDts = XMC_SCU_GetTemperatureMeasurement();
	tmpCel = (tmpDts-605)/2.05;

	tmpV13 = XMC_SCU_POWER_GetEVR13Voltage();
	tmpV33 = XMC_SCU_POWER_GetEVR33Voltage();
	printf("%.1f %.1f %.1f\n", tmpCel, tmpV13, tmpV33);	
						
	XMC_SCU_StartTemperatureMeasurement();	
			
	printf("\n");
	printf("OSCHIPFreq:%u \n", OSCHP_GetFrequency());
	printf("CC: %s %s\n", COMPILER_NAME, __VERSION__);		
	printf("%u Hz, %08X, CM:%d, FPU_USED:%d, SCU_IDCHIP:%08X\n",
			SystemCoreClock, SCB->CPUID,
			__CORTEX_M, __FPU_USED,
			SCU_GENERAL->IDCHIP);
	printf("Boot Mode:%u, FPU type:%u\n", XMC_SCU_GetBootMode(), SCB_GetFPUType());
	printf("vector: %08X %08X %08X\n", (uint32_t)(&__Vectors), (uint32_t)(&__Vectors_End), (uint32_t)(__Vectors));
			
	HAL_Delay(configTICK_RATE_HZ * 200);
	LED_Toggle(1);
}

int original_main(void) {
//[[ noreturn ]] int main(void) {
//  EventRecorderInitialize(EventRecordAll, 1);

  /* System timer configuration */
  SysTick_Config(SystemCoreClock / configTICK_RATE_HZ);

	XMC_SCU_EnableTemperatureSensor();
	XMC_SCU_StartTemperatureMeasurement();
		
//  /*Initialize the UART driver */
//  UARTdrv->Initialize(myUART_callback);
//  /*Power up the UART peripheral */
//  UARTdrv->PowerControl(ARM_POWER_FULL);
//  /*Configure the USART to 9600 Bits/sec */
//  UARTdrv->Control(ARM_USART_MODE_ASYNCHRONOUS | ARM_USART_DATA_BITS_8 |
//                       ARM_USART_PARITY_NONE | ARM_USART_STOP_BITS_1,
//                   SERIAL_BAUDRATE);

  /* Enable the Transmitter line */
//  UARTdrv->Control(ARM_USART_CONTROL_TX, 1);
	
  LED_Initialize();

/*Initialize the UART driver */
	uart_tx.mode = XMC_GPIO_MODE_OUTPUT_PUSH_PULL_ALT2;
	uart_rx.mode = XMC_GPIO_MODE_INPUT_TRISTATE;
 /* Configure UART channel */
	XMC_UART_CH_Init(XMC_UART1_CH0, &uart_config);
	XMC_UART_CH_SetInputSource(XMC_UART1_CH0, XMC_UART_CH_INPUT_RXD,USIC1_C0_DX0_P0_4);
	
	/* Start UART channel */
	XMC_UART_CH_Start(XMC_UART1_CH0);

	/* Configure pins */
	XMC_GPIO_Init(UART_TX, &uart_tx);
	XMC_GPIO_Init(UART_RX, &uart_rx);
	
	printf("XMC4500 ARMCC Test @ %u Hz\n", SystemCoreClock);
	printf("CC: %s\n", COMPILER_NAME);		
	printf("%u Hz, %08X, CM:%d, FPU_USED:%d, SCU_IDCHIP:%08X\n",
			SystemCoreClock, SCB->CPUID,
			__CORTEX_M, __FPU_USED,
			SCU_GENERAL->IDCHIP);
	printf("Boot Mode:%u\n", XMC_SCU_GetBootMode());
	printf("vector: %08X %08X %08X %08X %08X\n", (uint32_t)(&__Vectors), (uint32_t)(&__Vectors_End), (uint32_t)(__Vectors), (uint32_t)(&portable_init), (uint32_t)(&portable_fini));

	//T_DTS = (RESULT - 605) / 2.05 [?C]
	tmpDts = XMC_SCU_GetTemperatureMeasurement();
	tmpCel = (tmpDts-605)/2.05;
	printf("%.1f\n", tmpCel);

	tmpV13 = XMC_SCU_POWER_GetEVR13Voltage();
	tmpV33 = XMC_SCU_POWER_GetEVR33Voltage();
	printf("%.1f %.1f\n", tmpV13, tmpV33);	
							
	XMC_SCU_StartTemperatureMeasurement();		
				
//	while (1) {
//		user_loop();
//	}
}
