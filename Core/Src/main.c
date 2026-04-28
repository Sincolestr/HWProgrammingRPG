/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : RPG Adventure Game
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "map.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2;
DMA_HandleTypeDef hdma_usart2_rx;
DMA_HandleTypeDef hdma_usart2_tx;

/* USER CODE BEGIN PV */
/* RPG Story Text (Stored in Flash to prevent memory crash) */
static const char intro1[] = "\r\nIn the year 2109, the Zevlorians made first contact with the human race. \n\rU[p]on thei[r] ship, they [b]rought technolog[y] that far surpassed anything \n\rhumans had created by millennia. \n\rAn era of peace and prosperity the world had never seen followed, \n\rand Humans and Zevlorians worked together to bring it about.";
static const char intro0[] = "\r\nIn the yea[r] 2109, the Zevlorians made first contact with the human race. \n\rUpon their ship, they [b]rought technolog[y] that far surpassed anything \n\rhumans had created by millennia. \n\rAn era of peace and prosperity the world had never seen followed, \n\rand Humans and Zevlorians worked together to bring it about.";
static const char intropt2[] = "\rHowever, not all was as it seemed. The Zevlorians were building a portal to their home world, \n\rwith the promise that connecting our two worlds would be the final piece in a permanent peace. \n\rTheir true intentions were to use this connection to enslave the human race.";
static const char good[] = "\r\nYou leave the facility the way you came in, drawing no suspicion. \r\nYou get in a car waiting to take you to the airport where you fly somewhere in eastern Europe. \r\n3 days later, a massive explosion at the portal destroys the North American continent in a flash. \r\nThe human race is saved at a massive cost.";
static const char bad[] = "\r\nThere's no good place to hide the portal disrupter in the control room. \r\nYou arm it in the back corner and set it to trigger in 30 minutes, giving you enough time to leave and not enough for an employee to notice. \r\nJust as you drive out of sight of the facility, you are vaporized in a flash of light. \r\nThe human race lives to see another day, but you do not.";
static const char worst[] = "\r\nThe facility explodes in an extraordinary flash of light as you attempt to flee, \r\ndisintegrating you instantly, along with the entire rest of the western hemisphere. \r\nThe rest of humanity lives on.";
static const char missionStatement[] = "are about to carry out the most important mission in human history. \r\nInfiltrate the facility, find the maintenance sector control room, \r\nand use the portal disrupter to stop their plan in its tracks.\r\n";
static const char title[] ={
		"___  ____  _  _  ___  __  __  __      __    ____  ____  ____  _  _ \r\n"
		"/ __)(_  _)( \( )/ __)(  )(  )(  )    /__\  (  _ \(_  _)(_  _)( \/ )\r\n"
		"\__ \ _)(_  )  (( (_-. )(__)(  )(__  /(__)\  )   / _)(_   )(   \  / \r\n"
		"(___/(____)(_)\_)\___/(______)(____)(__)(__)(_)\_)(____) (__)  (__) \r\n"};

uint8_t inPuzzle = 0;

/* RPG Player Setup */
Player player = {
		.name = {0},
		.inventory = {&itemList[0], &itemList[1], NULL, NULL, NULL, &itemList[5]},
		.currentroomid = 0,
		.dangerstate = 0,
		.isAlive = 1,
		.difficulty = 0,
		.endCode = -1,
		.puzzleStep = 0
};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_DMA_Init(void);

/* USER CODE BEGIN PFP */
/* Printf to UART Redirection Prototype */
/*#ifdef __GNUC__
	#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
	#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif*/
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* Printf mapping function */
int _write(int file, char *ptr, int len)
{
  HAL_UART_Transmit(&huart2, (uint8_t *)ptr, len, HAL_MAX_DELAY);
  return len;
}
/* Blocking function to get user input from terminal */
char get_input(void) {
    char ch;
    HAL_UART_Receive(&huart2, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
    return ch;
}


/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
	//boilerplate stuff
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  MX_DMA_Init();
  setvbuf(stdout, NULL, _IONBF, 0);
  HAL_Delay(2000);

  int gameStarted = 0;
  while(!gameStarted){
	  printf("\r\n%s", title);
	  printf("\r\n1. Start Game\n");
	  printf("\r\n2. Quit\n");

	  char startmenu = get_input();

	  if(startmenu == '1'){
		  gameStarted = 1;
		  printf("\r\nStarting Game...");
	  }else if(startmenu == '2'){
		  printf("\r\nEnding Game...");
		  return 0;
	  }

  }

  // Choose difficulty
  printf("\r\nChoose your level of difficulty (0 = Normal, 1 = Hard): \r\n");
  char dif = get_input();
  HAL_UART_Transmit(&huart2, (uint8_t *)&dif, 1, 10);

  //set difficulty
  if (dif  == '0'){
      player.difficulty = 0;
  }else if (dif == '1'){
      player.difficulty = 1;
  }

  // World building & Puzzle Clue, print text blocks
  if(player.difficulty == 1){
      printf("\r\n%s\n", intro1);
      printf("%s\r\n\n", intropt2);
  }else if(player.difficulty == 0){
      printf("\r\n%s\n", intro0);
      printf("%s\r\n\n", intropt2);
  }

  // Get character name
  printf("\r\nEnter your last name: ");
  int i = 0;
  while(i < 19){
      char c = get_input();

      if(c == '\r' || c == '\n') break;

      player.name[i] = c;
      HAL_UART_Transmit(&huart2, (uint8_t *)&c, 1, 10);
      i++;
  }
  player.name[i] = '\0';

  // Choose which character model to print out
  printf("\r\nChoose your character [m] or [f]: \n\r");
  char character = get_input();
  if(character == 'm'){
	  printf("\r%s\n", malePortrait); //prints male portrait
  }else if(character == 'f'){
	  printf("\r%s\n", femalePortrait); //prints female portrait
  }
  printf("\n\nYou, Agent %s, %s\r\n", player.name, missionStatement); //print out what the goal of the game is


  while (1)
  {
      // Main game loop
	  printf(map[0].description);
      while(player.isAlive){
          char input = get_input();
          if (input == '\n' || input == '\r') continue;

          if (inPuzzle && input == 'q'){
        	  inPuzzle = 0;
              printf("\r%s\n", map[player.currentroomid].description);
              continue;
          }

          if (inPuzzle){
              switch(map[player.currentroomid].hasPuzzle){
              case 1: wires_puzzle(&player, input); break;
              case 2: lobby_dialogue(&player, input); break;
              case 3: guard_dialogue(&player, input); break;
              }
          }else{
              exploration(input, &player);
          }
      }

      //when isAlive = 0, print ending based on endcode, if you lose you dont get the end print out.
      if(player.endCode == 1){ // good ending
          printf("\n%s\n", good);
          printf("\r\n%s", endScreen);
      }else if(player.endCode == 2){ // bad ending
          printf("\n%s\n", bad);
          printf("\r\n%s", endScreen);
      }else if(player.endCode == 3){ // worst ending
          printf("\n%s\n", worst);
          printf("\r\n%s", endScreen);
      }else if(player.endCode == 4){
          printf("\nGame Over\n");
      }

      printf("\r\nThanks for playing.\n");

      // Trap the program here so it doesn't restart the loop continuously
      while(1) {
      }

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

  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 10;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief USART2 Initialization Function
  */
static void MX_USART2_UART_Init(void)
{
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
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
}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{
  __HAL_RCC_DMA1_CLK_ENABLE();
  HAL_NVIC_SetPriority(DMA1_Channel6_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel6_IRQn);
  HAL_NVIC_SetPriority(DMA1_Channel7_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel7_IRQn);
}

/**
  * @brief GPIO Initialization Function
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);

  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = LD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LD2_GPIO_Port, &GPIO_InitStruct);
}

/* USER CODE BEGIN 4 */
/*#ifdef __GNUC__
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif*/
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
