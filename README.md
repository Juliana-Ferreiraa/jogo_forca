# Jogo da Forca — Arduino Mega + LCD 16x2 I2C

Projeto de Jogo da Forca offline desenvolvido em C++ para **Arduino Mega**, com sorteio aleatório de palavras sem acento, exibição de categoria como dica, controle por 3 botões e efeitos sonoros no buzzer.

## Funcionalidades
- Sorteio automático de palavras com dicas de **ANIMAL**, **OBJETO**, **FRUTA**, **VERDURA** e **LEGUME**.
- Navegação entre letras (`A`–`Z`) e confirmação de chute com 3 botões (`INPUT_PULLUP`).
- Contagem de vidas e feedback visual no display **LCD 16x2 I2C**.
- Efeitos sonoros no buzzer para acerto de letra, erro, vitória e derrota.

## Componentes utilizados
- 1x Arduino Mega
- 1x Display LCD 16x2 com módulo I2C (`0x27` ou `0x3F`)
- 3x Push buttons
- 1x Buzzer
- Jumpers

## Ligações (Pinagem)
- **LCD I2C:** `SDA` -> Pino `20` | `SCL` -> Pino `21` | `VCC` -> `5V` | `GND` -> `GND`
- **Botão Letra Anterior (`<`):** Pino `22` -> `GND`
- **Botão Próxima Letra (`>`):** Pino `23` -> `GND`
- **Botão Confirmar (`OK`):** Pino `24` -> `GND`
- **Buzzer:** Positivo (`+`) -> Pino `25` | Negativo (`-`) -> `GND`
