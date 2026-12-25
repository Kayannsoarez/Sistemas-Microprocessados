/**
  * @file   oled.c
  * @brief  Display OLED de 128x64 pontos com controlador SSD1306, por I2C
  */

#include "oled.h"

#include <string.h>

#include "oled_font.h"

#define OLED_ADDRESS (0x3CU << 1)   /* a HAL usa o endereço deslocado em 1 bit */
#define TIMEOUT_MS   100U
#define POWER_ON_MS  100U           /* tempo para o display ligar */

/* O primeiro byte de cada envio diz o que vem depois */
#define CONTROL_COMMAND 0x00U
#define CONTROL_DATA    0x40U

/* Comandos de posição */
#define SET_LINE        0xB0U
#define SET_COLUMN_LOW  0x00U
#define SET_COLUMN_HIGH 0x10U

#define BIG_SCALE       2U          /* a letra grande tem o dobro do tamanho */
#define BAR_PATTERN     0x7EU       /* coluna da barra: 6 dos 8 pontos da linha */

static const uint8_t INIT_COMMANDS[] =
{
  0xAE,         /* desliga a tela durante a configuração */
  0xD5, 0x80,   /* clock padrão */
  0xA8, 0x3F,   /* 64 linhas de pontos */
  0xD3, 0x00,   /* sem deslocamento vertical */
  0x40,         /* começa na primeira linha */
  0x8D, 0x14,   /* liga o conversor interno que alimenta a tela */
  0x20, 0x02,   /* endereçamento por linha de 8 pontos */
  0xA1,         /* não espelha na horizontal */
  0xC8,         /* não espelha na vertical */
  0xDA, 0x12,   /* ligação dos pinos em telas de 128x64 */
  0x81, 0x7F,   /* contraste médio */
  0xD9, 0xF1,   /* tempo de carga, para o conversor interno */
  0xDB, 0x40,   /* nível de desligamento dos pontos */
  0xA4,         /* mostra o conteúdo da memória */
  0xA6,         /* ponto em 1 acende */
};

static const uint8_t DISPLAY_ON = 0xAF;

static I2C_HandleTypeDef *oled_i2c;

/**
  * @brief  Envia comandos ao display.
  * @param  commands: comandos
  * @param  size: número de bytes
  * @retval HAL_OK se o display respondeu
  */
static HAL_StatusTypeDef SendCommands(const uint8_t *commands, uint16_t size)
{
  return HAL_I2C_Mem_Write(oled_i2c, OLED_ADDRESS, CONTROL_COMMAND, I2C_MEMADD_SIZE_8BIT,
                           (uint8_t *)commands, size, TIMEOUT_MS);
}

/**
  * @brief  Envia pontos para uma linha do display.
  * @param  line: linha de 0 a 7
  * @param  x: primeira coluna de pontos, de 0 a 127
  * @param  data: colunas de 8 pontos
  * @param  size: número de colunas
  * @retval HAL_OK se o display respondeu
  */
static HAL_StatusTypeDef SendData(uint8_t line, uint8_t x, const uint8_t *data, uint16_t size)
{
  const uint8_t position[] =
  {
    (uint8_t)(SET_LINE | line),
    (uint8_t)(SET_COLUMN_LOW | (x & 0x0FU)),
    (uint8_t)(SET_COLUMN_HIGH | (x >> 4))
  };
  HAL_StatusTypeDef status = SendCommands(position, sizeof(position));

  if (status != HAL_OK)
  {
    return status;
  }
  return HAL_I2C_Mem_Write(oled_i2c, OLED_ADDRESS, CONTROL_DATA, I2C_MEMADD_SIZE_8BIT,
                           (uint8_t *)data, size, TIMEOUT_MS);
}

/**
  * @brief  Procura o desenho de uma letra.
  * @param  character: caractere ASCII
  * @retval 5 colunas de pontos. Caracteres sem desenho viram '?'
  */
static const uint8_t *GetGlyph(char character)
{
  if (character < FONT_FIRST || character > FONT_LAST)
  {
    character = '?';
  }
  return FONT[character - FONT_FIRST];
}

/**
  * @brief  Dobra a altura de meia coluna: cada ponto vira dois.
  * @param  half: 4 pontos, nos bits 0 a 3
  * @retval 8 pontos
  */
static uint8_t StretchHalf(uint8_t half)
{
  uint8_t result = 0;

  for (uint32_t bit = 0; bit < 4U; bit++)
  {
    if ((half >> bit) & 1U)
    {
      result |= (uint8_t)(3U << (2U * bit));
    }
  }
  return result;
}

/**
  * @brief  Configura e limpa o display.
  * @param  hi2c: I2C ligado ao display
  * @retval HAL_OK se o display respondeu
  */
HAL_StatusTypeDef Oled_Init(I2C_HandleTypeDef *hi2c)
{
  oled_i2c = hi2c;
  HAL_Delay(POWER_ON_MS);

  HAL_StatusTypeDef status = SendCommands(INIT_COMMANDS, sizeof(INIT_COMMANDS));

  if (status == HAL_OK)
  {
    status = Oled_Clear();
  }
  if (status == HAL_OK)
  {
    status = SendCommands(&DISPLAY_ON, 1);
  }
  return status;
}

/**
  * @brief  Apaga a tela inteira.
  * @retval HAL_OK se o display respondeu
  */
HAL_StatusTypeDef Oled_Clear(void)
{
  static const uint8_t BLANK[OLED_WIDTH] = {0};
  HAL_StatusTypeDef status = HAL_OK;

  for (uint8_t line = 0; line < OLED_LINES && status == HAL_OK; line++)
  {
    status = SendData(line, 0, BLANK, sizeof(BLANK));
  }
  return status;
}

/**
  * @brief  Escreve um texto. O que não couber na linha é cortado.
  * @param  line: linha de 0 a 7
  * @param  column: posição da primeira letra, de 0 a 20
  * @param  text: texto sem acentos
  * @retval HAL_OK se o display respondeu
  */
HAL_StatusTypeDef Oled_WriteText(uint8_t line, uint8_t column, const char *text)
{
  HAL_StatusTypeDef status = HAL_OK;

  for (; *text != '\0' && column < OLED_LINE_LENGTH && status == HAL_OK; text++, column++)
  {
    uint8_t data[OLED_CHAR_WIDTH] = {0};

    memcpy(data, GetGlyph(*text), FONT_WIDTH);
    status = SendData(line, (uint8_t)(column * OLED_CHAR_WIDTH), data, sizeof(data));
  }
  return status;
}

/**
  * @brief  Escreve um texto com o dobro do tamanho, que ocupa duas linhas.
  * @param  line: linha de cima, de 0 a 6
  * @param  column: posição da primeira letra, de 0 a 9
  * @param  text: texto sem acentos
  * @retval HAL_OK se o display respondeu
  */
HAL_StatusTypeDef Oled_WriteBigText(uint8_t line, uint8_t column, const char *text)
{
  HAL_StatusTypeDef status = HAL_OK;

  for (; *text != '\0' && column < OLED_LINE_LENGTH / BIG_SCALE && status == HAL_OK; text++, column++)
  {
    uint8_t top[OLED_CHAR_WIDTH * BIG_SCALE] = {0};
    uint8_t bottom[OLED_CHAR_WIDTH * BIG_SCALE] = {0};
    uint8_t x = (uint8_t)(column * OLED_CHAR_WIDTH * BIG_SCALE);
    const uint8_t *glyph = GetGlyph(*text);

    for (uint32_t i = 0; i < FONT_WIDTH * BIG_SCALE; i++)
    {
      top[i] = StretchHalf(glyph[i / BIG_SCALE] & 0x0FU);
      bottom[i] = StretchHalf(glyph[i / BIG_SCALE] >> 4);
    }

    status = SendData(line, x, top, sizeof(top));
    if (status == HAL_OK)
    {
      status = SendData((uint8_t)(line + 1U), x, bottom, sizeof(bottom));
    }
  }
  return status;
}

/**
  * @brief  Desenha uma barra horizontal e apaga o resto da linha.
  * @param  line: linha de 0 a 7
  * @param  width: comprimento em pontos, de 0 a 128
  * @retval HAL_OK se o display respondeu
  */
HAL_StatusTypeDef Oled_DrawBar(uint8_t line, uint8_t width)
{
  uint8_t data[OLED_WIDTH] = {0};

  if (width > OLED_WIDTH)
  {
    width = OLED_WIDTH;
  }
  memset(data, BAR_PATTERN, width);
  return SendData(line, 0, data, sizeof(data));
}
