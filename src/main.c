#include"FreeRTOS.h"
#include <stdio.h>
#include "stm32f4xx.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"


#define queue_msg_size 30
QueueHandle_t myqueue;

SemaphoreHandle_t sync_semaphore;

void task1(void *p);
void task2(void *p);
void task3(void *p);
// Function that sends a character via ITM
int _write(int file, char *ptr, int len)
{
    for (int i = 0; i < len; i++)
    {
        ITM_SendChar(*ptr++);
    }
    return len;
}


int main(void){
	RCC_DeInit(); //this function makes HSI on, PLL off,system clk 16mhz

	SystemCoreClockUpdate();

	myqueue = xQueueCreate(5 , queue_msg_size);


	sync_semaphore = xSemaphoreCreateBinary();


	xTaskCreate(task1, "task1", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
	xTaskCreate(task2, "task2", configMINIMAL_STACK_SIZE, NULL, 2, NULL);
	xTaskCreate(task3, "task3", configMINIMAL_STACK_SIZE, NULL, 1, NULL);

	vTaskStartScheduler();
	while(1);
}

void task1(void * p){

	xSemaphoreTake(sync_semaphore,portMAX_DELAY); // this means,of available semaphore present take it and use it


	char character_tx_buff[queue_msg_size];

	sprintf(character_tx_buff,"message1-task1");
	xQueueSend(myqueue,(void*) character_tx_buff,portMAX_DELAY);
  																// task1 works at standard FIFO method
	sprintf(character_tx_buff,"message2-task1");
	xQueueSend(myqueue,(void*) character_tx_buff,portMAX_DELAY);

	sprintf(character_tx_buff,"message3-task1");
	xQueueSend(myqueue,(void*) character_tx_buff,portMAX_DELAY);

	while(1){ vTaskDelay(200);}
}

void task2(void * p){
	char character_tx2_buff[queue_msg_size];

	sprintf(character_tx2_buff,"message1-task2");
	xQueueSendToFront(myqueue,(void*) character_tx2_buff,portMAX_DELAY);


	sprintf(character_tx2_buff,"message2-task2");
	xQueueSendToFront(myqueue,(void*) character_tx2_buff,portMAX_DELAY);		//task2 works at LIFO method

	sprintf(character_tx2_buff,"message3-task2");
	xQueueSendToFront(myqueue,(void*) character_tx2_buff,portMAX_DELAY);

	xSemaphoreGive(sync_semaphore);  // give the permission to take the available semaphore

	while(1){ vTaskDelay(200); }
}
void task3(void *p){

	char character_rx_buff[queue_msg_size];

	while(1){
		if(myqueue != 0){
			if(xQueueReceive(myqueue, (void*) character_rx_buff, portMAX_DELAY)){
				printf("message received:%s\n",character_rx_buff);
			}
		}

	}
}
