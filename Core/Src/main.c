/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "st7735\st7735.h" //incluiu a biblioteca do display
#include <stdlib.h> //gera logica e num
#include <stdio.h> // formata valores para string
#include <string.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define LARGURA_TELA 128
#define ALTURA_TELA 160
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
SPI_HandleTypeDef hspi1;

/* USER CODE BEGIN PV */
int senha_correta[3];// variavel global da senha
int senha[3] = {0, 0, 0};
int cursor = 0;//variavel global do cursor
int aluno[3] = {0, 0, 0};
int cursor1 = 0;
int alunos = 0;
int tentativas =0;
int qntsaiu =0;
int registro =0;
int inicio =0;
int total1=0;
int total=0;
int total2=0;
int total3=0;
int matricula_recebida =0;
int alunosPresentes=0;
int matriculas[100];
int repetido=0;
int tela_alunos=0;

unsigned int pessoas = 0;
typedef enum {
    TELA_SENHA,
    TELA_ALUNOS,
	TELA_MENU
} Estado;

Estado estado = TELA_SENHA;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
/* USER CODE BEGIN PFP */
void ProcessarBotoes(void);//função dos botoes
void AtualizarDisplay(void);// função para limpar o display
void EsperarBotao(void);//espera apertar algum botão para começar
void ProcessarAlunos(void);//função para colocar alunos
void AtualizarAlunos(void);// função para limpar o display dos alunos
void AtualizarAlunos2(void);
void Presenca(void);
void saida(void);
void encerrar(void);
void lista(void);
void ST7735_WriteStringCentralizado(int y, char *texto, FontDef font, uint16_t color, uint16_t bgcolor);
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
  MX_SPI1_Init();
  /* USER CODE BEGIN 2 */
  ST7735_Init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */


//iniciar pedindo para apertar
  ST7735_FillScreen(BLACK);
  ST7735_WriteStringCentralizado(10, "Clique no     botao", Font_11x18, WHITE, BLACK);
  EsperarBotao();
  inicio = HAL_GetTick();
  ST7735_FillScreen(BLACK);
  ST7735_WriteStringCentralizado(10, "Botao esquerda aumenta", Font_11x18, WHITE, BLACK);
  HAL_Delay(500);
  ST7735_FillScreen(BLACK);
  ST7735_WriteStringCentralizado(10, "Botao direito   diminui", Font_11x18, WHITE, BLACK);
  HAL_Delay(500);
  ST7735_FillScreen(BLACK);
  ST7735_WriteStringCentralizado(10, "Botao baixo   proximo", Font_11x18, WHITE, BLACK);
  HAL_Delay(500);
  ST7735_FillScreen(BLACK);
  ST7735_WriteStringCentralizado(10, "Botao cima    confirma", Font_11x18, WHITE, BLACK);
  HAL_Delay(500);
  ST7735_FillScreen(BLACK);

  srand(HAL_GetTick()); //

  senha_correta[0] = rand() % 10;
  senha_correta[1] = rand() % 10;
  senha_correta[2] = rand() % 10;

  char buffer[20];

  sprintf(buffer, "%d%d%d", senha_correta[0], senha_correta[1], senha_correta[2]);

AtualizarDisplay();

  while (1)
  {
	  if(estado == TELA_SENHA){
		  ProcessarBotoes();

	  }
	  else if(estado == TELA_ALUNOS){
	 		  ProcessarAlunos();

	 	  }
	  else if(estado == TELA_MENU){

	 		 lista();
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
}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_1LINE;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_32;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(ST7735_CS_GPIO_Port, ST7735_CS_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, ST7735_DC_Pin|ST7735_RES_Pin|LED_1_Pin|LED_2_Pin
                          |LED_3_Pin|LED_4_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : ST7735_CS_Pin */
  GPIO_InitStruct.Pin = ST7735_CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(ST7735_CS_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : ST7735_DC_Pin ST7735_RES_Pin LED_1_Pin LED_2_Pin
                           LED_3_Pin LED_4_Pin */
  GPIO_InitStruct.Pin = ST7735_DC_Pin|ST7735_RES_Pin|LED_1_Pin|LED_2_Pin
                          |LED_3_Pin|LED_4_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : BOTAO_1_Pin BOTAO_2_Pin BOTAO_3_Pin BOTAO_4_Pin */
  GPIO_InitStruct.Pin = BOTAO_1_Pin|BOTAO_2_Pin|BOTAO_3_Pin|BOTAO_4_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

}

/* USER CODE BEGIN 4 */

void ProcessarAlunos(void)
{

	    if (tela_alunos == 0) {
	        ST7735_FillScreen(BLACK);
	        ST7735_WriteStringCentralizado(10, "Informe os     alunos", Font_11x18, WHITE, BLACK);
	        HAL_Delay(1000);
	        ST7735_FillScreen(BLACK);
	        AtualizarAlunos();
	        tela_alunos = 1;
	    }

    // BOTAO 1 AUMENTAR
    if (HAL_GPIO_ReadPin(BOTAO_1_GPIO_Port, BOTAO_1_Pin) == GPIO_PIN_RESET)
    {
        aluno[cursor1]++;
        if (aluno[cursor1] > 9) aluno[cursor1] = 0;

        AtualizarAlunos();
        HAL_Delay(200);
    }

    // BOTAO 2 DIMINUIR
    if (HAL_GPIO_ReadPin(BOTAO_3_GPIO_Port, BOTAO_3_Pin) == GPIO_PIN_RESET)
    {
        if (aluno[cursor1] == 0) aluno[cursor1] = 9;
        else aluno[cursor1]--;

        AtualizarAlunos();
        HAL_Delay(200);
    }

    // BOTAO 3 AVANÇAR CURSOR
    if (HAL_GPIO_ReadPin(BOTAO_2_GPIO_Port, BOTAO_2_Pin) == GPIO_PIN_RESET)
    {
        cursor1++;
        if (cursor1 > 2) cursor1 = 0;

        AtualizarAlunos();
        HAL_Delay(200);
    }

    // BOTAO 4 CONFIRMAR
    if (HAL_GPIO_ReadPin(BOTAO_4_GPIO_Port, BOTAO_4_Pin) == GPIO_PIN_RESET)
    {

   char buffer[10];

   sprintf(buffer, "%d%d%d", aluno[0], aluno[1], aluno[2]);

  ST7735_FillScreen(BLACK);
  ST7735_WriteStringCentralizado(10, "alunos: ", Font_11x18, WHITE, BLACK);
  ST7735_WriteStringCentralizado(40, buffer, Font_11x18, WHITE, BLACK);
	HAL_Delay(1000);

        ST7735_FillScreen(BLACK);
        AtualizarAlunos2();

        HAL_Delay(500);
alunos = aluno[0]*100 + aluno[1]*10 + aluno[2];

          estado = TELA_MENU;
    }
    else
    	{

    	}
	}


void EsperarBotao(void)
{
    while (
        HAL_GPIO_ReadPin(BOTAO_1_GPIO_Port, BOTAO_1_Pin) == GPIO_PIN_SET && HAL_GPIO_ReadPin(BOTAO_2_GPIO_Port, BOTAO_2_Pin) == GPIO_PIN_SET && HAL_GPIO_ReadPin(BOTAO_3_GPIO_Port, BOTAO_3_Pin) == GPIO_PIN_SET && HAL_GPIO_ReadPin(BOTAO_4_GPIO_Port, BOTAO_4_Pin) == GPIO_PIN_SET)
    {

    }

    HAL_Delay(200);
}

void ProcessarBotoes(void)
{

    if (HAL_GPIO_ReadPin(BOTAO_1_GPIO_Port, BOTAO_1_Pin) == GPIO_PIN_RESET)
    {
        senha[cursor]++;
        if (senha[cursor] > 9) senha[cursor] = 0;

        AtualizarDisplay();
        HAL_Delay(200);
    }

    if (HAL_GPIO_ReadPin(BOTAO_3_GPIO_Port, BOTAO_3_Pin) == GPIO_PIN_RESET)
    {
        if (senha[cursor] == 0) senha[cursor] = 9;
        else senha[cursor]--;

        AtualizarDisplay();
        HAL_Delay(200);
    }


    if (HAL_GPIO_ReadPin(BOTAO_2_GPIO_Port, BOTAO_2_Pin) == GPIO_PIN_RESET)
    {
        cursor++;
        if (cursor > 2) cursor = 0;

        AtualizarDisplay();
        HAL_Delay(200);
    }

    if (HAL_GPIO_ReadPin(BOTAO_4_GPIO_Port, BOTAO_4_Pin) == GPIO_PIN_RESET)
    {

        if (senha[0] == senha_correta[0] && senha[1] == senha_correta[1] && senha[2] == senha_correta[2])
        {
            ST7735_FillScreen(GREEN);
            ST7735_WriteStringCentralizado(20, "ACESSO OK", Font_11x18,BLACK,GREEN);
            HAL_Delay(1000);
            ST7735_FillScreen(BLACK);
            estado = TELA_ALUNOS;
            ST7735_FillScreen(BLACK);


        }
        else
        {
        	tentativas++;
            ST7735_FillScreen(RED);
            ST7735_WriteStringCentralizado(20, "ERRO", Font_11x18,WHITE,RED);

        if (tentativas>2){
            ST7735_FillScreen(RED);
            ST7735_WriteStringCentralizado(20, "Bloqueio", Font_11x18,WHITE,RED);
            HAL_Delay(10000);
            tentativas =0;

        }
        else{

        }
        }

        HAL_Delay(1000);

        if (estado == TELA_SENHA)
        {
            ST7735_FillScreen(BLACK);
            AtualizarDisplay();
        }

        HAL_Delay(200);
    }
}
void ST7735_WriteStringCentralizado(int y, char *texto, FontDef font, uint16_t color, uint16_t bgcolor)
{
    int largura_texto = strlen(texto) * font.width;
    int x = (128 - largura_texto) / 2;

    ST7735_WriteString(x, y, texto, font, color, bgcolor);
}
	void Presenca(void){
		char buffer[30];
    if(matricula_recebida != 0)
    {
        int repetido = 0;

        for(int i = 0; i < alunosPresentes; i++)
        {
            if(matriculas[i] == matricula_recebida) //vetor
            {
                repetido = 1;
            }
        }

        if(alunosPresentes < alunos && repetido == 0)
        {

            matriculas[alunosPresentes] = matricula_recebida;
            alunosPresentes++;
            registro++;
            ST7735_FillScreen(BLACK);
            ST7735_WriteStringCentralizado(10, "PRESENCA", Font_11x18, WHITE, BLACK);
            HAL_Delay(1000);
            ST7735_FillScreen(BLACK);

            sprintf(buffer, "Turma: %d/%d", alunosPresentes, alunos);
            ST7735_WriteStringCentralizado(10, buffer, Font_11x18, WHITE, BLACK);
            HAL_Delay(1000);
            ST7735_FillScreen(BLACK);

            sprintf(buffer, "Aluno: %d", matricula_recebida);
            ST7735_WriteStringCentralizado(10, buffer, Font_11x18, WHITE, BLACK);
            HAL_Delay(1000);
            ST7735_FillScreen(BLACK);


            //int barra = (alunosPresentes * 100) / alunos;
            //if(barra > 100) barra = 100;
        }
        else
        {

            ST7735_FillScreen(BLACK);
            if(repetido)
            {
            	ST7735_WriteStringCentralizado(10, "ALUNO JA", Font_11x18, WHITE, BLACK);

            	ST7735_WriteStringCentralizado(30, "PRESENTE", Font_11x18, WHITE, BLACK);
            	HAL_Delay(1000);
            	ST7735_FillScreen(BLACK);
            }
            else
            {
            	ST7735_WriteStringCentralizado(10, "TURMA", Font_11x18, WHITE, BLACK);

            	ST7735_WriteStringCentralizado(30, "LOTADA", Font_11x18, WHITE, BLACK);
            	HAL_Delay(1000);
            	            	ST7735_FillScreen(BLACK);
            }
        }

        matricula_recebida = 0;
    }
}


	void saida(void){
static int oi = 1;
ST7735_FillScreen(BLACK);
	    ST7735_WriteStringCentralizado(10, "Permitido 3   para fora", Font_11x18, WHITE, BLACK);
	    HAL_Delay(1500);
if(oi){

	    ST7735_FillScreen(BLACK);
	    ST7735_WriteStringCentralizado(10, "Esquerda=Saiu", Font_11x18, WHITE, BLACK);
	        HAL_Delay(500);
	        ST7735_FillScreen(BLACK);
	        ST7735_WriteStringCentralizado(10, "Direita=Voltou", Font_11x18, WHITE, BLACK);
	    ST7735_FillScreen(BLACK);
	    oi = 0;}

	    while(1){
	    if (HAL_GPIO_ReadPin(BOTAO_1_GPIO_Port, BOTAO_1_Pin) == GPIO_PIN_RESET){
	    	if(alunosPresentes<=0){
	    		ST7735_FillScreen(BLACK);
	    			    ST7735_WriteStringCentralizado(10, "Sem aluno", Font_11x18, WHITE, BLACK);
	    			        HAL_Delay(500);
	    			        ST7735_FillScreen(BLACK);
	    	}
	        if (pessoas < 3 && pessoas < alunosPresentes){
	            pessoas++;
	            qntsaiu++;
	            ST7735_WriteStringCentralizado(10, "Aluno saiu", Font_11x18, WHITE, BLACK);
	            HAL_Delay(500);
	            ST7735_FillScreen(BLACK);
	        } else {
	        	ST7735_WriteStringCentralizado(00, "Saida negada", Font_11x18, WHITE, BLACK);
	            HAL_Delay(500);
	            	            ST7735_FillScreen(BLACK);
	        }

	        while(HAL_GPIO_ReadPin(BOTAO_1_GPIO_Port, BOTAO_1_Pin) == GPIO_PIN_RESET);
	        break;
	    }

	    if (HAL_GPIO_ReadPin(BOTAO_3_GPIO_Port, BOTAO_3_Pin) == GPIO_PIN_RESET){
	        if (pessoas > 0){
	            pessoas--;
	            ST7735_WriteStringCentralizado(10, "Aluno voltou", Font_11x18, WHITE, BLACK);
	            HAL_Delay(500);
	            	            ST7735_FillScreen(BLACK);
	        }
	        else{
	        	ST7735_WriteStringCentralizado(10, "Ninguem saiu", Font_11x18, WHITE, BLACK);
	        	HAL_Delay(500);
	        		            ST7735_FillScreen(BLACK);

	        }

	        while(HAL_GPIO_ReadPin(BOTAO_2_GPIO_Port, BOTAO_2_Pin) == GPIO_PIN_RESET);
	        break;
	    }
	}
	}

	void encerrar(void){
		total = HAL_GetTick() - inicio; // milisegundos
		total1 = total/1000; // segundos total
		total2 = total1/ 60; // minutos
		total3 = total1 % 60; // segundos
		char bufferTempo [20];
		sprintf(bufferTempo, "%02d:%02d", total2, total3);
		char bufferSaida [20];
		sprintf(bufferSaida, "%d", qntsaiu);
		char bufferRegistro [20];
		sprintf(bufferRegistro, "%d", registro);

		ST7735_WriteStringCentralizado(10, "Aula encerrada   relatorio:", Font_11x18, WHITE, BLACK);
		HAL_Delay(1000);
		ST7735_FillScreen(BLACK);
		ST7735_WriteStringCentralizado(00, "Total tempo       (Min e Seg): ", Font_11x18, WHITE, BLACK);
				ST7735_WriteStringCentralizado(50, bufferTempo, Font_11x18, WHITE, BLACK);
					  HAL_Delay(1000);
					 ST7735_FillScreen(BLACK);
		ST7735_WriteStringCentralizado(00, "Total de      registrados: ", Font_11x18, WHITE, BLACK);
		ST7735_WriteStringCentralizado(50, bufferRegistro, Font_11x18, WHITE, BLACK);
			  HAL_Delay(1000);
			 ST7735_FillScreen(BLACK);
			 ST7735_WriteStringCentralizado(00, "Quantidade de saidas: ", Font_11x18, WHITE, BLACK);
			 ST7735_WriteStringCentralizado(50, bufferSaida, Font_11x18, WHITE, BLACK);
			 HAL_Delay(1000);
			 			 ST7735_FillScreen(BLACK);
			 			 HAL_Delay(2000);
			 			 NVIC_SystemReset();




		}

	void lista(void){
		static int ler =0;
		if(ler ==0){
		 ST7735_FillScreen(BLACK);
		 ST7735_WriteStringCentralizado(10, "Botao esquerda   presenca", Font_11x18, WHITE, BLACK);
		          HAL_Delay(500);
		          ST7735_FillScreen(BLACK);
		          ST7735_WriteStringCentralizado(10, "Botao baixo     saida", Font_11x18, WHITE, BLACK);
		          HAL_Delay(500);
		          ST7735_FillScreen(BLACK);
		          ST7735_WriteStringCentralizado(10, "Botao direita e cima", Font_11x18, WHITE, BLACK);
		          HAL_Delay(500);
		          ST7735_FillScreen(BLACK);
		          ST7735_WriteStringCentralizado(10, " encerrar aula", Font_11x18, WHITE, BLACK);
		          HAL_Delay(500);
		          ST7735_FillScreen(BLACK);
		ler ++;
		}
		if (HAL_GPIO_ReadPin(BOTAO_1_GPIO_Port, BOTAO_1_Pin) == GPIO_PIN_SET && HAL_GPIO_ReadPin(BOTAO_2_GPIO_Port, BOTAO_2_Pin) == GPIO_PIN_SET && HAL_GPIO_ReadPin(BOTAO_3_GPIO_Port, BOTAO_3_Pin) == GPIO_PIN_SET && HAL_GPIO_ReadPin(BOTAO_4_GPIO_Port, BOTAO_4_Pin) == GPIO_PIN_SET){
			ST7735_WriteStringCentralizado(30, "MENU", Font_11x18, WHITE, BLACK);
		while(HAL_GPIO_ReadPin(BOTAO_1_GPIO_Port, BOTAO_1_Pin) == GPIO_PIN_SET && HAL_GPIO_ReadPin(BOTAO_2_GPIO_Port, BOTAO_2_Pin) == GPIO_PIN_SET && HAL_GPIO_ReadPin(BOTAO_3_GPIO_Port, BOTAO_3_Pin) == GPIO_PIN_SET && HAL_GPIO_ReadPin(BOTAO_4_GPIO_Port, BOTAO_4_Pin) == GPIO_PIN_SET);

		}

		if(HAL_GPIO_ReadPin(BOTAO_3_GPIO_Port, BOTAO_3_Pin) == GPIO_PIN_RESET)
		{
		    HAL_Delay(50);

		    if(HAL_GPIO_ReadPin(BOTAO_4_GPIO_Port, BOTAO_4_Pin) == GPIO_PIN_RESET)
		    {
		        encerrar();

		        while(HAL_GPIO_ReadPin(BOTAO_3_GPIO_Port, BOTAO_3_Pin) == GPIO_PIN_RESET ||
		              HAL_GPIO_ReadPin(BOTAO_4_GPIO_Port, BOTAO_4_Pin) == GPIO_PIN_RESET);
		    }
		}
		else if (HAL_GPIO_ReadPin(BOTAO_1_GPIO_Port, BOTAO_1_Pin) == GPIO_PIN_RESET)
		{
		    Presenca();

		    while(HAL_GPIO_ReadPin(BOTAO_1_GPIO_Port, BOTAO_1_Pin) == GPIO_PIN_RESET);
		}
		else if (HAL_GPIO_ReadPin(BOTAO_2_GPIO_Port, BOTAO_2_Pin) == GPIO_PIN_RESET)
		{
		    saida();

		    while(HAL_GPIO_ReadPin(BOTAO_2_GPIO_Port, BOTAO_2_Pin) == GPIO_PIN_RESET);
		}
	}
	void AtualizarDisplay(void) {
	char buffer[5];
	    // Formata o numero
	    sprintf(buffer, "%d%d%d", senha[0], senha[1], senha[2]);

	    // Limpa a área do texto e redesenha
	    ST7735_FillRectangle(30, 40, 60, 30,BLACK);
	    ST7735_WriteStringCentralizado(40, buffer, Font_11x18,WHITE,BLACK);

	    // Desenha um indicador (sublinhado) abaixo do número selecionado
	    // O cursor 0 começa no X=30, cursor 1 em X=42, cursor 2 em X=54
	    int largura = strlen(buffer) * 11;
	    int x_inicio = (128 - largura) / 2;
	    int x_pos = x_inicio + (cursor * 11);
	    ST7735_FillRectangle(x_pos, 60, 10, 2,YELLOW);
	}

	void AtualizarAlunos(void) {
	    char buffer[10];

	    sprintf(buffer, "%d%d%d", aluno[0], aluno[1], aluno[2]);

	    ST7735_FillRectangle(0, 40, 128, 30, BLACK);

	    ST7735_WriteStringCentralizado(40, buffer, Font_11x18, WHITE, BLACK);

	    int largura = strlen(buffer) * 11;
	    int x_inicio = (128 - largura) / 2;
	    int x_pos = x_inicio + (cursor1 * 11);

	    ST7735_FillRectangle(x_pos, 60, 10, 2, YELLOW);
	}
	void AtualizarAlunos2(void) {
		char buffer[10];
		    // formata o aluno
		sprintf(buffer, "%d%d%d", aluno[0], aluno[1], aluno[2]);


		}
/* USER CODE END 4 */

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

#ifdef  USE_FULL_ASSERT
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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
