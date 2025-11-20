/*
 * task_delete.c
 *
 *  Created on: Nov 15, 2025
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
void task1_hndlr(void *params);
void task2_hndlr(void *params);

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


//create task for task1 and task2
xTaskCreate(task1_hndlr, "task1", 500, NULL, 1, &xtask_handle_led);

xTaskCreate(task2_hndlr, "task2", 500, NULL, 1, &xtask_handle_btn);
printf("tasks\n");
//start scheduling
vTaskStartScheduler();
while(1);
}


void task1_hndlr(void *params){
	//TickType_t current_tick = 0;
	while(1){

		//toggle the led every 200ms
		vTaskDelay(200);
		GPIO_ToggleBits(GPIOD, GPIO_Pin_15);
		printf("task1_alive\n");

	}

}

void task2_hndlr(void *params){
	while(1){

		if( GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0)){

			//delete the task if pressed
			printf("task deleted\n");
			vTaskDelete(NULL);

		}
		else {

			//toggle the led for 1 sec
			vTaskDelay(1000);
			GPIO_ToggleBits(GPIOD, GPIO_Pin_14);
			printf("toggle_alive_task2\n");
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
	GPIO_InitTypeDef led_init , btn_init,led14_init;

	led_init.GPIO_Mode = GPIO_Mode_OUT;
	led_init.GPIO_OType = GPIO_OType_PP;
	led_init.GPIO_Pin = GPIO_Pin_15;
	led_init.GPIO_PuPd = GPIO_PuPd_NOPULL;
	led_init.GPIO_Speed = GPIO_Low_Speed;

	GPIO_Init(GPIOD, &led_init);

	led14_init.GPIO_Mode = GPIO_Mode_OUT;
	led14_init.GPIO_OType = GPIO_OType_PP;
	led14_init.GPIO_Pin = GPIO_Pin_14;
	led14_init.GPIO_PuPd = GPIO_PuPd_NOPULL;
	led14_init.GPIO_Speed = GPIO_Low_Speed;

		GPIO_Init(GPIOD, &led14_init);


	btn_init.GPIO_Mode = GPIO_Mode_IN;
	btn_init.GPIO_OType = GPIO_OType_PP;
	btn_init.GPIO_Pin = GPIO_Pin_0;
	btn_init.GPIO_PuPd = GPIO_PuPd_NOPULL;
	btn_init.GPIO_Speed = GPIO_Low_Speed;

	GPIO_Init(GPIOA, &btn_init);
}


