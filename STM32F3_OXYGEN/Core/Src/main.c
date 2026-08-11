/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "lcd.h"
#include "stdio.h"
#include "string.h"
#include "EEPROM.h"
#include "modbus.h"
#include "aht10.h"
#include "tci.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define PAGE_RESET_PASSWORD 5
#define PAGE_PASSWORD 4
#define PAGE_CALIB 3
#define PAGE_MAIN 1
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;
I2C_HandleTypeDef hi2c2;

UART_HandleTypeDef huart1;
UART_HandleTypeDef huart2;

/* Definitions for Task01 */
osThreadId_t Task01Handle;
const osThreadAttr_t Task01_attributes = {
  .name = "Task01",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Task02 */
osThreadId_t Task02Handle;
const osThreadAttr_t Task02_attributes = {
  .name = "Task02",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityBelowNormal7,
};
/* Definitions for Task03 */
osThreadId_t Task03Handle;
const osThreadAttr_t Task03_attributes = {
  .name = "Task03",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal1,
};
/* Definitions for Task04 */
osThreadId_t Task04Handle;
const osThreadAttr_t Task04_attributes = {
  .name = "Task04",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityBelowNormal5,
};
/* USER CODE BEGIN PV */
uint8_t request[8];
uint8_t response[23];
float O2_percent=0;
float temperature=0;
aht10 aht10_data;
uint8_t humidity_now =0, temp_now = 0;
int16_t h2_leak=0;
uint32_t ppm32=0;
volatile uint8_t count=0;
char mess1[20], mess2[20], mess3[20], mess4[20];
volatile uint8_t page=1, target_page=0;
uint8_t button1, button2, button3, button4;
int8_t pass_index;
uint8_t input_pass[4] = {0, 0, 0, 0};
uint8_t password[4]= {1, 0, 0, 0};
uint8_t new_pass[4]={0, 0, 0, 0};
int8_t offset=0;
int8_t new_offset=0;
int current_offset=0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_I2C2_Init(void);
static void MX_USART2_UART_Init(void);
void StartDefaultTask(void *argument);
void StartTask02(void *argument);
void StartTask03(void *argument);
void StartTask04(void *argument);

/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

	request[0] = 0x01;    //slave ID
	request[1] = 0x03;    //function code
	request[2] = 0x00;    //address high
	request[3] = 0x00;    //address low
	request[4] = 0x00;    //quantity high
	request[5] = 0x09;    //quantity low

	uint16_t crc = modbusCRC(request, 6);
	request[6] = (uint8_t)(crc & 0xFF);
	request[7] = (uint8_t)((crc>>8) & 0xFF);
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  MX_I2C2_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
  lcd_init();
  lcd_clear();
  modbus_Init(&huart2);
  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of Task01 */
  Task01Handle = osThreadNew(StartDefaultTask, NULL, &Task01_attributes);

  /* creation of Task02 */
  Task02Handle = osThreadNew(StartTask02, NULL, &Task02_attributes);

  /* creation of Task03 */
  Task03Handle = osThreadNew(StartTask03, NULL, &Task03_attributes);

  /* creation of Task04 */
  Task04Handle = osThreadNew(StartTask04, NULL, &Task04_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USART1|RCC_PERIPHCLK_USART2
                              |RCC_PERIPHCLK_I2C1|RCC_PERIPHCLK_I2C2;
  PeriphClkInit.Usart1ClockSelection = RCC_USART1CLKSOURCE_PCLK2;
  PeriphClkInit.Usart2ClockSelection = RCC_USART2CLKSOURCE_PCLK1;
  PeriphClkInit.I2c1ClockSelection = RCC_I2C1CLKSOURCE_HSI;
  PeriphClkInit.I2c2ClockSelection = RCC_I2C2CLKSOURCE_HSI;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.Timing = 0x00201D2B;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Analogue filter
  */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c1, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Digital filter
  */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c1, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief I2C2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C2_Init(void)
{

  /* USER CODE BEGIN I2C2_Init 0 */

  /* USER CODE END I2C2_Init 0 */

  /* USER CODE BEGIN I2C2_Init 1 */

  /* USER CODE END I2C2_Init 1 */
  hi2c2.Instance = I2C2;
  hi2c2.Init.Timing = 0x00201D2B;
  hi2c2.Init.OwnAddress1 = 0;
  hi2c2.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c2.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c2.Init.OwnAddress2 = 0;
  hi2c2.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c2.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c2.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c2) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Analogue filter
  */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c2, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Digital filter
  */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c2, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C2_Init 2 */

  /* USER CODE END I2C2_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 9600;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 9600;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_RESET);

  /*Configure GPIO pin : PA4 */
  GPIO_InitStruct.Pin = GPIO_PIN_4;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PB12 PB13 PB14 PB15 */
  GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : PB5 */
  GPIO_InitStruct.Pin = GPIO_PIN_5;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the Task01 thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN 5 */
  /* Infinite loop */
  for(;;)
  {
	HAL_UART_Transmit(&huart1, request, 8, 400);

	if (HAL_UART_Receive(&huart1, response, 23, 400) == HAL_OK)
	{
			uint16_t value = (response[3] << 8) | response[4];
			O2_percent = value / 10.0f + current_offset/10.0f;
			value = (response[19]<<8) | response[20];
			temperature = value/ 10.0f;
			modbus_SetHoldingRegister(0, (uint16_t)(O2_percent*10));
			sprintf(mess1,"O2 PURITY: %.1f%%   ", O2_percent);
			sprintf(mess2,"TEMPERATURE: %.1fC ", temperature);
	}
	if(aht10_read(&hi2c2, &aht10_data)==HAL_OK)
	{
		humidity_now = (uint8_t)aht10_data.humidity;
		temp_now = (uint8_t)aht10_data.temp;
		h2_leak = tci_read(&hi2c2, humidity_now, temp_now);
		ppm32 = (uint32_t)h2_leak*100UL;
		modbus_SetHoldingRegister(1, (uint16_t)ppm32);
		modbus_SetHoldingRegister(2, (uint16_t)humidity_now);
		modbus_SetHoldingRegister(3, (uint16_t)temp_now);
	}
	count++;
    osDelay(1000);
  }
  /* USER CODE END 5 */
}

/* USER CODE BEGIN Header_StartTask02 */
/**
* @brief Function implementing the Task02 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTask02 */
void StartTask02(void *argument)
{
  /* USER CODE BEGIN StartTask02 */
	int last_state = -1;
  /* Infinite loop */
  for(;;)
  {
	  if(last_state!=page)
	  {
		  lcd_clear();
		  last_state=page;
	  }
	  switch(page)
	  {
	  case 1:						//main screen
	  	  lcd_put_cur(0,0);
	  	  lcd_send_string(mess1);
	  	  lcd_put_cur(1,0);
	  	  lcd_send_string(mess2);
	  	  lcd_put_cur(2,0);
	  	  sprintf(mess3,"H2 LEAK: %-5dPPM", ppm32);
	  	  lcd_send_string(mess3);
	  	  lcd_put_cur(3,0);
	  	  lcd_send_string("HOME  RST  CALIB  PW");
	  	  break;
	  case 3:						//calibration screen
		  lcd_put_cur(0,5);
		  lcd_send_string("CALIBRATION");
		  lcd_put_cur(1,0);
		  sprintf(mess1,"CURRENT OFFSET: %-4d ", current_offset);
		  lcd_send_string(mess1);
		  lcd_put_cur(2,0);
		  sprintf(mess2,"NEW OFFSET: %-4d    ", new_offset);
		  lcd_send_string(mess2);
		  lcd_put_cur(3,0);
		  lcd_send_string("BACK  +     -     OK");
		  break;
	  case 4:						//entering password screen
		  lcd_put_cur(0,3);
		  lcd_send_string("ENTER PASSWORD");
		  lcd_put_cur(1,7);
		  sprintf(mess3, "%d %d %d %d", input_pass[0], input_pass[1], input_pass[2], input_pass[3]);
		  lcd_send_string(mess3);
		  lcd_put_cur(2,0);
		  lcd_send_string("               ");
		  lcd_put_cur(2, 7 + pass_index*2);
		  lcd_send_string("^");
		  lcd_put_cur(3,0);
		  lcd_send_string("BACK  +     ->    OK");
		  break;
	  case 5:						//changing password screen
		  lcd_put_cur(0,2);
		  lcd_send_string("CHANGE PASSWORD");
		  lcd_put_cur(1,0);
		  sprintf(mess4,"NEW PASS:%d %d %d %d", new_pass[0], new_pass[1], new_pass[2], new_pass[3]);
		  lcd_send_string(mess4);
		  lcd_put_cur(2,0);
		  lcd_send_string("                    ");
		  lcd_put_cur(2, 9 + pass_index * 2);   // "NEW PASS:" = 9 ký tự
		  lcd_send_string("^");
		  lcd_put_cur(3,0);
		  lcd_send_string("BACK  +     ->    OK");
		  break;
	  }
    osDelay(500);
  }
  /* USER CODE END StartTask02 */
}

/* USER CODE BEGIN Header_StartTask03 */
/**
* @brief Function implementing the Task03 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTask03 */
void StartTask03(void *argument)
{
  /* USER CODE BEGIN StartTask03 */
	uint8_t last_state1=1;
	uint8_t last_state2=1;
	uint8_t last_state3=1;
	uint8_t last_state4=1;
	uint8_t reset_hold_flag = 0;
	uint32_t reset_tick = 0;
  /* Infinite loop */
  for(;;)
  {
	    button1 = HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_15);
	    button2 = HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_14);
	    button3 = HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_13);
	    button4 = HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_12);
	    uint8_t button4_consumed = 0;
	    if(button2==0&&page==1)
		{
			if(reset_hold_flag == 0)
			{
				reset_hold_flag = 1;
				reset_tick = HAL_GetTick();
			}
			else
			{
				if(HAL_GetTick() - reset_tick >= 5000)
				{
					NVIC_SystemReset();
				}
			}
		}
		else
		{
			reset_hold_flag = 0;
		}

	    if(button1==0&&last_state1==1)
	    {
	        page=1;
	    }
	    if(button3==0&&last_state3==1&&page!=PAGE_PASSWORD&&page!=PAGE_RESET_PASSWORD&&page!=PAGE_CALIB)
	    {
	        page=PAGE_PASSWORD;
	        target_page = PAGE_CALIB;
	        pass_index=0;
	        for(int i =0; i<=4;i++)
			{
				input_pass[i] = 0;
			}
	    }
	    if(button4==0&&last_state4==1&&page!=PAGE_PASSWORD&&page!=PAGE_RESET_PASSWORD&&page!=PAGE_CALIB)
	    {
	        page=PAGE_PASSWORD;
	        target_page = PAGE_RESET_PASSWORD;
	        pass_index=0;
	        for(int i =0; i<=4;i++)
	        {
	        	input_pass[i] = 0;
	        }
	        button4_consumed = 1;
	    }
	    if(page==PAGE_PASSWORD)
	    {
	    	if(button2==0&&last_state2==1)
	    	{
	    		input_pass[pass_index]++;
	    		if(input_pass[pass_index]>9) input_pass[pass_index]=0;
	    	}
	    	if(button3==0&&last_state3==1)
	    	{
	    		pass_index++;
	    		if(pass_index>=4) pass_index=0;
	    	}
	    	if(button4==0&&last_state4==1&&!button4_consumed)
	    	{
	    		int16_t password_eeprom = EEPROM_Read(0x0004);
	    		password[0] = (password_eeprom >> 12) & 0x0F;
				password[1] = (password_eeprom >> 8)  & 0x0F;
				password[2] = (password_eeprom >> 4)  & 0x0F;
				password[3] = (password_eeprom)       & 0x0F;
	    		if(memcmp(input_pass,password,4)==0)
	    		{
	    			page=target_page;
	    		}
	    		else
	    		{
	    			page=PAGE_MAIN;
	    		}
	    		button4_consumed = 1;
	    	}
	    }
	    if(page == PAGE_RESET_PASSWORD)
	    {
	    	if(button2==0&&last_state2==1)
	    	{
	    		new_pass[pass_index]++;
	    		if(new_pass[pass_index]>9) pass_index=0;
	    	}
	    	if(button3==0&&last_state3==1)
	    	{
	    		pass_index++;
				if(pass_index>=4) pass_index=0;
	    	}
	    	if(button4==0&&last_state4==1&&!button4_consumed)
	    	{
	    		int16_t updated_password = ((int16_t)new_pass[0] << 12) |
										   ((int16_t)new_pass[1] << 8)  |
										   ((int16_t)new_pass[2] << 4)  |
										   ((int16_t)new_pass[3]);
	    		EEPROM_Write(0x0004, updated_password);
	    		memset(new_pass, 0, sizeof(new_pass));
	    		pass_index = 0;
	    		page = PAGE_MAIN;
	    	}
	    }
	    if(page == PAGE_CALIB)
	    {
	    	current_offset = EEPROM_Read(0x0008);
	    	if(button2 == 0 && last_state2 == 1)
	    	{
	    	    new_offset++;
	    	}
	    	if(button3 == 0 && last_state3 == 1)
	    	{
	    	    new_offset--;
	    	}
	    	if(button4 == 0 && last_state4 == 1)
	    	{
	    		EEPROM_Write(0x0008, new_offset);
	    		current_offset = new_offset;
	    	}
	    }
	    last_state1= button1;
	    last_state2= button2;
	    last_state3= button3;
	    last_state4= button4;
    osDelay(100);
  }
  /* USER CODE END StartTask03 */
}

/* USER CODE BEGIN Header_StartTask04 */
/**
* @brief Function implementing the Task04 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTask04 */
void StartTask04(void *argument)
{
  /* USER CODE BEGIN StartTask04 */
  /* Infinite loop */
  for(;;)
  {
     modbusPoll();
//	count++;
    osDelay(5);
  }
  /* USER CODE END StartTask04 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
