/**
  * @file   wav2c.c
  * @brief  Programa para o PC que transforma um arquivo WAV em uma tabela em C
  *
  * O WAV precisa ser PCM, mono, de 8 bits e 8000 Hz.
  * Uso: wav2c som.wav sound.c
  */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHUNK_HEADER_SIZE 8
#define FORMAT_SIZE       16
#define PCM_FORMAT        1U
#define SAMPLE_RATE       8000U
#define VALUES_PER_LINE   16U

/**
  * @brief  Junta bytes em um número (little endian).
  * @param  data: bytes, do menos para o mais significativo
  * @param  size: número de bytes
  * @retval Número
  */
static uint32_t ToNumber(const uint8_t *data, int size)
{
  uint32_t value = 0;

  for (int i = size - 1; i >= 0; i--)
  {
    value = (value << 8) | data[i];
  }
  return value;
}

/**
  * @brief  Avança o arquivo até um bloco do WAV.
  * @param  file: arquivo
  * @param  name: nome do bloco, com 4 letras
  * @param  size: recebe o tamanho do bloco
  * @retval 1 se achou o bloco
  */
static int FindChunk(FILE *file, const char *name, uint32_t *size)
{
  uint8_t header[CHUNK_HEADER_SIZE];

  while (fread(header, 1, sizeof(header), file) == sizeof(header))
  {
    *size = ToNumber(header + 4, 4);
    if (memcmp(header, name, 4) == 0)
    {
      return 1;
    }
    /* Blocos de tamanho ímpar têm um byte a mais no final */
    fseek(file, (long)(*size + (*size & 1U)), SEEK_CUR);
  }
  return 0;
}

/**
  * @brief  Confere se o som está no formato que a placa toca.
  * @param  file: arquivo, posicionado depois do cabeçalho RIFF
  * @retval 1 se o formato está certo
  */
static int CheckFormat(FILE *file)
{
  uint8_t format[FORMAT_SIZE];
  uint32_t size;

  if (!FindChunk(file, "fmt ", &size) || size < FORMAT_SIZE
      || fread(format, 1, sizeof(format), file) != sizeof(format))
  {
    return 0;
  }
  fseek(file, (long)(size - FORMAT_SIZE), SEEK_CUR);

  return ToNumber(format, 2) == PCM_FORMAT      /* sem compressão */
      && ToNumber(format + 2, 2) == 1U          /* mono */
      && ToNumber(format + 4, 4) == SAMPLE_RATE
      && ToNumber(format + 14, 2) == 8U;        /* bits por amostra */
}

/**
  * @brief  Escreve a tabela em C.
  * @param  file: arquivo WAV, posicionado nas amostras
  * @param  output: arquivo de saída
  * @param  size: número de amostras
  * @retval 1 se todas foram lidas
  */
static int WriteTable(FILE *file, FILE *output, uint32_t size)
{
  fprintf(output, "/* Gerado por wav2c. Não edite. */\n\n#include \"sound.h\"\n\n");
  fprintf(output, "const uint32_t SOUND_SIZE = %lu;\n\nconst uint8_t SOUND[] =\n{", (unsigned long)size);

  for (uint32_t i = 0; i < size; i++)
  {
    int sample = fgetc(file);

    if (sample == EOF)
    {
      return 0;
    }
    fprintf(output, "%s%d,", i % VALUES_PER_LINE == 0U ? "\n  " : " ", sample);
  }
  fprintf(output, "\n};\n");
  return 1;
}

/**
  * @brief  Converte o WAV do primeiro argumento para o arquivo do segundo.
  * @param  argc: número de argumentos
  * @param  argv: argumentos
  * @retval EXIT_SUCCESS se a tabela foi gerada
  */
int main(int argc, char *argv[])
{
  uint8_t riff[12];
  uint32_t size;
  FILE *file;
  FILE *output;
  int success;

  if (argc != 3)
  {
    fprintf(stderr, "uso: wav2c som.wav sound.c\n");
    return EXIT_FAILURE;
  }

  file = fopen(argv[1], "rb");
  if (file == NULL)
  {
    fprintf(stderr, "nao foi possivel abrir %s\n", argv[1]);
    return EXIT_FAILURE;
  }

  success = fread(riff, 1, sizeof(riff), file) == sizeof(riff)
         && memcmp(riff, "RIFF", 4) == 0 && memcmp(riff + 8, "WAVE", 4) == 0
         && CheckFormat(file) && FindChunk(file, "data", &size);
  if (!success)
  {
    fprintf(stderr, "o arquivo precisa ser WAV PCM, mono, 8 bits, 8000 Hz\n");
    fclose(file);
    return EXIT_FAILURE;
  }

  output = fopen(argv[2], "w");
  if (output == NULL)
  {
    fprintf(stderr, "nao foi possivel criar %s\n", argv[2]);
    fclose(file);
    return EXIT_FAILURE;
  }

  success = WriteTable(file, output, size);
  fclose(file);
  if (fclose(output) != 0 || !success)
  {
    fprintf(stderr, "erro ao converter o arquivo\n");
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
