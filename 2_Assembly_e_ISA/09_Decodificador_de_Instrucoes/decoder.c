/**
  * @file   decoder.c
  * @brief  Transforma códigos de máquina do Cortex-M0 (ARMv6-M) em assembly
  */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define CODE_BITS       16
#define MAX_CODE        0xFFFFUL
#define LOW_REGISTERS   8
#define PIPELINE_OFFSET 4       /* o PC lido está 4 bytes à frente da instrução */

/* Um código que começa com 11101, 11110 ou 11111 é a 1ª metade de uma instrução de 32 bits */
#define FIRST_32_BIT_CODE 0xE800U

/**
  * Cada linha descreve uma instrução.
  *
  * pattern: os 16 bits, do mais alto para o mais baixo. 0 e 1 são fixos e as
  *          letras marcam os campos (d, n, m, t: registradores; i: imediato;
  *          r: lista de registradores).
  * text:    o assembly, em que %d, %n, %m e %t são trocados pelos registradores e
  *            %i, %h, %w  imediato, imediato x 2 e imediato x 4
  *            %s          deslocamento à direita, em que 0 significa 32
  *            %b          destino de um desvio, relativo à própria instrução
  *            %r          lista de registradores
  *            %l, %p      lista em que o 9º bit é o lr ou o pc
  *            %!          "!" se o registrador base não estiver na lista
  *
  * A primeira linha que combinar é usada, então os casos especiais vêm antes.
  */
typedef struct
{
  const char *pattern;
  const char *text;
} Instruction;

static const Instruction INSTRUCTIONS[] =
{
  /* Deslocamento, soma e subtração */
  {"0000000000mmmddd", "movs %d, %m"},
  {"00000iiiiimmmddd", "lsls %d, %m, #%i"},
  {"00001iiiiimmmddd", "lsrs %d, %m, #%s"},
  {"00010iiiiimmmddd", "asrs %d, %m, #%s"},
  {"0001100mmmnnnddd", "adds %d, %n, %m"},
  {"0001101mmmnnnddd", "subs %d, %n, %m"},
  {"0001110iiinnnddd", "adds %d, %n, #%i"},
  {"0001111iiinnnddd", "subs %d, %n, #%i"},

  /* Imediato de 8 bits */
  {"00100dddiiiiiiii", "movs %d, #%i"},
  {"00101nnniiiiiiii", "cmp %n, #%i"},
  {"00110dddiiiiiiii", "adds %d, #%i"},
  {"00111dddiiiiiiii", "subs %d, #%i"},

  /* Operações entre registradores */
  {"0100000000mmmddd", "ands %d, %m"},
  {"0100000001mmmddd", "eors %d, %m"},
  {"0100000010mmmddd", "lsls %d, %m"},
  {"0100000011mmmddd", "lsrs %d, %m"},
  {"0100000100mmmddd", "asrs %d, %m"},
  {"0100000101mmmddd", "adcs %d, %m"},
  {"0100000110mmmddd", "sbcs %d, %m"},
  {"0100000111mmmddd", "rors %d, %m"},
  {"0100001000mmmnnn", "tst %n, %m"},
  {"0100001001nnnddd", "rsbs %d, %n, #0"},
  {"0100001010mmmnnn", "cmp %n, %m"},
  {"0100001011mmmnnn", "cmn %n, %m"},
  {"0100001100mmmddd", "orrs %d, %m"},
  {"0100001101mmmddd", "muls %d, %m"},
  {"0100001110mmmddd", "bics %d, %m"},
  {"0100001111mmmddd", "mvns %d, %m"},

  /* Registradores altos e desvio por registrador */
  {"01000100dmmmmddd", "add %d, %m"},
  {"01000101nmmmmnnn", "cmp %n, %m"},
  {"01000110dmmmmddd", "mov %d, %m"},
  {"010001110mmmm000", "bx %m"},
  {"010001111mmmm000", "blx %m"},

  /* Leitura e escrita na memória */
  {"01001tttiiiiiiii", "ldr %t, [pc, #%w]"},
  {"0101000mmmnnnttt", "str %t, [%n, %m]"},
  {"0101001mmmnnnttt", "strh %t, [%n, %m]"},
  {"0101010mmmnnnttt", "strb %t, [%n, %m]"},
  {"0101011mmmnnnttt", "ldrsb %t, [%n, %m]"},
  {"0101100mmmnnnttt", "ldr %t, [%n, %m]"},
  {"0101101mmmnnnttt", "ldrh %t, [%n, %m]"},
  {"0101110mmmnnnttt", "ldrb %t, [%n, %m]"},
  {"0101111mmmnnnttt", "ldrsh %t, [%n, %m]"},
  {"01100iiiiinnnttt", "str %t, [%n, #%w]"},
  {"01101iiiiinnnttt", "ldr %t, [%n, #%w]"},
  {"01110iiiiinnnttt", "strb %t, [%n, #%i]"},
  {"01111iiiiinnnttt", "ldrb %t, [%n, #%i]"},
  {"10000iiiiinnnttt", "strh %t, [%n, #%h]"},
  {"10001iiiiinnnttt", "ldrh %t, [%n, #%h]"},
  {"10010tttiiiiiiii", "str %t, [sp, #%w]"},
  {"10011tttiiiiiiii", "ldr %t, [sp, #%w]"},

  /* Endereços e pilha */
  {"10100dddiiiiiiii", "add %d, pc, #%w"},
  {"10101dddiiiiiiii", "add %d, sp, #%w"},
  {"101100000iiiiiii", "add sp, #%w"},
  {"101100001iiiiiii", "sub sp, #%w"},
  {"1011010rrrrrrrrr", "push {%l}"},
  {"1011110rrrrrrrrr", "pop {%p}"},
  {"11000nnnrrrrrrrr", "stmia %n!, {%r}"},
  {"11001nnnrrrrrrrr", "ldmia %n%!, {%r}"},

  /* Extensão de sinal e ordem dos bytes */
  {"1011001000mmmddd", "sxth %d, %m"},
  {"1011001001mmmddd", "sxtb %d, %m"},
  {"1011001010mmmddd", "uxth %d, %m"},
  {"1011001011mmmddd", "uxtb %d, %m"},
  {"1011101000mmmddd", "rev %d, %m"},
  {"1011101001mmmddd", "rev16 %d, %m"},
  {"1011101011mmmddd", "revsh %d, %m"},

  /* Sistema */
  {"1011011001100010", "cpsie i"},
  {"1011011001110010", "cpsid i"},
  {"10111110iiiiiiii", "bkpt #%i"},
  {"1011111100000000", "nop"},
  {"1011111100010000", "yield"},
  {"1011111100100000", "wfe"},
  {"1011111100110000", "wfi"},
  {"1011111101000000", "sev"},
  {"11011110iiiiiiii", "udf #%i"},
  {"11011111iiiiiiii", "svc #%i"},

  /* Desvios */
  {"11010000iiiiiiii", "beq %b"},
  {"11010001iiiiiiii", "bne %b"},
  {"11010010iiiiiiii", "bcs %b"},
  {"11010011iiiiiiii", "bcc %b"},
  {"11010100iiiiiiii", "bmi %b"},
  {"11010101iiiiiiii", "bpl %b"},
  {"11010110iiiiiiii", "bvs %b"},
  {"11010111iiiiiiii", "bvc %b"},
  {"11011000iiiiiiii", "bhi %b"},
  {"11011001iiiiiiii", "bls %b"},
  {"11011010iiiiiiii", "bge %b"},
  {"11011011iiiiiiii", "blt %b"},
  {"11011100iiiiiiii", "bgt %b"},
  {"11011101iiiiiiii", "ble %b"},
  {"11100iiiiiiiiiii", "b %b"},
};

#define INSTRUCTION_COUNT (sizeof(INSTRUCTIONS) / sizeof(INSTRUCTIONS[0]))

/**
  * @brief  Verifica se os bits fixos do padrão são iguais aos do código.
  * @param  pattern: padrão da instrução
  * @param  code: código de máquina
  * @retval true se o código é dessa instrução
  */
static bool Matches(const char *pattern, uint16_t code)
{
  for (int i = 0; i < CODE_BITS; i++)
  {
    char bit = (code >> (CODE_BITS - 1 - i)) & 1U ? '1' : '0';

    if ((pattern[i] == '0' || pattern[i] == '1') && pattern[i] != bit)
    {
      return false;
    }
  }
  return true;
}

/**
  * @brief  Junta os bits de um campo.
  * @param  pattern: padrão da instrução
  * @param  code: código de máquina
  * @param  letter: letra que marca o campo no padrão
  * @param  width: recebe o número de bits do campo
  * @retval Valor do campo
  */
static unsigned GetField(const char *pattern, uint16_t code, char letter, int *width)
{
  unsigned value = 0;

  *width = 0;
  for (int i = 0; i < CODE_BITS; i++)
  {
    if (pattern[i] == letter)
    {
      value = (value << 1) | ((code >> (CODE_BITS - 1 - i)) & 1U);
      (*width)++;
    }
  }
  return value;
}

/**
  * @brief  Interpreta um valor como número com sinal (complemento de 2).
  * @param  value: valor
  * @param  width: número de bits do valor
  * @retval Valor com sinal
  */
static int32_t SignExtend(uint32_t value, int width)
{
  int32_t limit = (int32_t)1 << (width - 1);

  return ((int32_t)value ^ limit) - limit;
}

/**
  * @brief  Mostra o nome de um registrador.
  * @param  number: número do registrador, de 0 a 15
  * @retval Nenhum
  */
static void PrintRegister(unsigned number)
{
  static const char *const NAMES[] = {"sp", "lr", "pc"};

  if (number < 13)
  {
    printf("r%u", number);
  }
  else
  {
    printf("%s", NAMES[number - 13]);
  }
}

/**
  * @brief  Mostra uma lista de registradores separados por vírgula.
  * @param  list: um bit para cada registrador, de r0 a r7, e o 9º para o extra
  * @param  extra: nome do registrador do 9º bit
  * @retval Nenhum
  */
static void PrintList(unsigned list, const char *extra)
{
  const char *separator = "";

  for (unsigned i = 0; i < LOW_REGISTERS; i++)
  {
    if ((list >> i) & 1U)
    {
      printf("%sr%u", separator, i);
      separator = ", ";
    }
  }
  if ((list >> LOW_REGISTERS) & 1U)
  {
    printf("%s%s", separator, extra);
  }
}

/**
  * @brief  Mostra o destino de um desvio. O ponto é o endereço da própria instrução.
  * @param  offset: distância guardada na instrução, em bytes
  * @retval Nenhum
  */
static void PrintBranch(int32_t offset)
{
  printf(".%+d", (int)(offset + PIPELINE_OFFSET));
}

/**
  * @brief  Mostra o texto de uma instrução com os campos preenchidos.
  * @param  instruction: linha da tabela
  * @param  code: código de máquina
  * @retval Nenhum
  */
static void PrintInstruction(const Instruction *instruction, uint16_t code)
{
  const char *pattern = instruction->pattern;
  int width;
  unsigned immediate = GetField(pattern, code, 'i', &width);
  int immediate_width = width;
  unsigned list = GetField(pattern, code, 'r', &width);

  for (const char *c = instruction->text; *c != '\0'; c++)
  {
    if (*c != '%')
    {
      putchar(*c);
      continue;
    }

    c++;
    switch (*c)
    {
      case 'i': printf("%u", immediate); break;
      case 'h': printf("%u", immediate * 2U); break;
      case 'w': printf("%u", immediate * 4U); break;
      case 's': printf("%u", immediate == 0U ? 32U : immediate); break;
      case 'b': PrintBranch(SignExtend(immediate, immediate_width) * 2); break;
      case 'r': PrintList(list, ""); break;
      case 'l': PrintList(list, "lr"); break;
      case 'p': PrintList(list, "pc"); break;
      case '!':
        if (((list >> GetField(pattern, code, 'n', &width)) & 1U) == 0U)
        {
          putchar('!');
        }
        break;
      default: PrintRegister(GetField(pattern, code, *c, &width)); break;
    }
  }
}

/**
  * @brief  Mostra uma instrução de 16 bits.
  * @param  code: código de máquina
  * @retval true se a instrução existe
  */
static bool Decode16(uint16_t code)
{
  printf("0x%04X       ", code);
  for (size_t i = 0; i < INSTRUCTION_COUNT; i++)
  {
    if (Matches(INSTRUCTIONS[i].pattern, code))
    {
      PrintInstruction(&INSTRUCTIONS[i], code);
      putchar('\n');
      return true;
    }
  }
  puts("instrucao desconhecida");
  return false;
}

/**
  * @brief  Mostra uma instrução de 32 bits. Só o bl é reconhecido.
  * @param  first: primeira metade do código
  * @param  second: segunda metade do código
  * @retval true se a instrução é um bl
  */
static bool Decode32(uint16_t first, uint16_t second)
{
  printf("0x%04X 0x%04X  ", first, second);
  if ((first & 0xF800U) != 0xF000U || (second & 0xD000U) != 0xD000U)
  {
    puts("instrucao de 32 bits desconhecida");
    return false;
  }

  /* Os bits 23 e 22 da distância são guardados misturados com o sinal */
  uint32_t sign = (first >> 10) & 1U;
  uint32_t bit23 = ((second >> 13) & 1U) ^ sign ^ 1U;
  uint32_t bit22 = ((second >> 11) & 1U) ^ sign ^ 1U;
  uint32_t offset = sign << 23 | bit23 << 22 | bit22 << 21
                  | (first & 0x3FFUL) << 11 | (second & 0x7FFU);

  printf("bl ");
  PrintBranch(SignExtend(offset, 24) * 2);
  putchar('\n');
  return true;
}

/**
  * @brief  Converte um texto em código de 16 bits.
  * @param  text: número em hexadecimal, com ou sem 0x
  * @param  code: recebe o código
  * @retval true se o texto é válido
  */
static bool ParseCode(const char *text, uint16_t *code)
{
  char *end;
  unsigned long value = strtoul(text, &end, 16);

  if (end == text || *end != '\0' || value > MAX_CODE)
  {
    fprintf(stderr, "codigo invalido: %s\n", text);
    return false;
  }
  *code = (uint16_t)value;
  return true;
}

/**
  * @brief  Decodifica os códigos passados na linha de comando.
  * @param  argc: número de argumentos
  * @param  argv: argumentos
  * @retval EXIT_SUCCESS se todos foram decodificados
  */
int main(int argc, char *argv[])
{
  int status = EXIT_SUCCESS;

  if (argc < 2)
  {
    fprintf(stderr, "uso: decoder <codigo> [codigo ...]\nexemplo: decoder 0x1840 0x4770\n");
    return EXIT_FAILURE;
  }

  for (int i = 1; i < argc; i++)
  {
    uint16_t first;
    uint16_t second;
    bool known;

    if (!ParseCode(argv[i], &first))
    {
      return EXIT_FAILURE;
    }

    if (first >= FIRST_32_BIT_CODE && i + 1 < argc)
    {
      i++;
      if (!ParseCode(argv[i], &second))
      {
        return EXIT_FAILURE;
      }
      known = Decode32(first, second);
    }
    else
    {
      known = Decode16(first);
    }

    if (!known)
    {
      status = EXIT_FAILURE;
    }
  }
  return status;
}
