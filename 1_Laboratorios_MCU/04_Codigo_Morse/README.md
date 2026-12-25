# 04 - Código Morse

O LED da placa pisca "SOS" em código Morse.

## Objetivo
Usar vetores de textos, ponteiros e funções para transformar um texto em sinais no LED.

## Como funciona
O arquivo `morse.c` guarda o código de cada letra e número. A função `Morse_Send()` procura o código de cada caractere e pisca o LED.

Todos os tempos são múltiplos do ponto, que dura **200 ms**:

| Sinal | Duração |
|---|---|
| Ponto | 1 ponto (200 ms) |
| Traço | 3 pontos (600 ms) |
| Espaço entre sinais da mesma letra | 1 ponto |
| Espaço entre letras | 3 pontos |
| Espaço entre palavras | 7 pontos (1,4 s) |

Para trocar a mensagem, mude `MESSAGE` no `main.c`. Use letras sem acento, números e espaços.

## Ligação
Nenhum componente externo. O LED já está na placa, no pino **PB1**, e acende em nível baixo.

Para gravar, ligue o ST-Link V2 à placa:

| ST-Link | Placa |
|---|---|
| VCC | 3,3 V |
| GND | GND |
| SWDIO | PA13 |
| SWCLK | PA14 |

## Configuração no STM32CubeIDE
Já está pronta no arquivo `04_Codigo_Morse.ioc`:

| Item | Valor |
|---|---|
| SYS | Debug Serial Wire |
| PB1 | GPIO_Output, nome `LED`, começa em nível alto |
| Clock | 48 MHz, com o oscilador interno e PLL x12 |

## Arquivos
| Arquivo | Conteúdo |
|---|---|
| `Core/Src/main.c` | Programa, dentro dos blocos `USER CODE` |
| `Core/Src/morse.c` e `Core/Inc/morse.h` | Tabela do código Morse e transmissão |
| `04_Codigo_Morse.ioc` | Configuração dos pinos e do clock |
| `Core/` | Também contém o código gerado pelo STM32CubeIDE |
| `Drivers/` | Bibliotecas da ST e da ARM |

## Como compilar e gravar
1. No STM32CubeIDE, abra **File → Import → Existing Projects into Workspace** e escolha a pasta deste lab.
2. Compile com **Ctrl+B**.
3. Grave e rode com **Run → Debug** (F11) e depois **Resume** (F8).

## Resultado esperado
O LED pisca três vezes curto, três vezes longo e três vezes curto (`... --- ...`), espera 1,4 s e repete.
