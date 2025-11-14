/*
 * task_notify.c
 *
 *  Created on: Nov 12, 2025
 *      Author: Amal
 */

#include "stm32f4xx.h"
#include <stdio.h>
#include <string.h>

#include "FreeRTOS.h"
#include "task.h"


#define TRUE 1
#define FALSE 0
#define PRESSED TRUE
#define NOT_PRESSED FALSE

// Function that sends a character via ITM
int _write(int file, char *ptr, int len)
{
    for (int i = 0; i < len; i++)
    {
        ITM_SendChar(*ptr++);
    }
    return len;
}


//int fputc(int ch, FILE *f)
//{
//    ITM_SendChar(ch);
//    return ch;
//}

TaskHandle_t xtask_handle_led = NULL;
TaskHandle_t xtask_handle_btn = NULL;


//function prototypes
static void pvrt_stup_hdwr(void);
void pvrt_gpio_setup(void);
void rtos_delay(uint32_t delay_in_ms);

//task prototypes handlers
void LED_task_hndlr(void *params);
void BTN_task_hndlr(void *params);

//variable declaration
uint8_t BTN_pressed = NOT_PRESSED;


int main(void){
RCC_DeInit(); //this function makes HSI on, PLL off,system clk 16mhz

SystemCoreClockUpdate();

CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;      // Enable trace
ITM->LAR  = 0xC5ACCE55;                              // Unlock ITM
ITM->TCR  = 0x0001000D;                              // Enable ITM + SWO + stimulus
ITM->TER  = 0x1;                                     // Enable port 0

pvrt_stup_hdwr();


//create task for led and btn
xTaskCreate(LED_task_hndlr, "LED_task", 500, NULL, 1, &xtask_handle_led);

xTaskCreate(BTN_task_hndlr, "BTN_task", 500, NULL, 1, &xtask_handle_btn);
printf("tasks\n");
//start scheduling
vTaskStartScheduler();
while(1);
}


void LED_task_hndlr(void *params){
	uint32_t notification_count=0;
	while(1){

	//wait till we recieve a notification from button task
	if(xTaskNotifyWait(0,0,&notification_count,portMAX_DELAY) == pdTRUE){

		//notification recieved ready to blink led
		GPIO_ToggleBits(GPIOD, GPIO_Pin_15);
		printf("notification is recieved, button pressed count:- %lu\n",notification_count);

	}
	}

}

void BTN_task_hndlr(void *params){
	while(1){
		if( GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0)){

			printf("notification has been send\n");
			//works here when btn pressed

			rtos_delay(100);
			//send notification to led
			xTaskNotify(xtask_handle_led,0x0,eIncrement);

		}

	}
}

static void pvrt_stup_hdwr(void){

	//setup btn and led
	pvrt_gpio_setup();
}


void pvrt_gpio_setup(void){

	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);
	GPIO_InitTypeDef led_init , btn_init;

	led_init.GPIO_Mode = GPIO_Mode_OUT;
	led_init.GPIO_OType = GPIO_OType_PP;
	led_init.GPIO_Pin = GPIO_Pin_15;
	led_init.GPIO_PuPd = GPIO_PuPd_NOPULL;
	led_init.GPIO_Speed = GPIO_Low_Speed;

	GPIO_Init(GPIOD, &led_init);


	btn_init.GPIO_Mode = GPIO_Mode_IN;
	btn_init.GPIO_OType = GPIO_OType_PP;
	btn_init.GPIO_Pin = GPIO_Pin_0;
	btn_init.GPIO_PuPd = GPIO_PuPd_NOPULL;
	btn_init.GPIO_Speed = GPIO_Low_Speed;

	GPIO_Init(GPIOA, &btn_init);
}

void rtos_delay(uint32_t delay_in_ms){

	uint32_t current_tick_count = xTaskGetTickCount();

	//delay in ms should be converted to delay in ticks for proper functioning
	uint32_t delay_in_ticks = (delay_in_ms * configTICK_RATE_HZ) /1000;

	while(xTaskGetTickCount() < current_tick_count + delay_in_ticks);
}

